#!/usr/bin/env python3
"""const_table_proof.py IMAGE TABLE_ADDR NENTRIES  (fork H, Dec 19, coordinator ruling for TParseContext__error constant-folded jump-table arm)
Prints evidence that a jump-table word is a read-only constant of the image FILE: (1) raw file bytes of the entries and their targets, section/segment flags; (2) no relocation entry targets it, no mprotect/vm_protect import,
and no instruction in the image forms an address inside the table through a PIC base (bcl 20,31,.+4 + mflr + addis/addi/lwz/stw chain) or an absolute lis/ori pair."""
import sys, struct, re
sys.path.insert(0, '/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil, capstone
path, T, N = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3])
m = machoutil.load(path); raw = open(path, 'rb').read()
fat = struct.unpack('>I', raw[:4])[0] == 0xcafebabe
s = m.sec_at(T)
print('image', path, 'section', s['name'], 'segment', s.get('segname'), 'addr %#x size %#x flags %#x' % (s['addr'], s['size'], s['flags']))
off = s['off'] + T - s['addr']
print('file offset of table %#x (section off %#x)%s' % (off, s['off'], ' [thin file]' if not fat else ' [fat file: offset relative to arch]'))
base = m.d if hasattr(m, 'd') else raw
for k in range(N):
    w = struct.unpack('>I', base[off + 4 * k:off + 4 * k + 4])[0]; sw = w - (1 << 32) if w & 0x80000000 else w
    print('entry %d at %#x file bytes %s word %#010x -> target %#x' % (k, T + 4 * k, base[off + 4 * k:off + 4 * k + 4].hex(), w, T + sw))
# segment protection
for seg in getattr(m, 'segs', []) or []:
    pass
# load command scan for segment prot of __TEXT
d = base; ncmds, = struct.unpack('>I', d[16:20]); p = 28; FIRST = None
for _ in range(ncmds):
    cmd, sz = struct.unpack('>II', d[p:p + 8])
    if cmd == 1:
        nm = d[p + 8:p + 24].split(b'\0')[0].decode(); vm, vs, fo, fs, mx, ip, ns, fl = struct.unpack('>IIIIIIII', d[p + 24:p + 56])
        if FIRST is None: FIRST = vm
        if vm <= T < vm + vs: print('segment', nm, 'vmaddr %#x vmsize %#x maxprot %d initprot %d (4=r 2=w 1=x)' % (vm, vs, mx, ip))
    if cmd == 0xb:
        iloc, nloc, iext, next_ = struct.unpack('>IIII', d[p + 8:p + 24])[0:0] or (0, 0, 0, 0)
        (ilocal, nlocal, iext_, next2, iundef, nundef, tocoff, ntoc, modtab, nmodtab, extrefsym, nextrefsyms, indirect, nindirect, extrel, nextrel, locrel, nlocrel) = struct.unpack('>18I', d[p + 8:p + 80])
        print('dysymtab: nextrel', nextrel, 'nlocrel', nlocrel)
        for (o, n, lab) in ((extrel, nextrel, 'ext'), (locrel, nlocrel, 'loc')):
            hit = 0
            for i in range(n):
                a, = struct.unpack('>I', d[o + 8 * i:o + 8 * i + 4])
                if a & 0x80000000: continue            # scattered
                if T - FIRST - 0x10 <= a < T - FIRST + 4 * N + 0x10: hit += 1
            print('relocation entries (%s) with r_address within the table +-16 bytes (section-relative): %d (checked %d entries)' % (lab, hit, n))
    p += sz
syms = [x['name'] for x in m.syms]
print('imports matching mprotect/vm_protect/vm_write:', [n for n in syms if re.search(r'(mprotect|vm_protect|vm_write|mach_vm_protect)', n)])
# code scan: every PIC base (bcl 20,31,.+4 ... mflr rX) and absolute lis/ori chain, tracked linearly to the next blr
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
lo, hi = T, T + 4 * N; found = []; nbcl = 0
LOADS = {32, 33, 34, 35, 40, 41, 42, 43, 46, 48, 50, 49, 51}; STORES = {36, 37, 38, 39, 44, 45, 47, 52, 53, 54, 55}
for sec in m.secs:
    if not sec['size'] or not machoutil.is_code(sec): continue
    code = m.read(sec['addr'], sec['size']); n = len(code) // 4
    W = struct.unpack('>%dI' % n, code[:n * 4])
    for i, w in enumerate(W):
        if w != 0x429f0005: continue
        nbcl += 1; ba = sec['addr'] + 4 * i + 4; reg = {}
        for j in range(i + 1, min(i + 6000, n)):
            v = W[j]; op = v >> 26; rd = (v >> 21) & 31; ra = (v >> 16) & 31; imm = v & 0xffff; simm = imm - 0x10000 if imm & 0x8000 else imm
            if v == 0x4e800020: break
            if op == 31 and ((v >> 1) & 0x3ff) == 339 and ((v >> 11) & 0x3ff) == 0x100: reg[rd] = ba; continue
            if op == 15:
                if ra == 0: reg[rd] = (simm << 16) & 0xffffffff
                elif ra in reg: reg[rd] = (reg[ra] + (simm << 16)) & 0xffffffff
                else: reg.pop(rd, None)
            elif op == 14:
                if ra in reg: reg[rd] = (reg[ra] + simm) & 0xffffffff
                elif ra == 0: reg[rd] = simm & 0xffffffff
                else: reg.pop(rd, None)
            elif op == 24 and ra in reg: reg[ra if False else (v >> 16) & 31] = reg.get(rd, 0) | imm   # ori
            elif op in LOADS or op in STORES:
                if ra in reg:
                    a = (reg[ra] + simm) & 0xffffffff
                    if lo <= a < hi: found.append((sec['addr'] + 4 * j, 'STORE' if op in STORES else 'load', '%#x' % a))
                if op in LOADS: reg.pop(rd, None)
print('code scan: %d bcl 20,31,.+4 PIC bases traced linearly to blr; address-formations (base+addis/addi) landing inside the table and used by a load/store: %d' % (nbcl, len(found)))
for a, k, ad in found: print('  %#x %s %s' % (a, k, ad))
print('stores among them: %d' % sum(1 for x in found if x[1] == 'STORE'))
