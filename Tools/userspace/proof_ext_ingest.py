#!/usr/bin/env python3
"""proof_ext_ingest.py - ingest the true-extent coverage reruns (chain9) into the existing coverage tables (fork H, Dec 15).
For every rerun kind: fetch hits + DIFF/UNINF lines from G5, merge with the true-extent block map (cov_ext/*_blocks.tsv + meta), and REPLACE the rows of the existing
coverage table (runs/head_small/<c>_<k>_coverage.tsv, runs/solo/gld_imp_coverage.tsv) whose ids were rerun. Also copies the hits as evidence."""
import os, subprocess, sys
CE = os.path.expanduser('~/g5logs/proof_ledger/cov_ext'); PI = 'Userspace/proof_inputs'; D = PI + '/runs/extent_rerun'
JOBS = [('ga', 'rz', 'runs/head_small/ga_rz_coverage.tsv'), ('ga', 'ctx', 'runs/head_small/ga_ctx_coverage.tsv'), ('ga', 'imp', 'runs/head_small/ga_imp_coverage.tsv'),
        ('va', 'rz', 'runs/head_small/va_rz_coverage.tsv'), ('va', 'imp', 'runs/head_small/va_imp_coverage.tsv'), ('gld', 'imp', 'runs/solo/gld_imp_coverage.tsv')]
tot = 0
for c, k, tgt in JOBS:
    n = 'ext_%s_%s_cov' % (c, k)
    hits = '%s/%s_hits.txt' % (D, n)
    if subprocess.run(['scp', '-q', 'G5:rung3/proof_h/out/%s_hits.txt' % n, hits]).returncode: print('no hits', n); continue
    out = subprocess.run(['ssh', '-o', 'BatchMode=yes', 'G5', "grep -a '^DIFF \\|^UNINF \\|^fnfuzz:' rung3/proof_h/out/%s.out" % n], capture_output=True, text=True).stdout
    open('%s/%s_diffs.txt' % (D, n), 'w').write(out)
    bl = '%s/%s_%s_blocks_true.tsv' % (CE, c, k); meta = bl.replace('.tsv', '_meta.tsv')
    res = '%s/%s_%s_coverage_ext.tsv' % (D, c, k)
    subprocess.run(['python3', 'Tools/userspace/proof_cov.py', 'merge', '--meta', meta, '--blocks', bl, '--hits', hits, '--out', res], check=True)
    ids = {l.split('\t')[0] for l in open('%s/%s_%s.tsv' % (CE, c, k)) if not l.startswith('#')}
    new = {l.split('\t')[0]: l for l in open(res) if not l.startswith('#') and l.split('\t')[0] in ids}
    old = open(os.path.join(PI, tgt)).read().splitlines(True)
    outl = [new.pop(l.split('\t')[0]) if (not l.startswith('#') and l.split('\t')[0] in new) else l for l in old]
    open(os.path.join(PI, tgt), 'w').writelines(outl)
    nfull = sum(1 for l in open(res) if not l.startswith('#') and l.split('\t')[0] in ids and l.split('\t')[2] == l.split('\t')[3])
    print(n, 'rows rerun', len(ids), 'full coverage', nfull, 'unmatched', len(new), 'DIFF lines', sum(1 for l in out.splitlines() if l.startswith('DIFF')))
    tot += len(ids)
print('total', tot)
