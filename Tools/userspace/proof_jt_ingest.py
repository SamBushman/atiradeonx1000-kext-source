#!/usr/bin/env python3
"""proof_jt_ingest.py - ingest the 35 GLEngine jump-table (SWITCH) rows rerun at 60 trials with the true-extent/switch-decoded block map (G5 ~/rung3/proof_h/gl60x/jt_*, fork H, Dec 15).
Rotated control: the shard rotation (jt_rot.out) plus, for rows it did not differ on, a second rotation with a NEW partner (jtrot.out)."""
import os, re, subprocess
PI = 'Userspace/proof_inputs'; D = PI + '/runs/GLEngine_head'; S = os.path.expanduser('~/g5logs/proof_ledger/gl60x')
rows = [l for l in open(S + '/jt.tsv')]
open(D + '/jt60.tsv', 'w').writelines(rows)
names = {l.split('\t')[0]: l.split('\t')[1] for l in rows if not l.startswith('#')}
open(D + '/jt60_covout.txt', 'w').write(open(S + '/jt_covout.txt', errors='replace').read())
dl = []
def dif(f): return [m[1] for l in open(f, errors='replace') for m in [re.match(r'^DIFF (\S+)', l)] if m]
for n in dif(S + '/jt_cov.out'): dl.append('DIFF\tjt60\t' + n)
for n in dif(S + '/jt_same.out'): dl.append('SAMEDIFF\tjt60\t' + n)
rot = set(dif(S + '/jt_rot.out'))
if os.path.exists(S + '/jtrot.out'): rot |= set(dif(S + '/jtrot.out'))
for n in sorted(rot): dl.append('ROTDIFF\tjt60\t' + n)
open(D + '/jt60_diffs.tsv', 'w').write('\n'.join(dl) + '\n')
tmp = D + '/jt60_meta_sub.tsv'
open(tmp, 'w').writelines(l for l in open(S + '/jt_blocks_meta.tsv'))
subprocess.run(['python3', 'Tools/userspace/proof_cov.py', 'merge', '--meta', tmp, '--blocks', S + '/jt_blocks.tsv', '--hits', D + '/jt60_covout.txt', '--out', D + '/jt60_coverage.tsv'], check=True)
os.remove(tmp)
for f in ('jt_cov.out', 'jt_same.out', 'jt_rot.out', 'jtrot.out', 'jt_blocks.tsv'):
    if os.path.exists(S + '/' + f): open(D + '/jt60_' + f, 'wb').write(open(S + '/' + f, 'rb').read())
nd = sum(1 for l in dl if l.startswith('DIFF'))
row = ['gleng_jt60', 'GLEngine', 'GLEngine_head/jt60.tsv', '0', '0', 'plain', str(len(names)), str(nd), 'jt60', 'GLEngine_head/jt60_diffs.tsv', 'yes', '0:%d' % len(names), 'GLEngine_head/jt60_coverage.tsv',
       'fork H fnfuzz_cov + stock-copy + rotated controls over the 35 jump-table rows (G5 ~/rung3/proof_h/gl60x/jt_*, Dec 15), 60 trials, switch-decoded true-extent block map', '60 trials/row; ALARM 3s; head image f7ee837f', 'GLEngine_head/jt60_diffs.tsv', 'jt60', '60']
open(PI + '/runs.tsv', 'a').write('\t'.join(row) + '\n')
print(len(names), 'rows; DIFF', nd, 'ROTDIFF', len(rot))
