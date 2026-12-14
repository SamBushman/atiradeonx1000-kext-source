#!/usr/bin/env python3
"""ledtype_scan.py CORPUS_DIR LEDGER.tsv... : rows whose ledger return class (col 7: i/v/d) disagrees with the corpus source's declared return type, by stock address."""
import sys, re, glob, os, collections
d = sys.argv[1]; T = {}
for pf in sorted(glob.glob(os.path.join(d, 'part_*.c'))):
    s = open(pf, errors='replace').read()
    for m in re.finditer(r'(?m)^/\* (\S+) @ 0x([0-9a-f]+) \(\d+ bytes\) \*/\n((?:static\s+|extern\s+|inline\s+)*)([A-Za-z_][\w \*:<>,]*?)\s*\**\s*([\w:~<>]+)\s*\(', s):
        T[int(m.group(2), 16)] = (m.group(1), m.group(4).strip())
for lf in sys.argv[2:]:
    n = 0; bad = []; unk = 0; cnt = collections.Counter()
    for l in open(lf, errors='replace'):
        f = l.rstrip('\n').split('\t')
        if l.startswith('#') or len(f) < 7: continue
        try: a = int(f[2], 16)
        except: continue
        n += 1; rc = f[6]
        if a not in T: unk += 1; continue
        t = T[a][1]; fp = bool(re.match(r'^(double|float)\b', t))
        cnt[(rc, 'fp' if fp else 'nonfp')] += 1
        if fp != (rc == 'd'): bad.append((f[1], f[2], rc, t))
    print('%s: %d rows, %d not in corpus decls, %d mismatches %s' % (os.path.basename(lf), n, unk, len(bad), dict(cnt)))
    for b in bad: print('   ', *b)
