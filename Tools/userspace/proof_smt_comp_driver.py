#!/usr/bin/env python3
"""proof_smt_comp_driver.py - run proof_smt_comp.py over the not-yet-closed rows of one corpus in parallel shards, per-row timeout, resumable.
  PYTHONPATH=<z3 dir> proof_smt_comp_driver.py --root WT --corpus C --shapes calls,loops+calls --max-size 600 --workers 24 --out Userspace/proof_inputs/smt_comp/results_C.tsv [--ascending]
Order: ascending size (small leaves-of-the-call-graph first). The ledger generator closes a row only when every internal callee is closed (fixpoint), so run order does not
affect soundness; re-run the generator after each driver pass to let callees closed in this pass unlock their callers.  Rows already in --out are skipped (resume)."""
import argparse, os, subprocess, sys, time, tempfile
ap = argparse.ArgumentParser()
ap.add_argument('--root', required=True); ap.add_argument('--corpus', required=True); ap.add_argument('--shapes', default='calls')
ap.add_argument('--max-size', type=int, default=600); ap.add_argument('--min-size', type=int, default=0); ap.add_argument('--workers', type=int, default=16)
ap.add_argument('--out', required=True); ap.add_argument('--row-timeout', type=int, default=240); ap.add_argument('--limit', type=int, default=0)
ap.add_argument('--hard-timeout', type=int, default=900, help='kill a shard that writes no new row for this many seconds (process-level; z3 C calls ignore SIGALRM); the stuck row is recorded UNKNOWN and the shard restarted'); ap.add_argument('--battery', action='store_true'); ap.add_argument('--data', default=None, help='dir with stock/ head/ nm/ (default ROOT/../data)')
a = ap.parse_args()
R = a.root; D = a.data or os.path.join(R, '..', 'data')
CLOSED = ('PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL', 'DOCUMENTED-DEVIATION', 'INTEGRATION-COVERED')
shapes = set(a.shapes.split(','))
done = set()
if os.path.exists(a.out):
    for l in open(a.out):
        q = l.split('\t')
        if len(q) > 2 and not l.startswith('#'): done.add(q[1])
rows = []
for l in open(os.path.join(R, 'Userspace', 'PROOF_LEDGER.tsv')):
    q = l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q) < 6 or q[0] != a.corpus: continue
    if q[4] in shapes and q[5] not in CLOSED and q[5] != 'DEVIATION-TESTED' and a.min_size <= int(q[3]) <= a.max_size and q[1] not in done: rows.append((int(q[3]), q[1]))
rows.sort()
if a.limit: rows = rows[:a.limit]
print('%d rows to run (%d already done)' % (len(rows), len(done)), flush=True)
tmp = tempfile.mkdtemp(prefix='smtc_', dir=os.path.join(R, '..'))
shards = [[] for _ in range(a.workers)]
for i, (_, n) in enumerate(rows): shards[i % a.workers].append(n)
stockf = {'GLEngine': 'gleng_GLEngine', 'GLDriver': 'gld_ATIRadeonX1000GLDriver', 'GA': 'ga_ATIRadeonX1000GA', 'VA': 'va_ATIRadeonX1000VADriver', 'libGL': 'libGL.dylib', 'libGLProgrammability': 'libGLProgrammability.dylib'}[a.corpus]
headf = a.corpus + ('.dylib' if a.corpus.startswith('libGL') else '')
def rows_done(of):
    d = set()
    if os.path.exists(of):
        for l in open(of):
            q = l.split('\t')
            if len(q) > 2 and not l.startswith('#'): d.add(q[1])
    return d
def launch(k, names, of, gen):
    lf = os.path.join(tmp, 'l%d_%d.txt' % (k, gen)); open(lf, 'w').write('\n'.join(names) + '\n')
    cmd = [sys.executable, os.path.join(R, 'Tools', 'userspace', 'proof_smt_comp.py'), '--corpus', a.corpus, '--ledger', os.path.join(R, 'Userspace', 'PROOF_LEDGER.tsv'),
           '--stock', os.path.join(D, 'stock', stockf), '--head', os.path.join(D, 'head', headf), '--nm', os.path.join(D, 'nm', a.corpus + '.nm'),
           '--list', lf, '--out', of, '--row-timeout', str(a.row_timeout)] + (['--battery'] if a.battery else []) + ['--extent', os.path.join(R, 'Userspace', 'proof_inputs', 'extent_all.tsv')]
    return subprocess.Popen(cmd, stderr=open(os.path.join(tmp, 'e%d_%d.log' % (k, gen)), 'w'))
st = {}
for k, sh in enumerate(shards):
    if not sh: continue
    of = os.path.join(tmp, 'o%d.tsv' % k)
    st[k] = dict(names=sh, of=of, gen=0, p=launch(k, sh, of, 0), last=time.time(), n=0)
procs = [(None, v['of']) for v in st.values()]
t0 = time.time(); killed = 0
while st:
    time.sleep(5)
    for k in list(st):
        v = st[k]; dn = rows_done(v['of'])
        if len(dn) != v['n']: v['n'] = len(dn); v['last'] = time.time()
        if v['p'].poll() is not None:
            if all(n in dn for n in v['names']): del st[k]; continue
            if v['p'].returncode == 0:   # clean exit: the tool skipped the remaining rows (no head function matched by name / no stock extent)
                with open(v['of'], 'a') as o:
                    for n in v['names']:
                        if n not in dn: o.write('%s\t%s\tUNKNOWN\t0\t\t\ttool skipped row: no head function matched by name (ledger head_addr 0x0) or no stock extent\t-\n' % (a.corpus, n))
                del st[k]; continue
            v['last'] = time.time() - a.hard_timeout - 1   # shard died/crashed: treat as stalled, restart below
        if time.time() - v['last'] > a.hard_timeout:
            if v['p'].poll() is None: v['p'].kill(); v['p'].wait()
            rest = [n for n in v['names'] if n not in dn]
            if rest:
                with open(v['of'], 'a') as o:
                    o.write('%s\t%s\tUNKNOWN\t%d\t\t\tprocess-level timeout: no result within %ds (killed shard; z3/python call did not honour the row timeout)\t-\n' % (a.corpus, rest[0], a.hard_timeout, a.hard_timeout))
                killed += 1; rest = rest[1:]
            v['names'] = [n for n in v['names'] if n in dn] + rest + ([] )
            if not rest: del st[k]; continue
            v['gen'] += 1; v['p'] = launch(k, rest, v['of'], v['gen']); v['last'] = time.time()
            v['n'] = len(rows_done(v['of']))
new = not os.path.exists(a.out)
with open(a.out, 'a') as o:
    if new: o.write('#corpus\tfunction\tverdict\tseconds\tcallees\tcallee_condition\tdetail\n')
    for _, of in procs:
        if os.path.exists(of):
            for l in open(of):
                if not l.startswith('#'): o.write(l)
print('done in %.0fs; %d rows killed at the process level; shards in %s' % (time.time() - t0, killed, tmp), flush=True)
