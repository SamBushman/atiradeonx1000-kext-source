#!/usr/bin/env python3
"""indirect_arity.py PPC_DIR STOCK_BINARY [--all]  (issue #335: call sites that drop an argument register that is live-in from an earlier statement)

For every indirect call (`bctrl`) in the stock words of each function the C owns:
  slot  = the vtable / function-pointer offset the stock loads the target from (`lwz rT,OFF(rV); mtctr rT; bctrl`);
  wrote = the argument registers r4..r10 written since the previous call (or the function entry) - a value the callee can read without any argument-setting statement.
For every C call through `(**(code **)(<expr> + 0xOFF))(args)` (also `(*(code *)(..))`, `((T (*)(..))..)` is not covered) the number of C arguments.
The C sites of one function with one slot are paired with the stock sites of that slot in address order (equal counts only; otherwise COUNT-MISMATCH).
Per slot the corpus-wide maximum C arity is the slot's arity prior (a slot is one method of one class family, so a site with FEWER arguments than another site of the same slot
is suspicious).  Classes:
  +MINORITY       suffix: the identical callee expression text is called elsewhere with MORE arguments at least as often as with this site's count (strongest signal)
  STALE-LATER     k < slot-max and only a LATER missing register was written (a temp: low value)
  STALE-LIVE      the C passes k < slot-max arguments AND the stock wrote r(3+k) (the first missing one) since the previous call  -> the callee reads the stale register (isNodeReady part_044.c:8849)
  ARITY-LOWER     k < slot-max, but the stock wrote none of the missing registers in the window (the register may still be live from an earlier window: review)
  COUNT-MISMATCH  the function has different numbers of stock and C sites for the slot (inlining / duplicated call): not paired
Prints one row per STALE-LIVE / ARITY-LOWER / COUNT-MISMATCH site (with --all also OK rows) and a per-class summary."""
import sys, re, glob, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock_words
d, b = sys.argv[1:3]; ALL = '--all' in sys.argv
SW = stock_words.StockWords(b)

def writes(w):
    """GPR written by instruction word w (None if none / not modelled)"""
    op = w >> 26; rt = (w >> 21) & 31; ra = (w >> 16) & 31
    if op in (14, 15, 12, 13, 7, 8, 32, 33, 34, 35, 40, 41, 42, 43): return rt
    if op in (24, 25, 26, 27, 28, 29, 21, 20, 23): return ra
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 23, 87, 279, 343, 311, 55, 119, 375, 20, 339, 19, 83, 234, 457, 489): return rt
        if xo in (444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284, 476, 119 + 0): return ra
    return None

def is_call(w): return (w >> 26) == 18 and (w & 1) or w in (0x4e800421, 0x4e800021)

def stock_sites(a, size):
    """[(addr, slotoff or None, set(written arg regs 4..10 since the previous call))]"""
    sites = []; wrote = set(); lastlwz = {}
    for x in range(a, a + size, 4):
        w = SW.word(x)
        if w is None: break
        if w == 0x4e800421:
            ctr = None
            for y in range(x - 4, max(a, x - 32) - 4, -4):          # mtctr rS (mtspr 9)
                v = SW.word(y)
                if v is not None and (v & 0xfc1fffff) == 0x7c0903a6: ctr = (v >> 21) & 31; break
            off = lastlwz.get(ctr)
            sites.append((x, off, set(wrote)))
        if is_call(w): wrote = set(); lastlwz = {}; continue
        r = writes(w)
        if r is not None:
            if 4 <= r <= 10: wrote.add(r)
            lastlwz.pop(r, None)
            if (w >> 26) == 32: lastlwz[r] = w & 0xffff if (w & 0x8000) == 0 else (w & 0xffff) - 0x10000
        if ((w >> 26) == 18 and not (w & 1)) or w in (0x4e800020, 0x4e800420): wrote = set(); lastlwz = {}       # an unconditional branch / blr / bctr ends the straight-line path: what follows is another path (glprog executeInitializer 0x97b9e3e0 block)
    return sites

def balanced(s, i):
    dep = 0; j = i
    while j < len(s):
        c = s[j]
        if c == '(': dep += 1
        elif c == ')':
            dep -= 1
            if dep == 0: return j
        j += 1
    return -1

DUMMY = re.compile(r'^\s*\(?\w*\)?\s*(?:stale\w*|passThrough\w*|in_[rf]\d+|unaff_\w+|unused\w*|param_?\d+Unused|undefined\d*\s*\w*)\s*$')
def arity(args):
    """number of C arguments up to the last one that is not a decompiler dummy (staleArgR6, passThroughR5, in_r7 ...): trailing dummies carry no information about the callee's arity"""
    if not args.strip(): return 0
    parts = []; dep = 0; cur = ''
    for c in args:
        if c in '([': dep += 1
        elif c in ')]': dep -= 1
        if c == ',' and dep == 0: parts.append(cur); cur = ''
        else: cur += c
    parts.append(cur)
    while len(parts) > 1 and DUMMY.match(parts[-1]): parts.pop()
    return len(parts)

CALL = re.compile(r'\(\*+\s*\(code \*+\)\s*\(')
def c_sites(body):
    """[(slot offset, nargs, line text)] in text order"""
    out = []
    flat = re.sub(r'\s+', ' ', body)
    for m in CALL.finditer(flat):
        e = balanced(flat, m.start())      # the `(**(code **)(...))` group, ends at the `)` closing the whole callee expression
        if e < 0: continue
        k = e + 1
        while k < len(flat) and flat[k] == ' ': k += 1
        if k >= len(flat) or flat[k] != '(': continue
        e2 = balanced(flat, k)
        if e2 < 0: continue
        off = None
        seg = flat[m.start():e + 1]
        mo = re.search(r'\+\s*(0x[0-9a-f]+|\d+)\s*\)+$', seg)
        if mo: off = int(mo.group(1), 0)
        elif re.search(r'\(\*+\s*\(code \*+\)\s*\(\s*\*+\s*\w+\s*\)\s*\)\s*$', seg): off = 0
        out.append((off, arity(flat[k + 1:e2]), flat[max(0, m.start() - 20):e2 + 1][:160], seg))
    return out

hdr = re.compile(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n', re.M)
funcs = []
for p in sorted(glob.glob(d + '/part_*.c') + glob.glob(d + '/unowned_code/part_*.c')):
    t = open(p, errors='replace').read(); ms = list(hdr.finditer(t))
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(t)
        funcs.append((os.path.relpath(p, d), m.group(1), int(m.group(2), 16), int(m.group(3)), t[m.end():end]))

slotmax = collections.defaultdict(int); exprmax = collections.defaultdict(int); exprhist = collections.defaultdict(collections.Counter)
per = []
for (p, n, a, sz, body) in funcs:
    cs = c_sites(body)
    for off, k, _, seg in cs:
        if off is not None: slotmax[off] = max(slotmax[off], k)
        exprmax[seg] = max(exprmax[seg], k); exprhist[seg][k] += 1
    per.append((p, n, a, sz, cs))

cls = collections.Counter(); rows = []
for p, n, a, sz, cs in per:
    ss = stock_sites(a, sz)
    for off in sorted({s[1] for s in ss if s[1] is not None} | {c[0] for c in cs if c[0] is not None}):
        S = [s for s in ss if s[1] == off]; C = [c for c in cs if c[0] == off]
        if len(S) != len(C):
            cls['COUNT-MISMATCH'] += 1; rows.append(('COUNT-MISMATCH', p, n, a, off, 'stock %d / C %d' % (len(S), len(C)), '')); continue
        for s, c in zip(S, C):
            k = c[1]; mx = slotmax[off]
            if k >= mx:
                cls['OK'] += 1
                if ALL: rows.append(('OK', p, n, a, off, 'stock 0x%x' % s[0], c[2]))
                continue
            missing = [r for r in range(3 + k, 3 + mx) if r in s[2]]
            kind = 'STALE-LIVE' if (3 + k) in missing else ('STALE-LATER' if missing else 'ARITY-LOWER')       # the FIRST missing argument register is written: the argument list is contiguous (r3..), so a gap register (written r9 only) is a temp, not an argument
            h = exprhist[c[3]]; sib = sum(v for j, v in h.items() if j > k) >= h[k]       # this site is the MINORITY arity of its callee expression (isNodeReady: 1 site with 1 argument against 3 with 2)
            if sib: kind += '+MINORITY'
            cls[kind] += 1
            rows.append((kind, p, n, a, off, 'stock 0x%x wrote r%s; C passes %d, slot max %d; same-expression arities %s' % (s[0], ','.join(map(str, missing)) or '-', k, mx, dict(sorted(exprhist[c[3]].items()))), c[2]))
for r in rows: print('\t'.join(str(x) if not isinstance(x, int) else hex(x) for x in r))
print('SUMMARY', dict(cls), 'functions', len(funcs), 'slots', len(slotmax), file=sys.stderr)
