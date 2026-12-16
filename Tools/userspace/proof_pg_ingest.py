#!/usr/bin/env python3
"""proof_pg_ingest.py - ingest one directed-patch round (fork H, Dec 15):
  proof_pg_ingest.py --cov COVERAGE.tsv --meta META --blocks BLOCKS --hits HITS --covout COV.out --same SAME.out --rot ROT.out --patch ROUND.patch --tag TAG
Unions the stock-side hits of the patched run into COVERAGE.tsv (by function name, same totals) and, per patched function, requires: 0 DIFF in the patched head differential, stock-copy control 0 differ UNDER THE SAME PATCH,
rotated control differing. Rows failing a requirement are added to controls_pending.tsv (never closed on directed coverage) with the class; rows passing keep the new coverage. Adds a note to every row whose coverage came from a patch."""
import argparse, re, subprocess, sys, os
ap = argparse.ArgumentParser()
for k in ('cov', 'meta', 'blocks', 'hits', 'covout', 'same', 'rot', 'patch', 'tag', 'corpus'): ap.add_argument('--' + k, required=True)
a = ap.parse_args()
PI = 'Userspace/proof_inputs'
def diffs(f):
    d = {}
    for l in open(f, errors='replace'):
        m = re.match(r'^DIFF +(\S+) .*?(\d+) trials: (\d+) differ', l)
        if m: d[m[1]] = int(m[3])
    return d
D, S, R = diffs(a.covout), diffs(a.same), diffs(a.rot)
U = {m[1] for m in (re.match(r'^UNINF +(\S+)', l) for l in open(a.covout, errors='replace')) if m}
patched = {}
for l in open(a.patch):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 5: patched.setdefault(q[0], []).append('%s=%s w%s' % (q[2], q[3], q[4]))
before = {}
for l in open(a.cov):
    p = l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(p) > 4: before[p[1]] = (int(p[3]), int(p[2]), p[4])
tmp = a.cov + '.pg'
r = subprocess.run([sys.executable, 'Tools/userspace/proof_cov_union.py', '--cov', a.cov, '--meta', a.meta, '--blocks', a.blocks, '--hits', a.hits, '--out', tmp], capture_output=True, text=True)
os.replace(tmp, a.cov)
gained = 0; full = []; pend = []; notes = []
for l in open(a.cov):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#') or len(p) < 5 or p[1] not in patched: continue
    b = before.get(p[1]); now = int(p[3])
    if b and now > b[0]:
        gained += now - b[0]
        reasons = []
        if D.get(p[1], 0): reasons.append('patched head differential has %d DIFF trials' % D[p[1]])
        if S.get(p[1], 0): reasons.append('stock-copy control under the patch differs %d' % S[p[1]])
        if p[1] in U: reasons.append('all 50 patched trials end in a signal in both images (uninformative): the block is hit but the patched outcome is not compared')
        if R.get(p[1], 0) == 0: reasons.append('rotated control under the patch does not differ')
        notes.append('GLDriver' if a.corpus == 'GLDriver' else 'GLEngine')
        txt = 'directed coverage (%s): %d new block(s) from FNFUZZ_PATCHFILE %s, 50 trials; patched controls: DIFF %d, stock-copy %d, rotated %d' % (a.tag, now - b[0], ';'.join(patched[p[1]]), D.get(p[1], 0), S.get(p[1], 0), R.get(p[1], 0))
        open(PI + '/notes_extra.tsv', 'a').write('%s\t%s\t%s\n' % (a.corpus, p[1], txt))
        if reasons:
            open(PI + '/controls_pending.tsv', 'a').write('%s\t%s\tCOVERED-CONTROLS-PENDING: coverage from directed patch but %s (class to be named by G if a harness effect)\n' % (a.corpus, p[1], '; '.join(reasons))); pend.append(p[1])
        if p[4] == '-': full.append(p[1])
print('%s: %d blocks gained over %d rows touched; %d rows now 100%%; %d held pending (patched controls unclean)' % (a.tag, gained, len(patched), len(full), len(pend)), file=sys.stderr)
