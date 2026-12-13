#!/usr/bin/env python3
"""audit_r3_tracking.py PARTS_DIR r3_live_ret_candidates.tsv [--all] - STATIC check that fix_r3_returns.py left no call statement untracked (issue #324).

Independent of fix_r3_returns.py's line/joiner logic: the body of every function is reduced to whole statements (comments removed, whitespace collapsed, split at `;` `{` `}` at
parenthesis depth 0), so how a call is wrapped over lines does not matter. In every function that carries the tracking local `rr_` (a fixed TRACK function), every statement with a
TOP-LEVEL call (a call that is not inside another call's argument list) must be one of
    tracked : `rr_ = [casts]call(...)`  /  `return [casts]call(...)`              (the call's r3 reaches the return)
    explained: the callee returns in f1 or is a Ghidra expression helper (no r3 result), or the statement is `lhs = rr_` (no call).
Anything else is printed as `UNTRACKED<TAB>form<TAB>part<TAB>func<TAB>addr<TAB>statement` with the form: bare / assign / cond (if, while, for, switch header) / ternary / comma / multi
(several top-level calls in one statement) / cast-wrapped / other. Calls nested in the argument list of another call are counted (`nested`) and explained: they run BEFORE the outer call.
The report must be EMPTY, or every entry explained in the evidence.

Second check (`last call before return`): for every candidate row whose stock r3 source is CALL/TAILCALL and which is NOT an OTHER-exit/skip row, the fixed C must contain at least one tracked
call (`rr_ = call` or `return call`): `SOURCE-NOT-TRACKED` otherwise. With --all every candidate function is audited, not only those carrying `rr_`.
Prints a summary: functions audited, tracked / untracked / nested / explained call statements, CALL-sourced rows, and the rows whose call source is not tracked."""
import sys, re, glob, os
NOTCALL_KW = {'if', 'else', 'while', 'do', 'for', 'switch', 'case', 'default', 'return', 'break', 'continue', 'goto', 'sizeof', 'defined'}
TYPES = {'int', 'uint', 'char', 'short', 'long', 'unsigned', 'void', 'float', 'double', 'struct', 'byte', 'bool', 'ushort', 'undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8', 'code', 'const', 'ulong', 'ulonglong', 'longlong', 'signed'}
HELPER_PFX = ('STACKARG', 'GH_', '__builtin', 'CONCAT', 'SUB', 'ZEXT', 'SEXT', '__attribute__')
FPRET = set('sqrt pow exp exp2 log log2 log10 sin cos tan atan atan2 asin acos floor ceil fabs fmod ldexp frexp modf trunc sqrtf powf'.split())
FPRET |= {'_' + x for x in list(FPRET)}
ASMMAC = set()
def load_fpret(parts):
    for gh in glob.glob(os.path.join(parts, '**', 'ghidra_c.h'), recursive=True):
        ASMMAC.update(m.group(1) for m in re.finditer(r'^#define\s+(\w+)\([^)]*\)\s+__asm__', open(gh, errors='replace').read(), re.M))
    for dn in ('decls.h', 'extra_decls.h'):
        dp = os.path.join(parts, dn)
        if os.path.exists(dp):
            for m in re.finditer(r'^extern\s+(?:double|float)\s+\**\s*(\w+)\s*\(', open(dp, errors='replace').read(), re.M): FPRET.add(m.group(1))
    FPRET.update('_' + x for x in list(FPRET))

def strip_comments(s):
    s = re.sub(r'//[^\n]*', ' ', re.sub(r'/\*.*?\*/', ' ', s, flags=re.S))
    s = re.sub(r'"(?:[^"\\\n]|\\.)*"', '""', s)           # string literals (may hold ( ) [ ] ; { })
    return re.sub(r"'(?:[^'\\\n]|\\.)+'", "'c'", s)             # char literals such as ']'
def statements(body):
    s = re.sub(r'\s+', ' ', strip_comments(body)); out = []; cur = []; d = 0
    for c in s:
        if c in '([': d += 1
        elif c in ')]': d -= 1
        if d == 0 and c in ';{}':
            t = ''.join(cur).strip()
            if c == ';' : t += ';'
            if t: out.append(t)
            cur = []
        else: cur.append(c)
    t = ''.join(cur).strip()
    if t: out.append(t)
    return out
def match_close(s, i):
    d = 0
    for k in range(i, len(s)):
        if s[k] == '(': d += 1
        elif s[k] == ')':
            d -= 1
            if d == 0: return k
    return -1
def find_calls(st):
    """[(start, end_of_arglist, name, depth_inside_other_call_args)] for every call in the statement"""
    calls = []
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', st):
        n = m.group(1)
        if n in NOTCALL_KW or n in TYPES: continue
        # a cast `(type)(expr)` / `(type *)` is not a call: the name is a type keyword handled above; `name (` after a type-ish word inside a declaration is rare in bodies
        e = match_close(st, m.end() - 1)
        if e > 0: calls.append((m.start(), e, n))
    for m in re.finditer(r'\)\s*\(', st):          # call through a cast function pointer: ((T (*)(..))fn)(args)  /  (**(T (**)(..))fp)(args)
        b = m.start(); d = 0; k = b
        while k >= 0:
            if st[k] == ')': d += 1
            elif st[k] == '(':
                d -= 1
                if d == 0: break
            k -= 1
        if k < 0: continue
        grp = st[k:b + 1]
        if re.search(r'\(\s*\*+\s*\)\s*\(', grp) or re.match(r'\(\s*\*', grp):
            e = match_close(st, m.end() - 1)
            if e > 0: calls.append((k, e, '*fnptr'))
    calls = sorted(set(calls))
    res = []
    for (s, e, n) in calls:
        nested = any(s2 < s and e2 > e and not (s2 == s) and s2 < s <= e2 for (s2, e2, n2) in calls if (s2, e2) != (s, e))
        # a call whose start lies inside ANOTHER call's span, but the other is `(**(..))fp(` wrapper start: treat wrapper groups as part of the same call
        res.append((s, e, n, nested))
    return res
def top_calls(st):
    cs = find_calls(st); top = []
    for (s, e, n, nested) in cs:
        inside = False
        for (s2, e2, n2, _) in cs:
            if (s2, e2) != (s, e) and s2 <= s and e2 >= e and not (s2 == s):
                # span containment: the enclosing call must have this one inside ITS argument list (after its own callee token); a fnptr wrapper contains its callee expression, which is not an arg
                inside = True
        if not inside: top.append((s, e, n))
    return top, len(cs) - len(top)

LABEL = re.compile(r'^(?:(?:case\s+[^:;{}]+|default|[A-Za-z_]\w*)\s*:\s*)+(?!:)')
def classify_stmt(st):
    st = LABEL.sub('', st, count=1) if not st.startswith(('if', 'while', 'for', 'switch', 'return', 'rr_')) or st.startswith('case') else st
    top, nested = top_calls(st)
    if not top: return None, nested, st
    st0 = st.rstrip(';').strip()
    names = [n for (_, _, n) in top]
    if all(n in FPRET or n.startswith(HELPER_PFX) or n in ASMMAC for n in names): return ('explained', 'f1 callee / helper / asm intrinsic'), nested, st
    def all_to_rr(): return all(re.search(r'\brr_\s*=\s*(?:\([^()]*\)\s*)*\(?\s*$', st0[:c0]) for (c0, _, _) in top)       # every top-level call is `rr_ = [casts]call(...)` (also inside a condition)
    if re.match(r'^(?:if|while|for|switch)\b', st0): return (('tracked', 'in condition') if all_to_rr() else ('UNTRACKED', 'cond')), nested, st
    if len(top) > 1: return (('tracked', 'multi') if all_to_rr() else ('UNTRACKED', 'multi')), nested, st
    s, e, n = top[0]
    full = (e == len(st0) - 1)
    m = re.match(r'^(?:rr_\s*=|return\b)', st0)
    if m and full and re.fullmatch(r'(?:\s|\((?!\s*\w+\s*\()|\([^()]*\)\s*)*', st0[m.end():s]): return ('tracked', ''), nested, st      # prefix = rr_ = / return + casts/parens only
    if '?' in st0: return ('UNTRACKED', 'ternary'), nested, st
    if re.search(r',(?![^()]*\))', st0[:s]) or re.search(r'\)\s*,', st0[e:]): return ('UNTRACKED', 'comma'), nested, st
    if st0[:s].strip() == '' and full: return ('UNTRACKED', 'bare'), nested, st
    if re.match(r'^[^=]*=[^=]', st0[:s] + '=') and re.match(r'^[^()]*(?:\[[^\]]*\])?[^()]*=\s*((?:\([^()]*\)\s*)*)$', st0[:s]) and full: return ('UNTRACKED', 'assign'), nested, st
    if re.match(r'^\s*\(', st0) and st0[:s].strip() != '': return ('UNTRACKED', 'cast-wrapped'), nested, st
    return ('UNTRACKED', 'other'), nested, st

def audit_body(body):
    """-> (n_tracked, [(form, statement)] untracked, init_ok): init_ok = the first statement that mentions rr_ (after the declaration) assigns it"""
    ntr = 0; bad = []; first = None
    for st in statements(body):
        if first is None and re.search(r'\brr_\b', st) and not re.match(r'^int\s+rr_\s*;', st): first = st
        kind, nested, _ = classify_stmt(st)
        if kind is None: continue
        if kind[0] == 'tracked': ntr += 1
        elif kind[0] == 'UNTRACKED': bad.append((kind[1], st))
    init_ok = first is None or bool(re.match(r'^rr_\s*=', first))
    return ntr, bad, init_ok

if __name__ == '__main__':
    parts, cands = sys.argv[1:3]; allf = '--all' in sys.argv
    load_fpret(parts)
    want = {}
    for l in open(cands):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 5 and f[2].startswith('0x'): want[int(f[2], 16)] = (f[1], set(f[4].split('+')), len(f) >= 9 and 'OTHER' in f[8].split('+'))
    stats = {'functions': 0, 'tracked': 0, 'untracked': 0, 'nested': 0, 'explained': 0, 'rows_call_source': 0, 'rows_call_source_fixed': 0, 'rows_call_source_not_tracked': 0}
    forms = {}
    bad_src = []
    for p in sorted(glob.glob(os.path.join(parts, 'part_*.c'))):
        t = open(p, errors='replace').read()
        ms = list(re.finditer(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n', t, re.M))
        for i, m in enumerate(ms):
            a = int(m.group(2), 16); end = ms[i+1].start() if i+1 < len(ms) else len(t); blk = t[m.end():end]
            fixed = bool(re.search(r'\brr_\b', blk))
            if not (fixed or (allf and a in want)): continue
            bi = blk.find('{\n'); body = blk[bi+1:blk.rstrip().rfind('}')] if bi >= 0 else blk
            stats['functions'] += 1; ntr = 0
            if not audit_body(body)[2]: stats['init_after_use'] = stats.get('init_after_use', 0) + 1; print('RR-NOT-INITIALISED-FIRST\t%s\t%s\t%s' % (os.path.basename(p), m.group(1), m.group(2)))
            for st in statements(body):
                kind, nested, _ = classify_stmt(st)
                stats['nested'] += nested
                if kind is None: continue
                if kind[0] == 'tracked': stats['tracked'] += 1; ntr += 1
                elif kind[0] == 'explained': stats['explained'] += 1
                else:
                    stats['untracked'] += 1; forms[kind[1]] = forms.get(kind[1], 0) + 1
                    print('UNTRACKED\t%s\t%s\t%s\t%s\t%s' % (kind[1], os.path.basename(p), m.group(1), m.group(2), st[:160]))
            if a in want:
                name, live, mixed = want[a]
                if live & {'CALL', 'TAILCALL'}:
                    stats['rows_call_source'] += 1
                    if fixed and not mixed:
                        stats['rows_call_source_fixed'] += 1
                        if ntr == 0: stats['rows_call_source_not_tracked'] += 1; print('SOURCE-NOT-TRACKED\t%s\t%s\t%s' % (os.path.basename(p), m.group(1), m.group(2)))
    print('SUMMARY', stats, 'untracked-by-form', forms, file=sys.stderr)
    print('SUMMARY', stats, 'untracked-by-form', forms)
