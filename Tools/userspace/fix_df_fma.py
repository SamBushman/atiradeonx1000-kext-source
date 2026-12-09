#!/usr/bin/env python3
"""fix_df_fma.py FILE FIRSTLINE LASTLINE [--apply] - issue #244/#243 class: Ghidra prints a stock single-precision `fmadds`/`fmsubs`/`fnmsubs` as
`(float)(P * (double)Q + (double)R)`, which gcc compiles to a double fmadd + frsp (two roundings; the stock rounds once). Rewrites each such `(float)(...)` whose inner
expression has exactly one top-level +/- and one product side as `__builtin_fmaf((float)(P),(float)(Q),(float)(R))` (R negated for `-`, P negated for `R - P*Q`).
Shapes it does not understand (two products, several additive terms) are left alone and listed. Only lines FIRSTLINE..LASTLINE (1-based) are touched."""
import sys, re
def match(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == '(': d += 1
        elif s[j] == ')':
            d -= 1
            if d == 0: return j
    return -1
CASTRE = re.compile(r'^(const\s+)?(unsigned\s+)?(double|float|int|uint|undefined\d?|char|short|byte|ushort|longlong|ulonglong|code|void|struct\s+\w+|\w+_t)(\s*\*+)?(\s*\(\*\)\([^)]*\))?$')
def toplevel(s, ops):
    """indices of top-level binary operators from OPS; unary +-* (after an operator, a cast or '(') are skipped"""
    d = 0; out = []; prev = ''   # prev: 'operand' after an identifier/number/closing paren of a non-cast group, else 'op'
    i = 0; n = len(s)
    while i < n:
        c = s[i]
        if c in '([':
            j = match(s, i) if c == '(' else s.index(']', i)
            if j < 0: return out
            if d == 0:
                body = s[i+1:j]
                prev = 'op' if (c == '(' and CASTRE.match(body.strip())) else 'operand'
            i = j + 1; continue
        if c.isspace(): i += 1; continue
        if c in ops and prev == 'operand' and s[i:i+2] != '->':
            out.append(i); prev = 'op'; i += 1; continue
        if c.isalnum() or c in '_.':
            j = i
            while j < n and (s[j].isalnum() or s[j] in '_.'): j += 1
            prev = 'operand'; i = j; continue
        if s[i:i+2] == '->': prev = 'op'; i += 2; continue
        prev = 'op'; i += 1
    return out
def conv(inner):
    """inner: text between the parens of (float)( ... ) -> replacement or None"""
    adds = toplevel(inner, '+-')
    if len(adds) != 1: return None
    k = adds[0]; op = inner[k]; L = inner[:k].strip(); R = inner[k+1:].strip()
    def prod(t):
        m = toplevel(t, '*')
        if len(m) != 1: return None
        return t[:m[0]].strip(), t[m[0]+1:].strip()
    pl, pr = prod(L), prod(R)
    if pl and pr: return None
    if pl:
        a, b = pl; c = R
        return '__builtin_fmaf((float)(%s),(float)(%s),(float)(%s%s))' % (a, b, '' if op == '+' else '-', c if op == '+' else '(' + c + ')')
    if pr:
        a, b = pr; c = L
        if op == '+': return '__builtin_fmaf((float)(%s),(float)(%s),(float)(%s))' % (a, b, c)
        return '__builtin_fmaf(-(float)(%s),(float)(%s),(float)(%s))' % (a, b, c)
    return None
def run(text):
    skipped = []; n = 0
    while True:
        pos = [m.start() for m in re.finditer(r'\(float\)\(', text)]
        done = False
        for p in reversed(pos):
            o = p + len('(float)')
            e = match(text, o)
            if e < 0: continue
            inner = text[o+1:e]
            if '(float)(' in inner and False: continue
            r = conv(inner)
            if r is None: continue
            if '__builtin_fmaf' in inner and False: continue
            text = text[:p] + r + text[e+1:]; n += 1; done = True; break
        if not done: break
    return text, n
if __name__ == '__main__':
    f, a, b = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); apply = '--apply' in sys.argv
    L = open(f).read().split('\n')
    # join statement-wise: process a window as one text so multi-line expressions work
    seg = '\n'.join(L[a-1:b]); new, n = run(seg)
    print('%s lines %d-%d: %d rewrites' % (f, a, b, n))
    if apply: open(f, 'w').write('\n'.join(L[:a-1] + new.split('\n') + L[b:]))
