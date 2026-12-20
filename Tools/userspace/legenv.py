#!/usr/bin/env python3
"""legenv.py check RUNDIR [--proven FILE] [--spec-ref REPO_SPEC_DIR] [--spec-arch evidence/run_specs]   exit 0 = legs identical, 3 = mismatch, 4 = no legs files (unproven)
Compares head.legs / same.legs / rot.legs written by legrun.sh. Every FNFUZZ_* knob must be identical across the three legs except the
cosmetic ones (TRIALLOG_EVERY, DUMP*, LISTDIFFS, COVOUT, COVBLOCKS, BCFILE, ONE, VERBOSE). When SEEDOFF is set in any leg, all legs must have the
same seedoff_support (a leg run by a binary that ignores SEEDOFF next to one that honours it executes different trial inputs: the controls then do not test the head trials).
Module use: from legenv import legs_status -> ('ok'|'mismatch'|'unproven', message)."""
import os, sys, hashlib
def _md5(p):
    return hashlib.md5(open(p, 'rb').read()).hexdigest()
def run_spec_md5(rundir, x, leg):
    """md5 of the graph spec this leg ran: the recorded spec_md5, else the md5 of <leg>.legs.spec / spec.txt in the run dir (older runs), else None."""
    if x.get('spec_md5'): return x['spec_md5']
    for n in (leg + '.legs.spec', 'spec.txt'):
        p = os.path.join(rundir, n)
        if os.path.exists(p): return _md5(p)
    return None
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
def legs_status(rundir, proven=None, spec_ref=None, spec_arch=None):
    ps = [os.path.join(rundir, n + '.legs') for n in ('head', 'same', 'rot')]
    if not all(os.path.exists(p) for p in ps):
        name = os.path.basename(rundir.rstrip('/'))
        if proven and name in proven:
            if spec_arch:   # a proven-from-job-script run is spec-pinned too when it has a graph spec: its spec.txt must equal the archived copy
                ap = os.path.join(spec_arch, name, 'spec.txt'); rp = os.path.join(rundir, 'spec.txt')
                if os.path.exists(ap) and os.path.exists(rp) and _md5(ap) != _md5(rp): return 'mismatch', 'run spec.txt md5 %s != archived spec md5 %s' % (_md5(rp), _md5(ap))
            return 'ok', 'proven from job script: ' + proven[name]
        return 'unproven', 'no head/same/rot .legs files and not in the proven list'
    L = [_read(p) for p in ps]
    keys = set().union(*[set(x['env']) for x in L]) - IGN
    diff = sorted(k for k in keys if len({x['env'].get(k) for x in L}) > 1)
    if diff: return 'mismatch', 'knobs differ across legs: ' + ','.join(diff)
    if any('SEEDOFF' in x['env'] for x in L) and len({x.get('seedoff_support') for x in L}) > 1:
        return 'mismatch', 'SEEDOFF set but legs differ in seedoff_support: ' + ','.join(str(x.get('seedoff_support')) for x in L)
    sp = [x['env'].get('GRAPHSPEC') for x in L]
    if any(sp):
        ms = [run_spec_md5(rundir, x, n) for x, n in zip(L, ('head', 'same', 'rot'))]
        if len(set(ms)) > 1: return 'mismatch', 'legs ran different graph specs: ' + ','.join(str(m) for m in ms)
        if spec_arch:   # coordinator ruling Dec 20: the run's own archived spec.txt (evidence/run_specs/<run>/spec.txt) is the evidence; the run's spec md5 must equal it
            ap = os.path.join(spec_arch, os.path.basename(rundir.rstrip('/')), 'spec.txt')
            if not os.path.exists(ap): return 'unproven', 'no archived spec.txt for run ' + os.path.basename(rundir.rstrip('/'))
            if ms[0] is None: return 'unproven', 'run spec md5 unknown'
            if ms[0] != _md5(ap): return 'mismatch', 'run spec md5 %s != archived spec md5 %s' % (ms[0], _md5(ap))
        if spec_ref and ms[0] is None: return 'unproven', 'run spec md5 unknown (no spec_md5 in .legs, no .legs.spec / spec.txt copy)'
        if spec_ref:   # repo spec pin (Dec 20): the credited spec is the repo copy; the run must have read exactly it
            ref = os.path.join(spec_ref, os.path.basename(sp[0]))
            if not os.path.exists(ref): return 'mismatch', 'no repo spec ' + os.path.basename(sp[0])
            if ms[0] != _md5(ref): return 'mismatch', 'repo spec md5 %s != run spec md5 %s (%s)' % (_md5(ref), ms[0], os.path.basename(sp[0]))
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
    st, msg = legs_status(a[1], prov, a[a.index('--spec-ref') + 1] if '--spec-ref' in a else None, a[a.index('--spec-arch') + 1] if '--spec-arch' in a else None); print(st, msg)
    sys.exit({'ok': 0, 'mismatch': 3, 'unproven': 4}[st])
