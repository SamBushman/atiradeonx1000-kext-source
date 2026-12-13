#!/usr/bin/env python3
"""identity_scan.py CORPUS_PPC_DIR STOCK_BINARY - the 4-byte stock `blr` functions of a corpus (from the STOCK words, not the C text) and what the C does with them (#324 blr-identity class).
A stock function whose whole body is `blr` returns r3 = its first argument unchanged. For every function the corpus ledger(s) list with size 4 (ppc/ledger.tsv and ppc/unowned_code/ledger.tsv)
this checks that the stock instruction at the address is `blr` (0x4e800020) and finds the C definition (`/* name @ 0xADDR (4 bytes) */`) in part_*.c of that directory, then prints
  STATUS<TAB>name<TAB>addr<TAB>file<TAB>decl-line      STATUS = BARE (body exactly `return;`: needs fix_identity_ret.py), IDENT (already returns its first parameter), OTHER (anything else), NOC (no C definition found), NOTBLR (stock word is not blr).
The stock word is read from the thin/fat Mach-O (ppc slice) at the ledger address (VM address)."""
import sys, re, os, glob
import struct
d, binf = sys.argv[1:3]
raw = open(binf, 'rb').read()
if struct.unpack('>I', raw[:4])[0] == 0xcafebabe:      # fat: take the ppc (cputype 18) slice
    n = struct.unpack('>I', raw[4:8])[0]
    for i in range(n):
        ct, cs, off, size, al = struct.unpack('>5I', raw[8 + 20 * i:28 + 20 * i])
        if ct == 18: raw = raw[off:off + size]; break
assert struct.unpack('>I', raw[:4])[0] == 0xfeedface, 'not a 32-bit big-endian Mach-O'
ncmds = struct.unpack('>I', raw[16:20])[0]; segs = []; o = 28
for _ in range(ncmds):
    cmd, cs = struct.unpack('>2I', raw[o:o + 8])
    if cmd == 1:
        vm, vs, fo, fs = struct.unpack('>4I', raw[o + 24:o + 40]); segs.append((vm, vs, fo, fs))
    o += cs
class Ins:
    def get(self, a, default=None):
        for vm, vs, fo, fs in segs:
            if vm <= a < vm + min(vs, fs): return 'blr' if struct.unpack('>I', raw[fo + a - vm:fo + a - vm + 4])[0] == 0x4e800020 else 'word %08x' % struct.unpack('>I', raw[fo + a - vm:fo + a - vm + 4])[0]
        return default
ins = Ins()
cnt = {}
for sub in ('', 'unowned_code'):
    led = os.path.join(d, sub, 'ledger.tsv')
    if not os.path.exists(led): continue
    src = {}
    for p in sorted(glob.glob(os.path.join(d, sub, 'part_*.c'))):
        t = open(p, errors='replace').read()
        for m in re.finditer(r'/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n(.*?)(?=\n/\* \S+ @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n|\Z)', t, re.S):
            src[(m.group(1), int(m.group(2), 16))] = (os.path.basename(p), m.group(4))
    for l in open(led):
        q = l.rstrip('\n').split('\t')
        if len(q) < 3 or not q[0].startswith('0x'): continue
        a, sz, name = int(q[0], 16), int(q[1]), q[2]
        if sz != 4: continue
        if ins.get(a) != 'blr': st, f, dl = 'NOTBLR', '', ins.get(a, '?')
        elif (name, a) not in src: st, f, dl = 'NOC', '', ''
        else:
            f, body = src[(name, a)]; dl = body.split('\n')[0]
            b = re.sub(r'\s+', ' ', body[body.index('{'):] if '{' in body else body).strip()
            st = 'BARE' if re.fullmatch(r'\{ return; \}', b) else ('IDENT' if re.fullmatch(r'\{ return (?:\(int\))?\w+; \}', b) else 'OTHER')
        cnt[st] = cnt.get(st, 0) + 1
        print('%s\t%s\t0x%x\t%s\t%s' % (st, name, a, (sub + '/' if sub else '') + f, dl))
print('SUMMARY', cnt, file=sys.stderr)
