#!/usr/bin/env python3
"""fix_r3_returns.py PARTS_DIR r3_live_ret_candidates.tsv [--dry] [--track] - make the corpus return what the stock returns in r3 (issue #324, criterion 1 "fixed").

Rows are the stock functions whose r3 at `blr` is a CALL result / the ENTRY r3 / a TAILCALL while the C has a bare `return;` or no value return (r3_live_ret.py).
At -O0 such C works by register luck (nothing between the last call and the return writes r3); the COVERAGE=1 (-finstrument-functions) image breaks it.

Default mode rewrites only what is unambiguous in the C text:
  ENTRY only      : the first parameter is never assigned / address-taken -> each bare `return;` (and a fall-off-the-end) returns `(int)<p0>`;
                    a function without parameters gains a K&R `arg0` (as fix_identity_ret.py).
  CALL / TAILCALL : EVERY exit is immediately preceded by a plain call statement -> that call becomes `return (int)<call>;`.
--track additionally handles the remaining rows (mixed sources, exits not directly after a call, reassigned parameter) by carrying r3 in a local `rr_`:
  `int rr_ = (int)<p0>;` first (arg0 for no parameter); a statement-level call `f(..);` becomes `rr_ = (int)f(..);`; `lhs = f(..);` becomes `rr_ = (int)f(..); lhs = rr_;`;
  each bare `return;` (and the closing brace) returns `rr_`. A function with a call-looking token anywhere else (condition, nested argument, for-header, call through a
  cast) is LEFT ALONE, as is anything else not understood; skipped rows are printed as `SKIP<TAB>reason<TAB>part<TAB>name<TAB>addr`.
Edits part_*.c in place (--dry only lists). Prints `FIX<TAB>kind<TAB>part<TAB>name<TAB>addr`; stderr: counters."""
import sys, re, glob, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audit_r3_tracking as AUD
parts, cands = sys.argv[1:3]; dry = '--dry' in sys.argv; trk = '--track' in sys.argv
VOID = set(); NEEDINT = set(); AUD.load_fpret(parts)
for _dn in ('decls.h', 'extra_decls.h'):
    _dp = os.path.join(parts, _dn)
    if os.path.exists(_dp):
        for _m in re.finditer(r'^extern\s+void\s+\**\s*(\w+)\s*\(', open(_dp, errors='replace').read(), re.M): VOID.add(_m.group(1))
FPRET = set('sqrt pow exp exp2 log log2 log10 sin cos tan atan atan2 asin acos floor ceil fabs fmod ldexp frexp modf trunc sqrtf powf'.split()) | {'_' + x for x in 'sqrt pow exp exp2 log log2 log10 sin cos tan atan atan2 asin acos floor ceil fabs fmod ldexp frexp modf trunc sqrtf powf'.split()}
for _dn in ('decls.h', 'extra_decls.h'):
    _dp = os.path.join(parts, _dn)
    if os.path.exists(_dp):
        for _m in re.finditer(r'^extern\s+(?:double|float)\s+\**\s*(\w+)\s*\(', open(_dp, errors='replace').read(), re.M): FPRET.add(_m.group(1))
ASMMAC = set()       # ghidra_c.h macros that expand to __asm__ statements (dataCacheBlockTouch ...): an instruction, not a call - never wrapped in `rr_ = (int)`, never a call for tracking (x23 experiment: "parse error before 'asm'")
for _gh in glob.glob(os.path.join(parts, '**', 'ghidra_c.h'), recursive=True):
    for _m in re.finditer(r'^#define\s+(\w+)\([^)]*\)\s+__asm__', open(_gh, errors='replace').read(), re.M): ASMMAC.add(_m.group(1))
def callee_name(call):
    m = re.match(r'^(?:\([^)]*\)\s*)*\(?\s*(?:\([^)]*\)\s*)?([A-Za-z_]\w*)', call.strip())
    return m.group(1) if m else None
def rcall(call):
    """`(int)call`, except a callee the corpus declares void: `(int)voidcall()` does not compile, so it is called through an int-returning function-pointer type (the value is whatever r3 the callee leaves, as in the stock)"""
    c = call.strip(); c2 = strip_casts(c)
    c = re.sub(r'\(\s*\(\s*void\s*\(\s*\*\s*\)', '((int (*)', c, count=1)       # `((void (*)())f)(args)`: a callee the decompile typed void through a cast
    mp = re.match(r'^\(\s*\(\s*int\s*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*(\w+)\s*\)\s*\(', c)
    if mp and mp.group(1) in VOID: NEEDINT.add(mp.group(1))      # the corpus already calls it through a function-pointer cast (the link step unwraps it): the callee must be int
    m = re.match(r'^([A-Za-z_]\w*)\s*\((.*)\)$', c2, re.S)
    if m and m.group(1) in VOID:
        NEEDINT.add(m.group(1)); return '((int (*)())%s)(%s)' % (m.group(1), m.group(2))     # the link step unwraps this cast to a direct call, so the callee itself becomes int (its bare `return;` is unchanged)
    return '(int)' + c

CONTROL_KW = ('if', 'else', 'while', 'do', 'for', 'switch', 'case', 'default', 'return', 'break', 'continue', 'goto')
NOTCALL = set(CONTROL_KW) | {'sizeof', 'defined'}

def balanced_end(s, i):
    d = 0
    for k in range(i, len(s)):
        if s[k] == '(': d += 1
        elif s[k] == ')':
            d -= 1
            if d == 0: return k
    return -1

def split_assign(st):
    d = 0
    for i, c in enumerate(st):
        if c in '([': d += 1
        elif c in ')]': d -= 1
        elif c == '=' and d == 0:
            prev = st[i-1] if i else ''; nxt = st[i+1] if i+1 < len(st) else ''
            if nxt == '=' or prev in '=!<>+-*/%&|^': return None
            return st[:i].strip(), st[i+1:].strip().rstrip(';').strip()
    return None

def strip_casts(expr):
    while True:
        m = re.match(r'^\(\s*(?:const\s+)?[A-Za-z_][\w\s\*]*\)\s*(?=[\w(])', expr)
        if not m: return expr
        expr = expr[m.end():]

def is_single_call(expr):
    e = strip_casts(expr.strip())
    m = re.match(r'^[A-Za-z_]\w*\s*\(', e)
    if m: return balanced_end(e, m.end() - 1) == len(e) - 1
    if e.startswith('('):                      # call through a parenthesised callee: ((int (*)())fn)(args)
        c = balanced_end(e, 0)
        if c > 0 and e[c+1:].lstrip()[:1] == '(': return balanced_end(e, len(e) - len(e[c+1:].lstrip())) == len(e) - 1       # `(**(code **)(p)) (args)`: Ghidra puts a space before the argument list
    return False

NOTCALL_PFX = ('STACKARG', 'GH_', '__builtin', 'CONCAT', 'SUB', 'ZEXT', 'SEXT', 'sizeof', '__attribute__')
NOTCALL_TYPES = {'int', 'uint', 'char', 'short', 'long', 'unsigned', 'void', 'float', 'double', 'struct', 'byte', 'bool', 'ushort', 'undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8', 'code', 'const'}
def has_other_call(text):
    st = text.strip()
    if st.startswith(('/*', '*', '//', '#', 'struct ', 'typedef ', '} ', '};')): return False
    for mm in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', st):
        n = mm.group(1)
        if n in NOTCALL or n in NOTCALL_TYPES or n.startswith(NOTCALL_PFX): continue
        return True
    if re.search(r'\(\s*\*+\s*\)\s*\(', st): return True
    return bool(re.search(r'\(\s*\*\*', st) and re.search(r'\w\s*\)\s*\(', st))     # `(**(T ( **)(args))fnptr)(...)`: a call through a pointer-to-function-pointer

def fp_cast_call(call):
    return bool(re.search(r'\(\s*(?:double|float)\s*\(\s*\*+\s*\)', call)) or bool(re.match(r'^\s*\(\s*(?:double|float)\s*\)', call))     # ((double (*)())f)(args): the callee is typed float/double through a cast

def helper_name(call):
    n = callee_name(call)
    return bool(n) and (n.startswith(NOTCALL_PFX) or re.match(r'^_?(?:rest|save)[fgv]\d*$', n) is not None)       # + the register save/restore millicode (never writes r3)       # GH_U2F / CONCAT / SUB / ... : a Ghidra helper that is an expression, not a call

def classify(st):
    if st == 'return;': return ('ret', None, None)
    if re.match(r'^return\b', st): return ('valret', None, None)
    if not st.endswith(';') or '{' in st or '}' in st: return ('other', None, None)
    if re.match(r'^(?:%s)\b' % '|'.join(CONTROL_KW), st): return ('other', None, None)
    body = st[:-1].strip()
    if callee_name(body) in ASMMAC and is_single_call(body): return ('asmstmt', None, None)
    if is_single_call(body):
        if callee_name(body) in FPRET or helper_name(body) or fp_cast_call(body): return ('other', None, None)       # a callee that returns in f1: its r3 is not a result, `(int)` of it would convert the float
        if re.match(r'^(?:\([^)]*\)\s*)*__builtin', body.strip()): return ('other', None, None)       # __builtin_eh_return & co: void, no r3
        return ('call', None, body)
    a = split_assign(body)
    if a and is_single_call(a[1]) and callee_name(a[1]) not in FPRET and not helper_name(a[1]) and not fp_cast_call(a[1]) and not re.match(r'^(?:\([^)]*\)\s*)*__builtin', a[1].strip()): return ('assigncall', a[0], a[1])
    return ('other', None, None)

def join_stmts(body):
    """merge a statement that continues on following lines (a call whose argument list wraps) into one line, so it is classified as ONE statement (a wrapped call used to look like a non-call and its result never reached rr_).
    A trailing `/* ... */` comment is ignored when deciding whether a line is complete, a line inside a multi-line comment is never joined, and a continuation is only attempted for a line that
    holds an open parenthesis (a wrapped argument list); anything else is copied unchanged (the first version joined struct member lines that end in `/* -0x3b0 */` and swallowed code into the comment: the glprog image crashed)"""
    out = []; acc = None; incom = False; depth = 0
    lines = body.split('\n')
    for idx, ln in enumerate(lines):
        st = ln.strip()
        if incom:
            out.append(ln)
            if '*/' in st: incom = False
            continue
        if acc is None and st.startswith('/*') and '*/' not in st:
            incom = True; out.append(ln); continue
        code = re.sub(r'/\*.*?\*/', '', st).strip()
        if acc is not None:
            acc += ' ' + code; depth += code.count('(') - code.count(')')
            if depth <= 0 and code.endswith((';', '{', '}')): out.append(acc); acc = None; depth = 0
            continue
        d = code.count('(') - code.count(')')
        if code and d > 0 and not code.endswith((';', '{', '}', ':')) and not code.startswith(('#', '//', '/*')):
            acc = ln.rstrip(); depth = d; continue
        if code and d == 0 and not code.endswith((';', '{', '}', ':', ',')) and not code.startswith(('#', '//', '/*')) and code.split()[0] not in ('if', 'while', 'for', 'switch', 'else', 'do', 'case', 'default'):   # `[x =] CALLNAME` or `(*fp)` / `(**(code **)(...))` with the argument list on the next line(s): `(first,last,...);` (a wrapped call statement or assignment)
            k = idx + 1
            while k < len(lines) and not lines[k].strip(): k += 1
            if k < len(lines) and lines[k].strip().startswith('('):
                acc = ln.rstrip(); depth = 0; continue
        out.append(ln)
    if acc is not None: out.append(acc)
    return '\n'.join(out)

SAFE32 = {'int', 'uint', 'undefined4', 'undefined', 'long', 'ulong', 'unsigned int', 'unsigned', 'signed int', 'unsigned long', 'dword', 'size_t', 'uintptr_t', 'intptr_t', 'code', 'void', 'int32_t', 'uint32_t', 'u32', 'i32'}
track_why = ['']
def decl_type(name, text):
    """declared type of `name` (local, K&R parameter or ANSI parameter) -> (base, nstars) or None if no declaration is found"""
    q = re.escape(name)
    m = re.search(r'^[ \t]*((?:unsigned\s+|signed\s+|const\s+|struct\s+|union\s+|enum\s+)*[A-Za-z_]\w*)\s*(\**)\s*%s\s*(\[[^\]]*\])?\s*[;,=]' % q, text, re.M) \
        or re.search(r'[(,]\s*((?:unsigned\s+|signed\s+|const\s+|struct\s+|union\s+|enum\s+)*[A-Za-z_]\w*)\s*(\**)\s*%s\s*(\[[^\]]*\])?\s*[,)]' % q, text)
    if not m: return None
    return (re.sub(r'\s+', ' ', m.group(1)).strip(), len(m.group(2)) + (1 if m.group(3) else 0))

def lhs_is_32bit(lhs, pre, text):
    """source-level gate: the receiver of the call result must be exactly int/pointer/32-bit and every cast on the way must not narrow. -> (ok, description)"""
    for c in re.findall(r'\(([^()]*)\)', pre):
        c = c.strip()
        if '*' in c or c in SAFE32: continue
        return False, 'cast (%s) on the call result' % c
    l = lhs.strip()
    if re.fullmatch(r'[A-Za-z_]\w*', l):
        t = decl_type(l, text)
        if t is None: return False, '%s: declaration not found' % l
        b, n = t
        if n > 0 or b in SAFE32: return True, '%s %s' % (b, '*' * n)
        return False, '%s: %s' % (l, b)
    ma = re.fullmatch(r'([A-Za-z_]\w*)\s*\[[^\]]*\]', l)       # name[idx] = call: the element type of the array
    if ma:
        t = decl_type(ma.group(1), text)
        if t is None: return False, '%s: declaration not found' % l
        b, n = t
        return (True, '%s[] of %s %s' % (ma.group(1), b, '*' * max(n - 1, 0))) if (n > 1 or b in SAFE32) else (False, '%s[]: %s' % (ma.group(1), b))
    m = re.match(r'^\*\s*\(\s*((?:unsigned\s+)?[A-Za-z_][\w ]*?)\s*(\**)\s*\)', l)       # *(T *)(...) = call
    if m:
        b, st = m.group(1).strip(), m.group(2)
        if len(st) >= 2 or (len(st) == 1 and b in SAFE32): return True, 'store through (%s %s)' % (b, st)
        return False, 'store through (%s %s)' % (b, st)
    return False, 'lhs form not analysed: %s' % l[:50]

WIDE = {'ulonglong', 'longlong', 'undefined8', 'double', 'float', 'uint64', 'int64', 'u64', 'i64'}
def wide_vars(body):
    """locals/params declared with a type wider than a 32-bit word (or floating point): `x = f(...)` with such an lhs must keep the full
    r3:r4 / f1 result, which `rr_ = (int)f(...); x = rr_` would truncate or convert (TIntermediate::removeChildNode: a ulonglong pool-allocator result whose high half is used)"""
    w = set()
    for m in re.finditer(r'^\s*(?:unsigned\s+|signed\s+|long\s+)*([A-Za-z_]\w*(?:\s+long)?)\s+(\**)\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*[;,=]', body, re.M):
        if m.group(2): continue          # a pointer to a wide type is a 32-bit pointer
        if m.group(1) in WIDE or m.group(1).endswith('long long') or m.group(1) == 'long long': w.add(m.group(3))
    return w

def pre_of(call):
    cs = call.strip(); return cs[:len(cs) - len(strip_casts(cs))]

def track_body(body, blk=''):
    new = []; lhs_used = set()
    wide = wide_vars(body)
    for ln in join_stmts(body).split('\n'):
        st = ln.strip(); kind, lhs, call = classify(st)
        ind = re.match(r'\s*', ln).group(0)
        if kind == 'asmstmt': new.append(ln)
        elif kind == 'ret': new.append(ind + 'return rr_;')
        elif kind == 'call': new.append('%srr_ = %s;' % (ind, rcall(call)))
        elif kind == 'assigncall':
            lm = re.match(r'^\W*([A-Za-z_]\w*)', lhs)
            if lm and lm.group(1) in wide: track_why[0] = 'lhs type wide: ' + lm.group(1); return None
            if lm: lhs_used.add(lm.group(1))
            ok32, why32 = lhs_is_32bit(lhs, pre_of(call), blk or body)
            if not ok32: track_why[0] = 'lhs type: ' + why32; return None
            cs = call.strip(); core = strip_casts(cs); pre = cs[:len(cs) - len(core)]       # `x = (double)f(...)`: the conversion stays on the assignment (an `(int)(double)` round trip adds float code)
            new.append('%srr_ = %s;' % (ind, rcall(core))); new.append('%s%s = %srr_;' % (ind, lhs, pre))
        else:
            if kind != 'valret' and has_other_call(st): return None
            new.append(ln)
    for nm in lhs_used:       # a call result later used as a 64-bit / float value: the callee returns more than r3 (r3:r4 pair, f1)
        q = re.escape(nm)
        if re.search(r'\((?:ulonglong|longlong|undefined8|double|float)\)\s*\(?\s*%s\b|SUB84\(\s*%s\b|SUB48\(\s*%s\b|\bCONCAT44\([^;]*\b%s\b|\b%s\s*>>\s*(?:0x20|32)\b|\(\s*\*\s*\(?\s*(?:double|float)\s*\*' % (q, q, q, q, q), body): return None
    t = len(new) - 1
    while t >= 0 and new[t].strip() == '': t -= 1
    if not (t >= 0 and new[t].strip().startswith('return')): new.insert(t + 1, '  return rr_;')
    return new

def exits_after_calls(body):
    lines = join_stmts(body).split('\n')
    idx = [j for j, ln in enumerate(lines) if ln.strip() == 'return;']
    tail = len(lines) - 1
    while tail >= 0 and lines[tail].strip() == '': tail -= 1
    exits = idx[:]
    if not (idx and idx[-1] == tail): exits.append(tail + 1)
    rep = {}
    for e in exits:
        j = e - 1
        while j >= 0 and lines[j].strip() == '': j -= 1
        if j < 0 or classify(lines[j].strip())[0] != 'call': return None
        rep[j] = e
    nl = lines[:]
    for j, e in sorted(rep.items(), reverse=True):
        nl[j] = '%sreturn %s;' % (re.match(r'\s*', lines[j]).group(0), rcall(lines[j].strip().rstrip(';')))
        if e < len(nl) and nl[e].strip() == 'return;': nl[e] = None
    return [x for x in nl if x is not None]

want = {}
for l in open(cands):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 5 and f[2].startswith('0x'): want[int(f[2], 16)] = (f[1], set(f[4].split('+')), len(f) >= 9 and 'OTHER' in f[8].split('+'))
stats = {}; voided = []
def count(k): stats[k] = stats.get(k, 0) + 1
for p in sorted(glob.glob(os.path.join(parts, 'part_*.c'))):
    t = open(p, errors='replace').read(); edits = []
    ms = list(re.finditer(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n', t, re.M))
    for i, m in enumerate(ms):
        a = int(m.group(2), 16); end = ms[i+1].start() if i+1 < len(ms) else len(t)
        if a not in want: continue
        name, live, mixed = want[a]; blk = t[m.end():end]
        def skip(why):
            count('SKIP ' + why); print('SKIP\t%s\t%s\t%s\t%s' % (why, os.path.basename(p), name, m.group(2)))
        if mixed: skip('OTHER exits: the stock returns a value the function loaded/computed on some exit (r3 is neither the entry argument nor a call result there); needs per-exit modelling'); continue
        hm = re.match(r'((?:int|void) ([\w]+))\(([^)]*)\)\n((?:  [^\n]*;\n)*)\{\n', blk)
        if not hm: skip('unparsed header'); continue
        body_start = hm.end(); close = blk.rstrip().rfind('}')
        if close < body_start: skip('no closing brace'); continue
        if re.search(r'/\* -0x[0-9a-f]+ \*/', blk[:close]) or 'The stock frame r1+' in blk[:close]:
            skip('frame object: the body declares its stack frame as ONE object at stock offsets; a new local would move it relative to the caller-visible stack args (glprog IdentifyBuiltIns: std::string copy of a null)'); continue
        body = blk[body_start:close]; params = hm.group(3).strip(); first = params.split(',')[0].strip() if params else ''
        if first and not re.fullmatch(r'\w+', first):
            mf = re.search(r'(\w+)\s*$', first); first = mf.group(1) if mf else ''
        src = set(live) - {'OTHER'}; new = None; kind = None
        assigned = bool(first) and bool(re.search(r'(?<![\w.])%s\s*(=[^=]|\+\+|--|[-+*/|&^]=)|&\s*%s\b|\+\+\s*%s\b|--\s*%s\b' % ((re.escape(first),) * 4), body))
        val0 = '(int)%s' % first if first else 'arg0'
        def with_arg0(head):
            if first: return head
            return head.replace('%s()' % hm.group(2), '%s(arg0)' % hm.group(2), 1).replace('\n{\n', '\n  int arg0;\n{\n', 1)
        if src == {'ENTRY'} and not assigned:
            if re.search(r'^\s+return\s+[^;\s]', body, re.M): skip('ENTRY: has value returns'); continue
            nb = re.sub(r'^(\s+)return;', r'\1return %s;' % val0, body, flags=re.M)
            if nb == body: nb = body + '  return %s;\n' % val0
            new = with_arg0(blk[:body_start]) + nb + blk[close:]; kind = 'ENTRY'
        elif src and src <= {'CALL', 'TAILCALL'}:
            nl = exits_after_calls(body)
            if nl is not None:
                new = blk[:body_start] + '\n'.join(nl) + blk[close:]; kind = 'CALL'
        if new is None and trk:
            track_why[0] = ''; nl = track_body(body, blk)
            if nl is None:
                skip(('track: ' + track_why[0]) if track_why[0] else 'track: call-looking token outside a statement-level call'); continue
            head = with_arg0(blk[:body_start])
            # `int rr_;` joins the locals and `rr_ = <entry r3>;` goes after the declaration block (the first blank line): an initialised declaration in front of the other locals
            # breaks the link step's frame-mirroring rewrite (duplicate locals in GLEngine)
            DECL = re.compile(r'^\s+(?:unsigned\s+|signed\s+|struct\s+|const\s+)*[A-Za-z_]\w*[\s\*]+\**\w+(?:\s*\[[^\]]*\])*\s*;\s*$')
            pos = next((j for j, x in enumerate(nl) if x.strip() != '' and not DECL.match(x)), len(nl))       # before the FIRST statement (the old "after the first blank line" put it after a `return` in a body with no declarations: rr_ returned uninitialised)
            while pos < len(nl) and nl[pos].strip() == '': pos += 1
            nl.insert(pos, '  rr_ = %s;' % val0)
            head = head[:-2] + '{\n  int rr_;\n' if head.endswith('{\n') else head
            new = head + '\n'.join(nl) + blk[close:]; kind = 'TRACK'
            nb = new[new.find('{\n') + 1:new.rstrip().rfind('}')]
            ntr_, bad_, init_ok_ = AUD.audit_body(nb)        # the independent whole-statement audit: a function with a call statement that is not tracked (any textual form) or an rr_ used before it is set is NOT rewritten
            if bad_ or not init_ok_: skip('audit: %s' % ('rr_ used before set' if not init_ok_ else 'untracked %s call: %s' % (bad_[0][0], bad_[0][1][:60]))); continue
        if new is None: skip('not mechanical without --track (%s)' % '+'.join(sorted(live))); continue
        if blk.startswith('void '):
            new = 'int ' + new[5:]; voided.append(hm.group(2)); kind += '+void'
        count(kind); print('FIX\t%s\t%s\t%s\t%s' % (kind, os.path.basename(p), name, m.group(2)))
        edits.append((m.end(), end, new))
    if edits and not dry:
        res = []; last = 0
        for s, e, nw in edits: res.append(t[last:s]); res.append(nw); last = e
        res.append(t[last:]); open(p, 'w').write(''.join(res))
if voided and not dry:
    for dn in ('decls.h', 'extra_decls.h'):
        dp = os.path.join(parts, dn)
        if not os.path.exists(dp): continue
        dt = open(dp, errors='replace').read(); vs = set(voided)
        dt2 = re.sub(r'^(extern\s+)void(\s+\**\s*)(\w+)(\s*\()', lambda m: m.group(1) + 'int' + m.group(2) + m.group(3) + m.group(4) if m.group(3) in vs else m.group(0), dt, flags=re.M)
        if dt2 != dt: open(dp, 'w').write(dt2)
if NEEDINT and not dry:
    vs = set(voided)
    for p in sorted(glob.glob(os.path.join(parts, 'part_*.c'))):
        t = open(p, errors='replace').read()
        t2 = re.sub(r'^void (\w+)\(', lambda m: 'int %s(' % m.group(1) if m.group(1) in NEEDINT else m.group(0), t, flags=re.M)
        if t2 != t: open(p, 'w').write(t2)
    for dn in ('decls.h', 'extra_decls.h'):
        dp = os.path.join(parts, dn)
        if os.path.exists(dp):
            dt = open(dp, errors='replace').read()
            dt2 = re.sub(r'^(extern\s+)void(\s+\**\s*)(\w+)(\s*\()', lambda m: m.group(1) + 'int' + m.group(2) + m.group(3) + m.group(4) if m.group(3) in NEEDINT else m.group(0), dt, flags=re.M)
            if dt2 != dt: open(dp, 'w').write(dt2)
    print('callees converted void->int for their callers:', len(NEEDINT), file=sys.stderr)
# a prototype that changed void->int must not leave a `((void (*)())name)(...)` call-site cast behind: gcc then sees a
# conflicting-type call and (measured on _InterpreterEmulateOp) drops the call and the code after it. Rewrite the casts.
CHG = set(NEEDINT) | set(voided)
if CHG and not dry:
    pat = re.compile(r'\(\s*\(\s*void(\s*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*)(\w+)\s*\)')
    nrw = 0
    for p in sorted(glob.glob(os.path.join(parts, 'part_*.c'))):
        t = open(p, errors='replace').read()
        def rw(m):
            global nrw
            if m.group(2) in CHG: nrw += 1; return '((int' + m.group(1) + m.group(2) + ')'
            return m.group(0)
        t2 = pat.sub(rw, t)
        if t2 != t: open(p, 'w').write(t2)
    print('void-typed call casts of converted callees rewritten to int:', nrw, file=sys.stderr)
print(stats, file=sys.stderr)
