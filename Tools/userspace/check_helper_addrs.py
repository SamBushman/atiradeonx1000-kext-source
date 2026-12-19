#!/usr/bin/env python3
"""check_helper_addrs.py HELPERS.tsv HEADIMG [--fix]: every helper row's head address (col 4) must equal the head image's symbol address for the row name (col 2).
usage: check_helper_addrs.py helpers_pct_h355.tsv head_glprog355b [--fix]   (image names are those under ~/g5logs/proof_ledger/ca/img/)"""
import sys, re
sys.path.insert(0, __import__('os').path.dirname(__file__))
import callflow as cf
p, img = sys.argv[1], sys.argv[2]; fix = '--fix' in sys.argv
H = cf.Img(cf.IMG + img, False)
bn = {cf.canon(n): a for n, a in cf.build_head_index(H).items()}
bad = 0; out = []
for l in open(p).read().splitlines():
    f = l.split('\t')
    if len(f) < 4 or l.startswith('#'): out.append(l); continue
    want = bn.get(cf.canon(f[1]))
    if want is None: print('NOSYM', f[1]); out.append(l); continue
    have = int(f[3], 16)
    if have != want:
        bad += 1; print('MISMATCH %s: file %x image %x' % (f[1], have, want)); f[3] = '%x' % want
    out.append('\t'.join(f))
print('%s: %d rows, %d mismatches' % (p, len(out), bad))
if fix and bad: open(p, 'w').write('\n'.join(out) + '\n')
sys.exit(1 if bad else 0)
