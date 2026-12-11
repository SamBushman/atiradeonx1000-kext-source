#!/usr/bin/env python3
"""asm_func_compare.py A.s B.s [FUNC...] - compare the compiler's assembly (gcc -S, Darwin ppc) of functions between two builds.
Per function: IDENTICAL, SHIFT(k) (identical but every r1-relative displacement / `addi rX,r1,N` immediate of the frame differs by the same constant k, stwu/frame-size lines and lmw/stmw save areas excluded),
or DIFF with the first differing lines. Local labels (L123, LC4, Lm$...) are renumbered by first occurrence. With no FUNC: every function present in both."""
import re, sys
def funcs(path):
    d = {}; cur = None; out = []
    for l in open(path, errors='replace'):
        l = l.rstrip('\n')
        m = re.match(r'^([A-Za-z_][A-Za-z0-9_$.]*):', l)
        if m and not re.match(r'L(\d|C\d|_|m\$|BB)', m.group(1)):
            if cur: d[cur] = out
            cur = m.group(1); out = []; continue
        if cur: out.append(l.strip())
    if cur: d[cur] = out
    return d
def norm(lines):
    lab = {}
    def sub(m):
        return lab.setdefault(m.group(0), 'LBL%d' % len(lab))
    res = []
    for l in lines:
        if not l or l.startswith(('.align', '.p2align', '.globl', '.private_extern', '.section', '.text', '.data', '.cstring', '.literal', '.set')) : continue
        l = re.sub(r'(?<![A-Za-z0-9_])(L[0-9A-Za-z_$]+|LC[0-9]+)', sub, l)
        res.append(l)
    return res
FR = re.compile(r'(-?\d+)\(r1\)|addi (r\d+),r1,(-?\d+)')
def cmp(a, b):
    a = norm(a); b = norm(b)
    if a == b: return 'IDENTICAL', []
    if len(a) != len(b): return 'DIFF', ['%d vs %d lines' % (len(a), len(b))] + firstdiff(a, b)
    shifts = set(); bad = []
    for x, y in zip(a, b):
        if x == y: continue
        if re.match(r'(stwu r1,-\d+\(r1\)|addi r1,r1,\d+)$', x) and x.split()[0] == y.split()[0]: continue
        mx = FR.search(x); my = FR.search(y)
        if mx and my and not x.startswith(('stwu', 'lwz r1', 'addi r1')):
            ex = FR.sub('F', x); ey = FR.sub('F', y)
            nx = int(mx.group(1) or mx.group(3)); ny = int(my.group(1) or my.group(3))
            if ex == ey: shifts.add(ny - nx); continue
        bad.append('%s   ->   %s' % (x, y))
    if bad: return 'DIFF', bad[:6]
    return ('SHIFT(%s)' % ','.join(map(str, sorted(shifts))), [])
def firstdiff(a, b):
    import difflib
    out = []
    for l in difflib.unified_diff(a, b, lineterm='', n=0):
        if l[:1] in '+-' and l[:3] not in ('+++', '---'): out.append(l)
        if len(out) >= 8: break
    return out
A = funcs(sys.argv[1]); B = funcs(sys.argv[2])
names = sys.argv[3:] or [k for k in A if k in B]
cnt = {}
for n in names:
    if n not in A or n not in B: print('MISSING', n); continue
    c, d = cmp(A[n], B[n]); key = c.split('(')[0]; cnt[key] = cnt.get(key, 0) + 1
    if c != 'IDENTICAL' or len(sys.argv) > 3:
        print('%-12s %s' % (c, n))
        for x in d: print('      ' + x)
print('TOTAL', len(names), cnt)
