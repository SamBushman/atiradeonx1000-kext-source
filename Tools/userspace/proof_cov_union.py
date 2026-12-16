#!/usr/bin/env python3
"""proof_cov_union.py - add the block hits of an extra fnfuzz_cov run (many-trial / new seed offset) to an existing coverage.tsv, matched by function NAME (fork H, Dec 15).
  proof_cov_union.py --cov COVERAGE.tsv --meta NEW_blocks_meta.tsv --blocks NEW_blocks.tsv --hits NEW_covout.txt --out COVERAGE_OUT.tsv
coverage.tsv columns: id name blocks_total blocks_hit uncovered(hex list or -) flags. A row is updated only when the new run's block total equals the old one (same true-extent map);
a block is covered when it was hit in either run. Rows not in the new run, or with a different total, are copied unchanged (and listed on stderr)."""
import argparse, sys
ap = argparse.ArgumentParser()
for k in ('cov', 'meta', 'blocks', 'hits', 'out'): ap.add_argument('--' + k, required=True)
a = ap.parse_args()
meta = {}
for l in open(a.meta):
    p = l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(p) >= 5: meta[p[0]] = (p[1], int(p[4]))
blocks = {}
for l in open(a.blocks):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 2: blocks[p[0]] = set(x for x in p[1].split(',') if x)
hit = {}
for l in open(a.hits, errors='replace'):
    p = l.split()
    if len(p) >= 4: hit.setdefault(p[0], set()).add(p[3].lstrip('0') or '0')
byname = {m[0]: (i, m[1]) for i, m in meta.items()}
out = []; upd = 0; gained = 0; closed = 0; skipped = []
for l in open(a.cov):
    if l.startswith('#') or not l.strip(): out.append(l); continue
    p = l.rstrip('\n').split('\t')
    nm = p[1]
    if nm not in byname: out.append(l); continue
    i, tot = byname[nm]
    if tot != int(p[2]): skipped.append(nm); out.append(l); continue
    unc = set() if p[4] == '-' else set(p[4].split(','))
    new = {b.lstrip('0') or '0' for b in hit.get(i, set())}
    unc2 = {b for b in unc if b not in new}
    if len(unc2) < len(unc): gained += 1
    upd += 1
    p[3] = str(tot - len(unc2)); p[4] = ','.join(sorted(unc2, key=lambda x: int(x, 16))) if unc2 else '-'
    if not unc2: closed += 1
    out.append('\t'.join(p) + '\n')
open(a.out, 'w').writelines(out)
print('updated %d rows, %d gained blocks, %d now 100%%; skipped (total mismatch): %s' % (upd, gained, closed, ','.join(skipped) or '-'), file=sys.stderr)
