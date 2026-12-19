#!/usr/bin/env python3
"""spec_depth.py SPEC... (fork F, Dec 19): graph-spec nesting check against fnfuzz.c gb_build (FNFUZZ_GDEPTH default 6: a node at depth > 6 stays zero-filled; share instances are registered before the check).
Reports, per spec, nodes with fields that would be built at depth > 6 (types with fields reached first at depth 7+)."""
import sys, os
def parse(p):
    T = {}; cur = None; args = []; gs = []
    for l in open(p):
        t = l.split()
        if not t or l.startswith('#'): continue
        if t[0] == 'type': cur = t[1]; T[cur] = dict(share=len(t) > 3 and t[3] == 'share', f=[], inst=False)
        elif t[0] == 'func': cur = None
        elif t[0] == 'arg' and t[2] == 'ptr': args.append((int(t[1]), t[3]))
        elif t[0] == 'gset' and t[2].startswith('&'): gs.append(t[2][1:])
        elif l.startswith('  ') and cur: T[cur]['f'].append(t)
    return T, args, gs
def check(p):
    T, args, gs = parse(p); bad = set(); built = set()
    def build(n, d):
        ty = T.get(n)
        if ty is None: return
        if ty['share'] and n in built: return
        if ty['share']: built.add(n)
        if d > 6:
            if any(f[0] in ('ptr', 'fnq', 'fnqp', 'fnaddr', 'set', 'str', 'u32') for f in ty['f']): bad.add((n, d))
            return
        for f in ty['f']:
            if f[0] == 'ptr': build(f[2], d + 1)
            elif f[0] == 'fnqp': build(f[3], d + 1)
    for k, n in sorted(args): build(n, 0)
    for n in gs: build(n, 0)
    return sorted(bad)
for p in sys.argv[1:]:
    try: b = check(p)
    except Exception as e: b = [('ERR %s' % e, 0)]
    if b: print(os.path.basename(p), ' '.join('%s@%d' % x for x in b))
