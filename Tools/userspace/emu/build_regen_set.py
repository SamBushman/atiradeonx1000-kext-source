#!/usr/bin/env python3
"""build_regen_set.py OUTDIR RESULT_DIR_GLOB... : merge solve_reach result dirs (REACHED rows only) into OUTDIR (results.tsv, g5_cmds.tsv, specs/data/json, type names <=31 chars) (fork F, Dec 18)."""
import glob, os, re, shutil, sys, zlib
D = sys.argv[1]; os.makedirs(D, exist_ok=True); res = {}; cmds = {}
for pat in sys.argv[2:]:
    for rd in sorted(glob.glob(pat.rstrip('/') + '/')):
        rf = rd + 'results.tsv'
        if not os.path.exists(rf): continue
        rows = [l.rstrip('\n') for l in open(rf)]
        for l in rows:
            p = l.split('\t')
            if not p[3].startswith('REACHED'): continue
            res[(p[0], p[1])] = l
        if os.path.exists(rd + 'g5_cmds.tsv'):
            for l in open(rd + 'g5_cmds.tsv'): cmds[tuple(l.split('\t')[:2])] = l.rstrip('\n')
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
cmds = {k: v for k, v in cmds.items() if k in res}
open(D + '/results.tsv', 'w').write('\n'.join(res[k] for k in sorted(res)) + '\n'); open(D + '/g5_cmds.tsv', 'w').write('\n'.join(cmds[k] for k in sorted(cmds)) + '\n'); print(len(res), len(cmds))
