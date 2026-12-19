#!/usr/bin/env python3
"""stabs_locals.py FILE.s FUNC [FUNC..]: frame offset, size and name of every stack local (N_LSYM, stab 128) of FUNC in a `gcc -gstabs -S` file, sorted by offset (stack-arg PARAMs stab 160 listed separately).
Sizes come from frame_stabs_audit.size when the type table resolves."""
import re, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
def load(path):
    L = open(path, errors='replace').read().split('\n'); types = {}
    for l in L:
        m = re.match(r'\s*\.stabs\s+"([^"]*)",(\d+),', l)
        if not m: continue
        mm = re.match(r'[^:]*:t\((\d+),(\d+)\)=(.*)$', m.group(1))
        if mm: types[(int(mm.group(1)), int(mm.group(2)))] = mm.group(3)
    return L, types
def size(t, types, d=0):
    if d > 8: return 4
    m = re.match(r'\((\d+),(\d+)\)$', t)
    if m:
        x = types.get((int(m.group(1)), int(m.group(2)))); return size(x, types, d + 1) if x else 4
    m = re.match(r'\((\d+),(\d+)\)=(.*)$', t)
    if m: return size(m.group(3), types, d + 1)
    if t.startswith('*'): return 4
    m = re.match(r'ar[^;]*;(-?\d+);(-?\d+);(.*)$', t)
    if m: return (int(m.group(2)) - int(m.group(1)) + 1) * size(m.group(3), types, d + 1)
    m = re.match(r'[su](\d+)', t)
    if m: return int(m.group(1))
    m = re.match(r'r[^;]*;(-?\d+);(-?\d+);', t)
    if m:
        lo, hi = int(m.group(1)), int(m.group(2))
        if lo in (4, 8, 16): return lo
        if hi in (127, 255, 0) and lo in (0, -128): return 1
        if hi in (32767, 65535): return 2
        return 4 if hi in (2147483647, 4294967295) else 8
    return 4
def locals_of(L, types, fn):
    out = []; infn = False
    for l in L:
        m = re.match(r'\s*\.stabs\s+"([^"]*)",(\d+),\d+,\d+,(.*)$', l)
        if not m: continue
        s, k, v = m.group(1), int(m.group(2)), m.group(3)
        if k == 36:
            infn = s.split(':')[0].lstrip('*') == fn
            continue
        if not infn: continue
        mm = re.match(r'([^:]+):(.*)$', s)
        if not mm: continue
        nm, rest = mm.group(1), mm.group(2)
        if k in (128, 160):
            t = re.sub(r'^[a-zA-Z]', '', rest, count=1) if rest[0].isalpha() and rest[0] != '(' else rest
            try: off = int(v, 0)
            except ValueError: continue
            out.append((off, size(t, types), nm, k))
    return sorted(out)
if __name__ == '__main__':
    L, types = load(sys.argv[1])
    for fn in sys.argv[2:]:
        print('==', fn)
        for off, sz, nm, k in locals_of(L, types, fn):
            print('%s%5d..%-5d (%3d) %s' % ('P' if k == 160 else ' ', off, off + sz, sz, nm))
