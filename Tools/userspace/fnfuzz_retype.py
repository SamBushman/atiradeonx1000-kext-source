#!/usr/bin/env python3
"""fnfuzz_retype.py LEDGER.tsv CORPUS_DIR [OUT.tsv] - retype the return-class column of a committed fnfuzz ledger from the corpus's own declarations (issue #264 c2).

A row whose function the corpus declares to return double/float (the header comment `/* NAME @ 0xADDR (N bytes) */` followed by `double|float NAME(`) is class `d` (the harness compares f1);
the old Sept ledgers (and every ledger generated before fnfuzz_gen.py's FPRET rule) typed them `v` (or `i`), so only the dead r3 was compared. Rows are matched by STOCK ADDRESS (column 3,
hex) because the old ledgers name functions FUN_<addr>. A row typed `d` that the corpus does not declare double/float is only REPORTED (it needs a decision, not a rule).
Prints one line per changed row and a summary; writes OUT.tsv (default: LEDGER.tsv in place)."""
import re, sys, glob, os
led, corpus = sys.argv[1:3]; out = sys.argv[3] if len(sys.argv) > 3 else led
fp = {}
for pf in sorted(glob.glob(os.path.join(corpus, 'part_*.c'))):
    for m in re.finditer(r'(?m)^/\* (\S+) @ 0x([0-9a-fA-F]+) \(\d+ bytes\) \*/\n(?:static\s+|extern\s+)?(double|float)\s+\**\w+\(', open(pf, errors='replace').read()):
        fp[int(m.group(2), 16)] = (m.group(1), m.group(3))
rows = []; ch = []; rev = []
for l in open(led):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#') or len(p) < 7:
        rows.append(l.rstrip('\n')); continue
    try: a = int(p[2], 16)
    except ValueError: rows.append(l.rstrip('\n')); continue
    if a in fp and p[6] in ('v', 'i'):
        ch.append((p[1], fp[a][0], p[6], fp[a][1])); p[6] = 'd'
    elif p[6] == 'd' and a not in fp:
        rev.append(p[1])
    rows.append('\t'.join(p))
open(out, 'w').write('\n'.join(rows) + '\n')
for n, cn, old, ty in ch: print('retyped %s (%s, corpus returns %s): %s -> d' % (n, cn, ty, old))
for n in rev: print('REPORT %s is typed d but the corpus does not declare double/float' % n)
print('%s: %d rows retyped to d, %d d-typed rows not declared fp' % (os.path.basename(led), len(ch), len(rev)))
