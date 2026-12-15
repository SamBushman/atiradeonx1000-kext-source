#!/usr/bin/env python3
"""proof_cov_small.py C K - ingest the fnfuzz_cov run of GA/VA ledger C_K (G5 ~/rung3/proof_h/out/C_K_cov*) into Userspace/proof_inputs (fork H).
Needs $BD (default ~/g5logs/proof_ledger/cov_small) with C_K_blocks.tsv / C_K_blocks_meta.tsv from `proof_cov.py blocks`; controls (same/rot) come from the earlier head_C_K run in runs/head_small/diffs.tsv."""
import os, subprocess, sys
c, k = sys.argv[1:3]; C = {'ga': 'GA', 'va': 'VA'}[c]
PI = 'Userspace/proof_inputs'; R = PI + '/runs/head_small'; BD = os.environ.get('BD', os.path.expanduser('~/g5logs/proof_ledger/cov_small'))
hits = '%s/%s_%s_cov_hits.txt' % (R, c, k); key = 'head_%s_%s_cov' % (c, k); old = 'head_%s_%s_head' % (c, k)
subprocess.run(['scp', '-q', 'G5:rung3/proof_h/out/%s_%s_cov_hits.txt' % (c, k), hits], check=True)
out = subprocess.run(['ssh', '-o', 'BatchMode=yes', 'G5', "grep -a '^DIFF \\|^UNINF ' rung3/proof_h/out/%s_%s_cov.out" % (c, k)], capture_output=True, text=True).stdout
subprocess.run(['python3', 'Tools/userspace/proof_cov.py', 'merge', '--meta', '%s/%s_%s_blocks_meta.tsv' % (BD, c, k), '--blocks', '%s/%s_%s_blocks.tsv' % (BD, c, k), '--hits', hits, '--out', '%s/%s_%s_coverage.tsv' % (R, c, k)], check=True)
dp = R + '/diffs.tsv'; lines = []
for l in out.splitlines():
    p = l.split()
    lines.append('%s\t%s\t%s' % (p[0], key, p[1]))
for l in open(dp):
    q = l.rstrip('\n').split('\t')
    if len(q) == 3 and q[0] in ('ROTDIFF', 'SAMEDIFF') and q[1] == 'head_%s_%s' % (c, k): lines.append('%s\t%s\t%s' % (q[0], key, q[2]))
open(dp, 'a').write('\n'.join(lines) + '\n')
n = sum(1 for l in open('%s/%s_%s.tsv' % (R, c, k)) if l.strip() and not l.startswith('#'))
nd = sum(1 for l in lines if l.startswith('DIFF'))
row = [key, C, 'head_small/%s_%s.tsv' % (c, k), '0', '0', k, str(n), str(nd), key, 'head_small/diffs.tsv', 'yes', '0:%d' % n, 'head_small/%s_%s_coverage.tsv' % (c, k),
       'Userspace/proof_inputs/runs/head_small/%s_%s_cov_hits.txt (fork H fnfuzz_cov, 100 trials/row, head image)' % (c, k), 'fnfuzz_cov run; controls from run head_%s_%s' % (c, k), 'head_small/diffs.tsv', key]
open(PI + '/runs.tsv', 'a').write('\t'.join(row) + '\n')
print(key, n, 'rows', nd, 'DIFF')
