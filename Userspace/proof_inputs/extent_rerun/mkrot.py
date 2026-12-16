#!/usr/bin/env python3
"""mkrot.py IN.tsv OUT.tsv [NAMEFILE] - rotated-control ledger: each row's rebuilt address = that of a partner >=100 positions away with different params (fork H, Dec 15). With NAMEFILE only those rows are emitted (partners drawn from the whole IN ledger)."""
import sys
L = [l for l in open(sys.argv[1])]
anc = [l for l in L if l.startswith('#anchor')]
rows = [l.rstrip('\n').split('\t') for l in L if not l.startswith('#')]
want = {x.strip() for x in open(sys.argv[3])} if len(sys.argv) > 3 else None
n = len(rows); out = []
for i, r in enumerate(rows):
    if want is not None and r[1] not in want: continue
    best = None
    for d in range(min(100, n // 2), n):
        for j in ((i + d) % n, (i - d) % n):
            if rows[j][5] != r[5] and rows[j][1] != r[1]: best = j; break
        if best is not None: break
    if best is None:
        for d in range(min(100, n // 2), n):
            j = (i + d) % n
            if rows[j][1] != r[1]: best = j; break
    q = list(r); q[3] = rows[best][3]; out.append('\t'.join(q) + '\n')
open(sys.argv[2], 'w').writelines(anc + out); print(len(out), 'rows')
