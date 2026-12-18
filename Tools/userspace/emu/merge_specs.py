#!/usr/bin/env python3
"""merge_specs.py SPEC_DIR RESULT_DIR... : replace rows in SPEC_DIR (results.tsv, g5_cmds.tsv, .spec/.json/.data) by the REACHED rows of the given solve_reach result dirs (fork F, Dec 18); long type names renamed to SR<crc32>_N<k>."""
import glob, os, re, shutil, sys, zlib
D = sys.argv[1]; new = {}; newc = {}
res = {tuple(l.split('\t')[:2]): l.rstrip('\n') for l in open(D + '/results.tsv')}; cmds = {tuple(l.split('\t')[:2]): l.rstrip('\n') for l in open(D + '/g5_cmds.tsv')}
for pat in sys.argv[2:]:
    for rd in glob.glob(pat.rstrip('/') + '/'):
        rf = rd + 'results.tsv'
        if not os.path.exists(rf): continue
        for l in open(rf):
            p = l.rstrip('\n').split('\t')
            if p[3].startswith('REACHED'): new[(p[0], p[1])] = (l.rstrip('\n'), rd)
        if os.path.exists(rd + 'g5_cmds.tsv'):
            for l in open(rd + 'g5_cmds.tsv'): newc[tuple(l.split('\t')[:2])] = l.rstrip('\n')
rep = 0
for k, (l, rd) in new.items():
    if k not in newc: continue
    res[k] = l; cmds[k] = newc[k]; rep += 1
    for f in glob.glob(rd + '*'):
        if f.endswith(('.spec', '.json', '.data')): shutil.copy(f, D)
for f in glob.glob(D + '/*.spec') + glob.glob(D + '/*.data'):
    s = open(f).read()
    def r(m):
        t = m.group(0)
        if len(t) <= 31: return t
        pre = re.sub(r'_N\d+$', '', t); return 'SR%08x_N%s' % (zlib.crc32(pre.encode()), t.rsplit('_N', 1)[1])
    s2 = re.sub(r'\bSR_\w+?_N\d+\b', r, s)
    if s2 != s: open(f, 'w').write(s2)
open(D + '/results.tsv', 'w').write('\n'.join(res[k] for k in sorted(res)) + '\n'); open(D + '/g5_cmds.tsv', 'w').write('\n'.join(cmds[k] for k in sorted(cmds)) + '\n'); print('replaced', rep)
