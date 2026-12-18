#!/usr/bin/env python3
# static_cmp.py LEDGER STOCK REB ID [ID...]: relocation-aware instruction-stream comparison of ledger rows (stock vs rebuilt dylib).
# Normalisation (ONLY these): branch targets that leave the function are compared by the symbol name at the target in each image
# (symtab of that image; unnamed -> reported as residual), intra-function branch targets by offset from function start,
# and 'bl' to a local stub / lis+addi/ori absolute-address pairs by symbol name of the resolved address.
import sys, struct, capstone
def load(path):
    d = open(path,'rb').read()
    off = 0
    if struct.unpack('>I', d[:4])[0] == 0xcafebabe:
        n = struct.unpack('>I', d[4:8])[0]
        for i in range(n):
            ct, cs, o, sz, al = struct.unpack('>5I', d[8+20*i:28+20*i])
            if ct == 18: off = o
    m = d[off:]
    magic, cpu, sub, ft, ncmds, scs, fl = struct.unpack('>7I', m[:28])
    p = 28; segs = []; syms = {}; addr2name = {}
    for _ in range(ncmds):
        cmd, cs = struct.unpack('>2I', m[p:p+8])
        if cmd == 1:
            name = m[p+8:p+24].rstrip(b'\0').decode(); vmaddr, vmsize, fo, fsz = struct.unpack('>4I', m[p+24:p+40])
            segs.append((name, vmaddr, vmsize, fo, fsz))
        elif cmd == 2:
            symoff, nsyms, stroff, strsize = struct.unpack('>4I', m[p+8:p+24])
            for i in range(nsyms):
                strx, typ, sect, desc, val = struct.unpack('>IBBhI', m[symoff+12*i:symoff+12*i+12])
                nm = m[stroff+strx:m.index(b'\0', stroff+strx)].decode(errors='replace')
                if (typ & 0xe) == 0xe and nm: addr2name.setdefault(val, nm)
        p += cs
    return m, segs, addr2name
def read(img, a, n):
    m, segs, _ = img
    for name, va, vs, fo, fsz in segs:
        if va <= a < va+vs: return m[fo+a-va: fo+a-va+n]
    raise KeyError(hex(a))
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN)
md.detail = False
def dis(img, a, n):
    out = []
    b = read(img, a, n)
    for i in range(0, n, 4):
        w = struct.unpack('>I', b[i:i+4])[0]
        ins = list(md.disasm(b[i:i+4], a+i))
        out.append((a+i, w, ins[0].mnemonic if ins else '.long', ins[0].op_str if ins else '0x%08x' % w))
    return out
def tgt_name(img, t):
    an = img[2]
    if t in an: return an[t]
    # nearest preceding symbol + offset
    return None
def norm(img, base, ins, sizeb):
    res = []
    for a, w, mn, op in ins:
        opc = w >> 26
        if opc in (18,):  # b/bl/ba/bla
            li = w & 0x03fffffc
            if li & 0x02000000: li -= 0x04000000
            t = li if (w & 2) else a + li
            if base <= t < base+sizeb: res.append((mn, 'local+%x' % (t-base)))
            else:
                nm = tgt_name(img, t & 0xffffffff)
                res.append((mn, 'ext:' + nm if nm else 'ext?:%x' % t))
        elif opc == 16:  # bc
            bd = w & 0xfffc
            if bd & 0x8000: bd -= 0x10000
            t = bd if (w & 2) else a + bd
            res.append((mn[:], 'bo%d,bi%d,' % ((w>>21)&31, (w>>16)&31) + ('local+%x' % (t-base) if base <= t < base+sizeb else 'ext:%x' % t)))
        else: res.append((mn, op))
    return res
if __name__ == '__main__':
    led, sp, rp = sys.argv[1:4]; ids = set(sys.argv[4:])
    S, R = load(sp), load(rp)
    for ln in open(led):
        f = ln.rstrip('\n').split('\t')
        if ln.startswith('#') or f[0] not in ids: continue
        sa, ro, sz = int(f[2],16), int(f[3],16), int(f[4])
        si, ri = dis(S, sa, sz), dis(R, ro, sz)
        ns, nr = norm(S, sa, si, sz), norm(R, ro, ri, sz)
        diffs = [(i, si[i], ri[i], ns[i], nr[i]) for i in range(len(si)) if ns[i] != nr[i]]
        rawsame = sum(1 for i in range(len(si)) if si[i][1] == ri[i][1])
        print('ROW %s %s size %d: raw-identical words %d/%d, residual after normalisation %d' % (f[0], f[1][:60], sz, rawsame, len(si), len(diffs)))
        for i, s, r, a, b in diffs: print('   +%03x stock %08x %s %s | rebuilt %08x %s %s' % (4*i, s[1], s[2], s[3], r[1], r[2], r[3]))
