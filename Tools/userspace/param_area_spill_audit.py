#!/usr/bin/env python3
"""param_area_spill_audit.py REBUILT.dis [--min-words N] - lists functions of an `otool -tV` dump (labels `name:`) that STORE into the caller's
parameter area beyond the first 8 words (offset >= frame+0x38 from r1, `stw/stfs/stfd/stb/sth rN,OFF(r1)`), i.e. functions that are NOT safe to be
tail-called by a frameless stub that only reserves 8 words (issue #313). frame = N of `stwu r1,-N(r1)` (0 if frameless). Rows: function, frame, stores."""
import re, sys, collections
MEM = re.compile(r'(0x[0-9a-f]+|-?\d+)\(r1\)')
ST = ('stw', 'stfs', 'stfd', 'stb', 'sth', 'stwu', 'stmw')
def s16(v):
    v = int(v, 0)
    return v - 0x10000 if v >= 0x8000 else v
def main():
    p = sys.argv[1]; funcs = collections.OrderedDict(); cur = None
    for l in open(p, errors='replace'):
        l = l.rstrip('\n'); m = re.match(r'^([A-Za-z_$.][^\s:]*):\s*$', l)
        if m: cur = m.group(1); funcs[cur] = []; continue
        t = l.split('\t')
        if cur and len(t) >= 2 and re.fullmatch(r'[0-9a-f]{8}', t[0]): funcs[cur].append((int(t[0], 16), t[1].strip(), t[2].strip() if len(t) > 2 else ''))
    n = 0
    for f, ins in funcs.items():
        fr = 0
        for a, op, ar in ins:
            if op == 'stwu' and ar.startswith('r1,'):
                m = re.match(r'r1,(-?(?:0x[0-9a-f]+|\d+))\(r1\)', ar.split(';')[0].strip())
                if m: fr = -s16(m.group(1)); break
        bad = []
        for a, op, ar in ins:
            if op in ('stw', 'stfs', 'stfd', 'stb', 'sth'):
                m = MEM.search(ar.split(';')[0].split(',')[-1])
                if m and s16(m.group(1)) >= fr + 0x38: bad.append('%x:%s %s' % (a, op, ar.split(';')[0]))
        if bad: print('%s\tframe=0x%x\t%d\t%s' % (f, fr, len(bad), ' | '.join(bad[:4]))); n += 1
    print('# %d functions' % n)
main()
