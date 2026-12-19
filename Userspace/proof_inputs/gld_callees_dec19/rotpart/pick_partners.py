#!/usr/bin/env python3
"""pick_partners.py NONE.tsv OUT.tsv (fork F, Dec 19): rot-partner candidates for H's NONE rows (type<TAB>name, libGLProgrammability).
Static features of every stock glprog ledger row via callflow.Analyzer: nparams (arg registers read before written), stores through arg0 (store address contains ('arg',0)), arg-store count, size, #calls.
Partner rule: same nparams, differs from the target, has a head address in the ledger, stores through arg0 whenever the target does (so the swap changes memory the digest watches), size within 0.5x..2x, not itself in the NONE list; nearest size first. Output name<TAB>partner<TAB>alt1,alt2<TAB>features."""
import sys, os
sys.path.insert(0, os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import callflow as C
none = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
rows = [l.rstrip('\n').split('\t') for l in open(C.LEDGER)][1:]
S = C.Img(C.IMG + C.CORP['libGLProgrammability'][0], True, {})
def has_arg0(v):
    if isinstance(v, tuple):
        if v == ('arg', 0): return True
        return any(has_arg0(x) for x in v)
    return False
feat = {}
for r in rows:
    if r[0] != 'libGLProgrammability' or not r[11].strip(): continue
    try: sa = int(r[2], 16); sz = int(r[3])
    except Exception: continue
    if sz > 1200: continue
    try:
        A = C.Analyzer(S, lambda t: ('unk', '%x' % t)); sites = A.run(sa, sa + sz)
        st0 = sum(1 for a, s in A.stores.items() if has_arg0(s[0]))
        feat[r[1]] = dict(np=A.nparams, st0=st0, size=sz, calls=len(sites), leafy=A.leafy)
    except Exception as e: pass
nm = {x[1] for x in none}
out = []
for typ, n in none:
    f = feat.get(n)
    if not f: out.append('%s\t-\t\tno-feature(size>1200 or decode)' % n); continue
    c = [(abs(g['size'] - f['size']), m) for m, g in feat.items() if m != n and m not in nm and g['np'] == f['np'] and (g['st0'] > 0 or f['st0'] == 0) and 0.5 * f['size'] <= g['size'] <= 2 * f['size'] and not m.startswith('__Z')]
    c.sort()
    out.append('%s\t%s\t%s\tnp=%d st0=%d size=%d calls=%d' % (n, c[0][1] if c else '-', ','.join(m for _, m in c[1:4]), f['np'], f['st0'], f['size'], f['calls']))
open(sys.argv[2], 'w').write('\n'.join(out) + '\n'); print(len(out), sum(1 for o in out if '\t-\t' in o), 'without partner')
