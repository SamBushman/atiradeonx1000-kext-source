#!/usr/bin/env python3
"""proof_shard_ingest.py - ingest the GLEngine 60-trial shards (G5 ~/rung3/proof_h/gl60/s{1,2}_*, fork H, Dec 15) as run 'gleng_plain60' (trials 60)."""
import os, re, subprocess
PI = 'Userspace/proof_inputs'; D = PI + '/runs/GLEngine_head'; SRC = os.path.expanduser('~/g5logs/proof_ledger/gl60/out'); LED = os.path.expanduser('~/g5logs/proof_ledger/gl60')
rows = []; anchor = None
for n in (1, 2):
    for l in open('%s/s%d.tsv' % (LED, n)):
        if l.startswith('#anchor'):
            anchor = anchor or l
        elif not l.startswith('#'): rows.append(l)
open(D + '/plain60.tsv', 'w').writelines([anchor] + rows)
with open(D + '/plain60_covout.txt', 'w') as o:
    for n in (1, 2): o.write(open('%s/s%d_covout.txt' % (SRC, n), errors='replace').read())
names = {l.split('\t')[0]: l.split('\t')[1] for l in rows}
dl = []; counts = {'DIFF': 0, 'SAMEDIFF': 0, 'ROTDIFF': 0, 'UNINF': 0}
def scan(f, tag, prefix):
    for l in open(f, errors='replace'):
        m = re.match(r'^(DIFF|UNINF) +(\S+)', l)
        if m:
            t = tag if m[1] == 'DIFF' else 'UNINF'
            if tag == 'SAMEDIFF' and m[1] == 'UNINF': continue
            if tag == 'ROTDIFF' and m[1] == 'UNINF': continue
            dl.append('%s\tplain60\t%s' % (t, m[2])); counts[t] += 1
for n in (1, 2):
    scan('%s/s%d_cov.out' % (SRC, n), 'DIFF', 'cov'); scan('%s/s%d_same.out' % (SRC, n), 'SAMEDIFF', 'same'); scan('%s/s%d_rot.out' % (SRC, n), 'ROTDIFF', 'rot')
open(D + '/plain60_diffs.tsv', 'w').write('\n'.join(dl) + '\n')
# coverage over the shard ids only
meta = D + '/cov_blocks_meta.tsv'; ids = set(names)
tmp = D + '/plain60_meta_sub.tsv'
open(tmp, 'w').writelines(l for l in open(meta) if l.startswith('#') or l.split('\t')[0] in ids)
subprocess.run(['python3', 'Tools/userspace/proof_cov.py', 'merge', '--meta', tmp, '--blocks', D + '/cov_blocks.tsv', '--hits', D + '/plain60_covout.txt', '--out', D + '/plain60_coverage.tsv'], check=True)
os.remove(tmp)
nd = counts['DIFF']
row = ['gleng_plain60', 'GLEngine', 'GLEngine_head/plain60.tsv', '0', '0', 'plain', str(len(rows)), str(nd), 'plain60', 'GLEngine_head/plain60_diffs.tsv', 'yes', '0:%d' % len(rows), 'GLEngine_head/plain60_coverage.tsv',
       'fork H fnfuzz_cov run + stock-copy and rotated controls over the 1340 COVERED-LOW-TRIALS rows (G5 ~/rung3/proof_h/gl60/s{1,2}_*, Dec 15), 60 trials', '60 trials/row, ALARM 3s; head image f7ee837f', 'GLEngine_head/plain60_diffs.tsv', 'plain60', '60']
open(PI + '/runs.tsv', 'a').write('\t'.join(row) + '\n')
print(len(rows), 'rows', counts)
