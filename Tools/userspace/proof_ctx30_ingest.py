#!/usr/bin/env python3
"""proof_ctx30_ingest.py SHARD... - ingest GLEngine ctx30 60-trial shards (G5 ~/rung3/proof_h/gl60x/cN_*, copied to ~/g5logs/proof_ledger/gl60x/out_c) as run 'gleng_ctx30_60' (trials 60). Fork H, Dec 15."""
import os, re, sys, subprocess
PI = 'Userspace/proof_inputs'; D = PI + '/runs/GLEngine_head'; H = os.path.expanduser('~/g5logs/proof_ledger/gl60x'); SRC = H + '/out_c'
sh = sys.argv[1:]
rows = []; anchor = None
for n in sh:
    for l in open('%s/%s.tsv' % (H, n)):
        if l.startswith('#anchor'): anchor = anchor or l
        elif not l.startswith('#'): rows.append(l)
open(D + '/ctx30_60.tsv', 'w').writelines([anchor] + rows)
with open(D + '/ctx30_60_covout.txt', 'w') as o:
    for n in sh: o.write(open('%s/%s_covout.txt' % (SRC, n), errors='replace').read())
dl = []; counts = {'DIFF': 0, 'SAMEDIFF': 0, 'ROTDIFF': 0, 'UNINF': 0}
for n in sh:
    for suf, tag in (('cov', 'DIFF'), ('same', 'SAMEDIFF'), ('rot', 'ROTDIFF')):
        for l in open('%s/%s_%s.out' % (SRC, n, suf), errors='replace'):
            m = re.match(r'^(DIFF|UNINF) +(\S+)', l)
            if not m: continue
            if m[1] == 'UNINF' and tag != 'DIFF': continue
            t = tag if m[1] == 'DIFF' else 'UNINF'
            dl.append('%s\tctx30_60\t%s' % (t, m[2])); counts[t] += 1
rf = os.path.join(H, 'out_c/rot17c.out')   # new-partner rotated control rows (c1 rows lacking a differing rotation)
if os.path.exists(rf):
    for l in open(rf, errors='replace'):
        m = re.match(r'^DIFF +(\S+)', l)
        if m: dl.append('ROTDIFF\tctx30_60\t%s' % m[1]); counts['ROTDIFF'] += 1
open(D + '/ctx30_60_diffs.tsv', 'w').write('\n'.join(dl) + '\n')
ids = {l.split('\t')[0] for l in rows}
tmp = D + '/ctx30_60_meta_sub.tsv'
open(tmp, 'w').writelines(l for l in open(H + '/ctx30_blocks_meta.tsv') if l.startswith('#') or l.split('\t')[0] in ids)
subprocess.run(['python3', 'Tools/userspace/proof_cov.py', 'merge', '--meta', tmp, '--blocks', H + '/ctx30_blocks.tsv', '--hits', D + '/ctx30_60_covout.txt', '--out', D + '/ctx30_60_coverage.tsv'], check=True)
os.remove(tmp)
row = ['gleng_ctx30_60', 'GLEngine', 'GLEngine_head/ctx30_60.tsv', '0', '0', 'ctx', str(len(rows)), str(counts['DIFF']), 'ctx30_60', 'GLEngine_head/ctx30_60_diffs.tsv', 'yes', '0:%d' % len(rows), 'GLEngine_head/ctx30_60_coverage.tsv',
       'fork H fnfuzz_cov + stock-copy + rotated controls over the GLEngine ctx30 rows, shards %s (G5 ~/rung3/proof_h/gl60x, Dec 15), 60 trials, true-extent block map' % ','.join(sh), '60 trials/row, ALARM 3s; head image f7ee837f', 'GLEngine_head/ctx30_60_diffs.tsv', 'ctx30_60', '60']
keep = [l for l in open(PI + '/runs.tsv') if not l.startswith('gleng_ctx30_60\t')]
open(PI + '/runs.tsv', 'w').writelines(keep)
open(PI + '/runs.tsv', 'a').write('\t'.join(row) + '\n')
print(len(rows), 'rows', counts)
