#!/usr/bin/env python3
"""function_diff_classify.py OLD_DIS NEW_DIS FUNCLIST - per function: IDENTICAL / REGALLOC / FRAME / OTHER between two `otool -tV` dumps.
Normalisation as image_function_diff.py (big constants and symbols masked). REGALLOC = same mnemonics, a consistent register bijection (r0/r1 fixed) maps old to new, immediates equal.
FRAME = as REGALLOC but only r1-relative displacements/addi-r1 immediates differ. Prints the instruction pairs that differ after the bijection is applied."""
import re, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from width_audit import load_ours
from image_function_diff import norm_ops
REG = re.compile(r'\br(\d+)\b')

def split_ops(o): return o
def analyse(a, b):
    if len(a) != len(b): return 'LENGTH', ['%d vs %d instructions' % (len(a), len(b))]
    mp = {}; inv = {}; frame = []; other = []
    for (_, m1, o1), (_, m2, o2) in zip(a, b):
        if m1 != m2: other.append('%s %s -> %s %s' % (m1, o1, m2, o2)); continue
        n1, n2 = norm_ops(o1), norm_ops(o2)
        r1 = REG.findall(n1); r2 = REG.findall(n2)
        t1 = REG.sub('R', n1); t2 = REG.sub('R', n2)
        # r1-relative displacement compare
        if t1 != t2:
            fr1 = re.search(r'(-?0x[0-9a-f]+|-?\d+)\(r1\)', o1); fr2 = re.search(r'(-?0x[0-9a-f]+|-?\d+)\(r1\)', o2)
            ad1 = re.match(r'(r\d+),r1,(\S+)$', o1); ad2 = re.match(r'(r\d+),r1,(\S+)$', o2)
            if (fr1 and fr2) or (ad1 and ad2):
                frame.append('%s %s -> %s %s' % (m1, o1, m2, o2))
                t1 = t2 = ''
            else: other.append('%s %s -> %s %s' % (m1, o1, m2, o2)); continue
        for x, y in zip(r1, r2):
            if x in ('0', '1') or y in ('0', '1'):
                if x != y: other.append('%s %s -> %s %s (r0/r1 swap)' % (m1, o1, m2, o2))
                continue
            if mp.setdefault(x, y) != y or inv.setdefault(y, x) != x: other.append('%s %s -> %s %s (bijection broken)' % (m1, o1, m2, o2)); break
    if other: return 'OTHER', other[:6]
    if frame: return 'FRAME', frame[:6]
    if any(k != v for k, v in mp.items()): return 'REGALLOC', ['bijection ' + ' '.join('r%s>r%s' % kv for kv in sorted(mp.items()) if kv[0] != kv[1])]
    return 'IDENTICAL', []

def main():
    old = load_ours(sys.argv[1]); new = load_ours(sys.argv[2])
    names = [l.strip() for l in open(sys.argv[3]) if l.strip()]
    cnt = {}
    for n in names:
        k = n if n in old else ('_' + n if '_' + n in old else None)
        if k is None or k not in new: print('MISSING', n); cnt['MISSING'] = cnt.get('MISSING', 0) + 1; continue
        c, d = analyse(old[k], new[k]); cnt[c] = cnt.get(c, 0) + 1
        print('%-9s %s' % (c, k))
        for x in d: print('     ' + x)
    print('TOTAL', len(names), cnt)
main()
