#!/usr/bin/env python3
"""proof_c27_ingest.py SAME.out ROT.out - restore rows from controls_pending.tsv whose same-input controls pass: stock-copy control with 0 differing trials AND rotated control differing (>=1 DIFF line).
Rows that fail stay pending with the reason appended. Fork H, Dec 15."""
import re, sys
PI = 'Userspace/proof_inputs'; same, rot = sys.argv[1:3]
def diffs(f):
    d = {}
    for l in open(f, errors='replace'):
        m = re.match(r'^DIFF +(\S+) .*?(\d+) trials: (\d+) differ', l)
        if m: d[m[1]] = int(m[3])
    return d
S, R = diffs(same), diffs(rot)
L = open(PI + '/controls_pending.tsv').read().rstrip('\n').split('\n')
out = [L[0]]; ok = 0; bad = []
for l in L[1:]:
    q = l.split('\t'); n = q[1]
    if S.get(n, 0) == 0 and R.get(n, 0) > 0: ok += 1; continue
    q[2] += ' | c27 result: stock-copy differs %d, rotated differs %d' % (S.get(n, 0), R.get(n, 0)); bad.append(n); out.append('\t'.join(q))
open(PI + '/controls_pending.tsv', 'w').write('\n'.join(out) + '\n')
print('restored', ok, 'still pending', len(bad), bad)
