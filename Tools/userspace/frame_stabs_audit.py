#!/usr/bin/env python3
"""frame_stabs_audit.py FUNC_SPEC... : check, in the BUILT code (gcc -gstabs -S of the exact part file with the build's flags), that a function's `ghidra_frame` array is ONE contiguous stack object of the expected size and that no other stack local overlaps it (#358 class, mirror_frame groups).
FUNC_SPEC = file.s:function[:expected_bytes].  gcc 4.0.1 emits one N_LSYM (stab 128) per stack local with its frame offset; the type table gives the size.  Output per function: frame array offset/size, number of other stack locals, any overlap; exit 1 on an overlap or a size mismatch."""
import re, sys
def parse(path):
    L = open(path, errors='replace').read().split('\n')
    types = {}
    for l in L:
        m = re.match(r'\s*\.stabs\s+"([^"]*)",(\d+),', l)
        if not m: continue
        s = m.group(1)
        for t in re.finditer(r'\((\d+),(\d+)\)=([^;(]*(?:;[^()"]*?)*?)(?=$|\(\d+,\d+\)=)', s): pass
        mm = re.match(r'[^:]*:t\((\d+),(\d+)\)=(.*)$', s)
        if mm: types[(int(mm.group(1)), int(mm.group(2)))] = mm.group(3)
    return L, types
def size(t, types, depth=0):
    if depth > 8: return 4
    m = re.match(r'\((\d+),(\d+)\)$', t)
    if m:
        d = types.get((int(m.group(1)), int(m.group(2))))
        return size(d, types, depth + 1) if d else 4
    m = re.match(r'\((\d+),(\d+)\)=(.*)$', t)
    if m: return size(m.group(3), types, depth + 1)
    if t.startswith('*'): return 4
    m = re.match(r'ar[^;]*;(-?\d+);(-?\d+);(.*)$', t)
    if m: return (int(m.group(2)) - int(m.group(1)) + 1) * size(m.group(3), types, depth + 1)
    m = re.match(r'[su](\d+)', t)
    if m: return int(m.group(1))
    m = re.match(r'r[^;]*;(-?\d+);(-?\d+);', t)
    if m:
        lo, hi = int(m.group(1)), int(m.group(2))
        if lo == 4 or lo == 8 or lo == 16: return lo      # real types: r(0,n);bytes;0;
        if hi in (127, 255, 0) and lo in (0, -128): return 1
        if hi in (32767, 65535): return 2
        if hi in (2147483647, 4294967295) and lo in (-2147483648, 0): return 4
        return 8
    if re.match(r'[ef]', t): return 4
    return 4
def main():
    bad = 0
    for spec in sys.argv[1:]:
        p = spec.split(':'); path, fn = p[0], p[1]; exp = int(p[2]) if len(p) > 2 else None
        L, types = parse(path); locs = []; infn = False
        for l in L:
            m = re.match(r'\s*\.stabs\s+"([^"]*)",(\d+),\d+,\d+,(.*)$', l)
            if not m: continue
            s, kind, rest = m.groups()
            if kind == '36':
                infn = (s.split(':')[0].lstrip('*') in (fn, fn.lstrip('_')))
                continue
            if infn and kind == '128':
                try: off = int(rest)
                except: continue
                nm, ty = s.split(':', 1)
                locs.append((off, nm, size(ty, types)))
        fr = [x for x in locs if x[1] == 'ghidra_frame']
        if not fr: print(spec, 'NO ghidra_frame stab (locals: %d)' % len(locs)); bad += 1; continue
        o, _, sz = fr[0]; ov = [x for x in locs if x[1] != 'ghidra_frame' and x[0] < o + sz and o < x[0] + x[2]]
        flag = ''
        if exp is not None and sz != exp: flag += ' SIZE-MISMATCH(expected %d)' % exp
        if ov: flag += ' OVERLAP:' + ','.join('%s@%d+%d' % (x[1],x[0],x[2]) for x in ov)
        if flag: bad += 1
        print('%s ghidra_frame off=%d size=%d  other-stack-locals=%d%s' % (fn, o, sz, len(locs) - 1, flag or '  OK'))
    sys.exit(1 if bad else 0)
main()
