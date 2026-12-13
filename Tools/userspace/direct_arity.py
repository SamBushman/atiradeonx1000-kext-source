#!/usr/bin/env python3
"""direct_arity.py PPC_DIR STOCK_BINARY [--all]  (issue #335, direct calls)

For every direct call (`bl T`) in the stock words of each function the C owns, where T is a function the C also owns (a `/* name @ 0xADDR (N bytes) */` block):
  reads(T)  = the argument registers r3..r10 the callee READS before it writes them on some path from its entry (forward walk over the callee's own words;
              a call, `blr`, `bctr` or a loop revisit ends a path; the callee's own pass-through to a deeper callee is not followed -> under-reports);
  wrote     = the argument registers written since the previous call on the straight-line path to the `bl` (same window rule as indirect_arity.py).
The C calls `T(args)` of the function are paired with the stock `bl T` sites in order (equal counts only; a call whose arguments include a float/double is skipped:
Darwin shifts the GPR slots).  The C arity is the full argument count (a `passThroughR4`/`staleArgR5` argument IS passed).
  DIRECT-STALE   the callee reads r(3+k) (k = C arity) AND the stock wrote it in the window: the C leaves a register the callee reads and the stock set up
  DIRECT-READ    the callee reads r(3+k) but the stock did not write it in the window (live from an earlier statement or the caller's own incoming register): review
Prints one row per site and a summary on stderr."""
import sys, re, glob, os, collections, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock_words
d, b = sys.argv[1:3]; ALL = '--all' in sys.argv
SW = stock_words.StockWords(b)

def sx(v, bits): return v - (1 << bits) if v & (1 << (bits - 1)) else v
def writes(w):
    op = w >> 26; rt = (w >> 21) & 31; ra = (w >> 16) & 31
    if op in (14, 15, 12, 13, 7, 8, 32, 33, 34, 35, 40, 41, 42, 43): return rt
    if op in (28, 29): return None
    if op in (24, 25, 26, 27, 21, 20, 23): return ra
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 23, 87, 279, 343, 311, 55, 119, 375, 339, 19, 83, 234, 457, 489, 20): return rt
        if xo in (444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284): return ra
    return None
ARITH = {266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 0, 32}
LOGIC = {444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284, 467}
LOADX = {23, 87, 279, 343, 55, 119, 311, 375}
STOREX = {151, 215, 407, 150, 183, 247, 439, 724}
def reads(w):
    op = w >> 26; rs = (w >> 21) & 31; ra = (w >> 16) & 31; rb = (w >> 11) & 31; r = set()
    if op in (7, 8, 12, 13, 10, 11): r.add(ra)
    elif op in (14, 15):
        if ra: r.add(ra)
    elif op in (24, 25, 26, 27, 28, 29, 21, 23): r.add(rs)
    elif op == 20: r.update((rs, ra))
    elif op in (32, 33, 34, 35, 40, 41, 42, 43, 48, 49, 50, 51, 52, 53, 54, 55):
        if ra or op in (33, 35, 41, 43, 49, 51, 53, 55): r.add(ra)
    elif op in (36, 37, 38, 39, 44, 45, 46, 47): r.update((rs, ra)) if ra else r.add(rs)
    elif op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in ARITH: r.update((ra, rb))
        elif xo in LOGIC: r.update((rs, rb) if xo not in (824, 26, 954, 922, 467) else (rs,))
        elif xo in LOADX: r.update((ra, rb)) if ra else r.add(rb)
        elif xo in STOREX: r.update((rs, rb)); r.add(ra) if ra else None
    return r
def is_call(w): return ((w >> 26) == 18 and (w & 1)) or w in (0x4e800421, 0x4e800021)

def callee_reads(a, sz, memo={}):
    """argument registers r3..r10 read before written on some path from the entry"""
    if a in memo: return memo[a]
    found = set(); seen = set(); stack = [(a, frozenset(range(3, 11)))]
    while stack and len(seen) < 4000:
        pc, live = stack.pop()
        while a <= pc < a + sz:
            if (pc, live) in seen: break
            seen.add((pc, live)); w = SW.word(pc)
            if w is None: break
            for rr in reads(w):
                if rr in live: found.add(rr)
            wr = writes(w)
            if wr in live: live = live - {wr}
            op = w >> 26
            if w == 0x4e800020 or w == 0x4e800420 or is_call(w): break           # blr / bctr / any call ends the path
            if op == 18:                                                         # b target
                t = (pc + sx(w & 0x3fffffc, 26)) if not (w & 2) else sx(w & 0x3fffffc, 26)
                pc = t; continue
            if op == 16:                                                         # bc: both ways
                t = (pc + sx(w & 0xfffc, 16)) if not (w & 2) else sx(w & 0xfffc, 16)
                stack.append((t, live))
            pc += 4
        if not live: break
    memo[a] = found; return found

def window(a, site):
    wrote = set()
    for x in range(a, site, 4):
        w = SW.word(x)
        if w is None: break
        if is_call(w) or (((w >> 26) == 18 and not (w & 1)) or w in (0x4e800020, 0x4e800420)): wrote = set(); continue
        r = writes(w)
        if r is not None and 3 <= r <= 10: wrote.add(r)
    return wrote

DUMMY = re.compile(r'^\s*\(?\w*\)?\s*(?:stale\w*|passThrough\w*|in_[rf]\d+|unaff_\w+|param_?\d+Unused|undefined\d*\s*\w*)\s*$')
FLT = re.compile(r'\b(?:double|float)\b|\b\d+\.\d+\b|\bf\d+\b|\bstaleFpr|incomingFpr|forwardedFloat|fArg|dArg')
def split_args(args):
    parts = []; dep = 0; cur = ''
    for c in args:
        if c in '([': dep += 1
        elif c in ')]': dep -= 1
        if c == ',' and dep == 0: parts.append(cur); cur = ''
        else: cur += c
    parts.append(cur); return [p for p in parts] if args.strip() else []
def balanced(s, i):
    dep = 0
    for j in range(i, len(s)):
        if s[j] == '(': dep += 1
        elif s[j] == ')':
            dep -= 1
            if dep == 0: return j
    return -1

hdr = re.compile(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n', re.M)
funcs = []; byname = {}; byaddr = {}
for p in sorted(glob.glob(d + '/part_*.c') + glob.glob(d + '/unowned_code/part_*.c')):
    t = open(p, errors='replace').read(); ms = list(hdr.finditer(t))
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(t)
        f = (os.path.relpath(p, d), m.group(1), int(m.group(2), 16), int(m.group(3)), t[m.end():end]); funcs.append(f)
        byname.setdefault(m.group(1), f[2]); byaddr[f[2]] = (m.group(1), f[3])

def c_calls(body, name):
    flat = re.sub(r'\s+', ' ', body); out = []
    for m in re.finditer(r'(?<![\w.>])(?:\(\s*\w[\w ]*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*)?\(?' + re.escape(name) + r'\)?\s*\(', flat):
        k = flat.find('(', m.end() - 1)
        e = balanced(flat, k)
        if e < 0: continue
        args = split_args(flat[k + 1:e])
        floaty = any(FLT.search(a) for a in args)
        out.append((len(args), floaty, flat[max(0, m.start() - 10):e + 1][:150]))
    return out

cls = collections.Counter(); rows = []
for (p, n, a, sz, body) in funcs:
    sites = collections.defaultdict(list); wrote = set(); lastcall = a
    for x in range(a, a + sz, 4):
        w = SW.word(x)
        if w is None: break
        if (w >> 26) == 18 and (w & 1) and not (w & 2):
            t = x + sx(w & 0x3fffffc, 26)
            if t in byaddr and t != a: sites[t].append((x, window(lastcall, x)))
        if is_call(w) or (((w >> 26) == 18 and not (w & 1)) or w in (0x4e800020, 0x4e800420)): lastcall = x + 4
    for t, S in sites.items():
        cn, csz = byaddr[t]
        if csz < 8: continue
        C = c_calls(body, cn)
        if len(C) != len(S): cls['unpaired(count)'] += len(S); continue
        rd = callee_reads(t, csz)
        for (x, wr), (k, floaty, txt) in zip(S, C):
            if floaty: cls['skipped(float arg)'] += 1; continue
            if k >= 8: cls['OK'] += 1; continue
            need = [r for r in sorted(rd) if r >= 3 + k]
            wn = [r for r in need if r in wr]
            if (3 + k) in rd and (3 + k) in wr: kind = 'DIRECT-STALE'
            elif (3 + k) in rd: kind = 'DIRECT-READ'
            else: cls['OK'] += 1; continue
            cls[kind] += 1
            rows.append((kind, p, n, a, cn, 'stock 0x%x callee reads r%s, stock wrote r%s; C passes %d' % (x, ','.join(map(str, need)), ','.join(map(str, wn)) or '-', k), txt))
for r in rows: print('\t'.join(str(x) if not isinstance(x, int) else hex(x) for x in r))
print('SUMMARY', json.dumps(dict(cls)), 'functions', len(funcs), file=sys.stderr)
