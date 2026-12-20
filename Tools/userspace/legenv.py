#!/usr/bin/env python3
"""legenv.py check RUNDIR [--proven FILE]   exit 0 = legs identical, 3 = mismatch, 4 = no legs files (unproven)
Compares head.legs / same.legs / rot.legs written by legrun.sh. Every FNFUZZ_* knob must be identical across the three legs except the
cosmetic ones (TRIALLOG_EVERY, DUMP*, LISTDIFFS, COVOUT, COVBLOCKS, BCFILE, ONE, VERBOSE). When SEEDOFF is set in any leg, all legs must have the
same seedoff_support (a leg run by a binary that ignores SEEDOFF next to one that honours it executes different trial inputs: the controls then do not test the head trials).
Module use: from legenv import legs_status -> ('ok'|'mismatch'|'unproven', message)."""
import os, sys
IGN = {'TRIALLOG_EVERY', 'LISTDIFFS', 'COVOUT', 'COVBLOCKS', 'BCFILE', 'ONE', 'VERBOSE', 'DUMPTRIAL', 'DUMPARENA', 'DUMPALL', 'TRIALLOG'}
def _read(p):
    d = {'env': {}}
    for l in open(p, errors='replace'):
        l = l.rstrip('\n')
        if l.startswith('FNFUZZ_'):
            k, _, v = l.partition('='); d['env'][k[7:]] = v
        elif '=' in l:
            k, _, v = l.partition('='); d[k] = v
    return d
def legs_status(rundir, proven=None):
    ps = [os.path.join(rundir, n + '.legs') for n in ('head', 'same', 'rot')]
    if not all(os.path.exists(p) for p in ps):
        name = os.path.basename(rundir.rstrip('/'))
        if proven and name in proven: return 'ok', 'proven from job script: ' + proven[name]
        return 'unproven', 'no head/same/rot .legs files and not in the proven list'
    L = [_read(p) for p in ps]
    keys = set().union(*[set(x['env']) for x in L]) - IGN
    diff = sorted(k for k in keys if len({x['env'].get(k) for x in L}) > 1)
    if diff: return 'mismatch', 'knobs differ across legs: ' + ','.join(diff)
    if any('SEEDOFF' in x['env'] for x in L) and len({x.get('seedoff_support') for x in L}) > 1:
        return 'mismatch', 'SEEDOFF set but legs differ in seedoff_support: ' + ','.join(str(x.get('seedoff_support')) for x in L)
    return 'ok', 'identical'
def load_proven(path):
    d = {}
    if os.path.exists(path):
        for l in open(path):
            if l.startswith('#') or not l.strip(): continue
            p = l.rstrip('\n').split('\t'); d[p[0]] = p[1] if len(p) > 1 else ''
    return d
if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) < 2 or a[0] != 'check': sys.exit(__doc__)
    prov = load_proven(a[a.index('--proven') + 1]) if '--proven' in a else None
    st, msg = legs_status(a[1], prov); print(st, msg)
    sys.exit({'ok': 0, 'mismatch': 3, 'unproven': 4}[st])
