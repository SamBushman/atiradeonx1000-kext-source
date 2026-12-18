#!/usr/bin/env python3
"""macho_ppc_dis.py - Capstone ground-truth disassembly of a PPC Mach-O (thin or fat, 32-bit BE) straight from the real binary.
usage: macho_ppc_dis.py FILE syms [REGEX]            list symbols (name, addr) matching REGEX
       macho_ppc_dis.py FILE dis  SYMBOL|0xADDR [NBYTES]   disassemble from a symbol / address (default: to next symbol, max 4096 bytes)
       macho_ppc_dis.py FILE stores SYMBOL|0xADDR [NBYTES] same, but print only stores that use r1 (sp) or r30/r31 as base with the displacement, plus stwu/stmw/mflr prologue"""
import sys, struct, re
import capstone
def load(path):
    d = open(path, 'rb').read(); m = struct.unpack('>I', d[:4])[0]
    if m == 0xcafebabe:
        n = struct.unpack('>I', d[4:8])[0]
        for i in range(n):
            ct, cs, off, sz, al = struct.unpack('>5I', d[8+20*i:28+20*i])
            if ct == 18: d = d[off:off+sz]; break
        else: sys.exit('no ppc slice')
    assert struct.unpack('>I', d[:4])[0] == 0xfeedface, 'not 32-bit BE Mach-O'
    ncmds = struct.unpack('>I', d[16:20])[0]; p = 28; segs = []; syms = []; symoff = nsyms = stroff = 0
    for _ in range(ncmds):
        cmd, cs = struct.unpack('>II', d[p:p+8])
        if cmd == 1:
            name = d[p+8:p+24].rstrip(b'\0').decode(); vm, vs, fo, fs = struct.unpack('>4I', d[p+24:p+40]); segs.append((name, vm, vs, fo, fs))
        elif cmd == 2: symoff, nsyms, stroff, strsz = struct.unpack('>4I', d[p+8:p+24])
        p += cs
    for i in range(nsyms):
        n_strx, n_type, n_sect, n_desc, n_value = struct.unpack('>IBBhI', d[symoff+12*i:symoff+12*i+12])
        if n_type & 0xe0: continue
        nm = d[stroff+n_strx:d.index(b'\0', stroff+n_strx)].decode('latin1')
        if n_value and (n_type & 0x0e) == 0x0e: syms.append((n_value, nm))
    return d, segs, sorted(set(syms))
def off(segs, a):
    for n, vm, vs, fo, fs in segs:
        if vm <= a < vm + vs: return fo + a - vm
    raise KeyError(hex(a))
def main():
    path, cmd = sys.argv[1], sys.argv[2]; d, segs, syms = load(path)
    if cmd == 'syms':
        rx = re.compile(sys.argv[3] if len(sys.argv) > 3 else '.')
        for a, n in syms:
            if rx.search(n): print('%08x %s' % (a, n))
        return
    t = sys.argv[3]; addr = int(t, 16) if t.startswith('0x') else None
    if addr is None:
        c = [a for a, n in syms if n == t or n == '_' + t]
        if not c: sys.exit('symbol not found: ' + t)
        addr = c[0]
    nxt = [a for a, n in syms if a > addr]; ln = int(sys.argv[4], 0) if len(sys.argv) > 4 else min(4096, (nxt[0] - addr) if nxt else 4096)
    cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN); o = off(segs, addr)
    print('# %s %s @ %08x len %d (to next symbol %s)' % (path.split('/')[-2] + '/' + path.split('/')[-1], t, addr, ln, hex(nxt[0]) if nxt else '-'))
    for i in cs.disasm(d[o:o+ln], addr):
        line = '%08x  %-8s %s' % (i.address, i.mnemonic, i.op_str)
        if cmd == 'dis': print(line)
        elif re.match(r'(st[bhw]u?x?|stfs|stfd|stmw|stwu|mflr|stw)\b', i.mnemonic) and (re.search(r'\(r1\)', i.op_str) or re.search(r'\(r(30|31)\)', i.op_str) or i.mnemonic in ('stwu', 'stmw', 'mflr')): print(line)
main()
