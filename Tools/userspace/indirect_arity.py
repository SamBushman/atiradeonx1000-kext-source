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
import sys, re, glob, os, collections, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock_words
d, b = sys.argv[1:3]; ALL = '--all' in sys.argv
SW = stock_words.StockWords(b)

def writes(w):
    """GPR written by instruction word w (None if none / not modelled)"""
    op = w >> 26; rt = (w >> 21) & 31; ra = (w >> 16) & 31
    if op in (14, 15, 12, 13, 7, 8, 32, 33, 34, 35, 40, 41, 42, 43): return rt
    if op in (28, 29): return None       # andi./andis. write RA only as the scratch of a condition test (GLEngine getters: `andi. r9,r0,0x100`)
    if op in (24, 25, 26, 27, 21, 20, 23): return ra
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 23, 87, 279, 343, 311, 55, 119, 375, 20, 339, 19, 83, 234, 457, 489): return rt
        if xo in (444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284, 476, 119 + 0): return ra
    return None

def is_call(w): return (w >> 26) == 18 and (w & 1) or w in (0x4e800421, 0x4e800021)

def stock_sites(a, size):
    """[(addr, slotoff or None, set(written arg regs 4..10 since the previous call))]"""
    sites = []; wrote = set(); lastlwz = {}; rcv = None
    for x in range(a, a + size, 4):
        w = SW.word(x)
        if w is None: break
        if w == 0x4e800421:
            ctr = None
            for y in range(x - 4, max(a, x - 32) - 4, -4):          # mtctr rS (mtspr 9)
                v = SW.word(y)
                if v is not None and (v & 0xfc1fffff) == 0x7c0903a6: ctr = (v >> 21) & 31; break
            off = lastlwz.get(ctr)
            sites.append((x, off, set(wrote), rcv))
        if is_call(w): wrote = set(); lastlwz = {}; rcv = None; continue
        r = writes(w); lastlwz_prev = dict(lastlwz)
        if r is not None:
            if r == 3: rcv = ((w & 0xffff) ^ 0x8000) - 0x8000 if (w >> 26) == 32 else None       # displacement of `lwz r3,D(rX)`: the receiver
            if 4 <= r <= 10: wrote.add(r)
            lastlwz.pop(r, None)
            if (w >> 26) == 31 and ((w >> 1) & 0x3ff) == 444 and ((w >> 21) & 31) == ((w >> 11) & 31) and ((w >> 21) & 31) in lastlwz_prev: lastlwz[r] = lastlwz_prev[(w >> 21) & 31]       # `or rD,rS,rS` copies the loaded target (or r12,r0,r0 ; mtspr ctr,r12)
            if (w >> 26) == 32: lastlwz[r] = w & 0xffff if (w & 0x8000) == 0 else (w & 0xffff) - 0x10000
        if ((w >> 26) == 18 and not (w & 1)) or w in (0x4e800020, 0x4e800420): wrote = set(); rcv = None       # (the target-load tracking `lastlwz` survives: the vtable load may sit in a predecessor block) an unconditional branch / blr / bctr ends the straight-line path: what follows is another path (glprog executeInitializer 0x97b9e3e0 block)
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

DUMMY = re.compile(r'^\s*\(?\w*\)?\s*(?:stale\w*|passThrough\w*|in_[rf]\d+|unaff_\w+|param_?\d+Unused|undefined\d*\s*\w*)\s*$')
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

def c_recv(args):
    """displacement the C loads its first argument from (`scheduler[3]` -> 0xc, `*(int *)(X + 0x38)` -> 0x38, `*x` -> 0), None when it is not a plain load"""
    dep = 0; a0 = ''
    for c in args:
        if c in '([': dep += 1
        elif c in ')]': dep -= 1
        if c == ',' and dep == 0: break
        a0 += c
    a0 = re.sub(r'^\s*(\(\s*[A-Za-z_][\w ]*\*+\s*\)\s*)+', '', a0.strip())
    m = re.fullmatch(r'\w+\[(0x[0-9a-f]+|\d+)\]', a0)
    if m: return 4 * int(m.group(1), 0)
    m = re.fullmatch(r'\*\s*\(\s*\w[\w ]*\*+\s*\)\s*\(\s*[^()]*?\+\s*(0x[0-9a-f]+|\d+)\s*\)', a0)
    if m: return int(m.group(1), 0)
    m = re.fullmatch(r'\*\s*\w+', a0)
    if m: return 0
    return None

MACRO = {}
def load_macros():
    for p in glob.glob(d + '/**/*.h', recursive=True) + glob.glob(d + '/part_*.c') + glob.glob(d + '/unowned_code/part_*.c'):
        for m in re.finditer(r'^#define\s+(\w+)\s+\(?\s*(0x[0-9a-f]+|\d+)\s*\)?\s*(?:/\*.*)?$', open(p, errors='replace').read(), re.M): MACRO.setdefault(m.group(1), m.group(2))
load_macros()
def expand(t): return re.sub(r'\b[A-Za-z_]\w*\b', lambda m: MACRO.get(m.group(0), m.group(0)), t) if MACRO else t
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
        seg = flat[m.start():e + 1]; segx = expand(seg)
        mo = re.search(r'\+\s*(0x[0-9a-f]+|\d+)\s*\)+$', segx) or re.search(r'\(\(unsigned char \*\)\s*(0x[0-9a-f]+|\d+)\)\s*\+\s*\w+\s*\)+$', segx) or re.search(r'\(\s*(0x[0-9a-f]+|\d+)\s*\+\s*[\w()* ]+\)\s*\)$', segx)
        if mo: off = int(mo.group(1), 0)
        elif re.search(r'\(\*+\s*\(code \*+\)\s*\(\s*\*+\s*\w+\s*\)\s*\)\s*$', seg): off = 0
        out.append((off, arity(flat[k + 1:e2]), flat[max(0, m.start() - 20):e2 + 1][:160], seg, c_recv(expand(flat[k + 1:e2]))))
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
    for off, k, _, seg, _r in cs:
        if off is not None: slotmax[off] = max(slotmax[off], k)
        exprmax[seg] = max(exprmax[seg], k); exprhist[seg][k] += 1
    per.append((p, n, a, sz, cs))

def pairing(ss, cs):
    """-> (pairs [(stock, c)], unpaired stock, unpaired C): first by (slot, receiver displacement) groups of equal size, then the leftovers of a slot when their counts are equal"""
    pairs = []; us = []; uc = []
    keys = {(s[1], s[3]) for s in ss if s[1] is not None and s[3] is not None} & {(c[0], c[4]) for c in cs if c[0] is not None and c[4] is not None}
    ps, pc = set(), set()
    for key in sorted(keys, key=str):
        S = [i for i, s in enumerate(ss) if (s[1], s[3]) == key]; C = [i for i, c in enumerate(cs) if (c[0], c[4]) == key]
        if len(S) == len(C):
            for i, j in zip(S, C): pairs.append((ss[i], cs[j])); ps.add(i); pc.add(j)
    for off in {s[1] for s in ss if s[1] is not None} | {c[0] for c in cs if c[0] is not None}:
        S = [i for i, s in enumerate(ss) if s[1] == off and i not in ps]; C = [i for i, c in enumerate(cs) if c[0] == off and i not in pc]
        if len(S) == len(C):
            for i, j in zip(S, C): pairs.append((ss[i], cs[j])); ps.add(i); pc.add(j)
    us = [s for i, s in enumerate(ss) if i not in ps and s[1] is not None]; uc = [c for j, c in enumerate(cs) if j not in pc and c[0] is not None]
    return pairs, us, uc, [s for s in ss if s[1] is None]

cls = collections.Counter(); rows = []
nowrite = collections.defaultdict(lambda: [0, 0])      # (callee expr, arity) -> [paired sites that did NOT write r(3+arity) in the window, paired sites]
allpairs = []
for p, n, a, sz, cs in per:
    pr, us, uc, nos = pairing(stock_sites(a, sz), cs)
    allpairs.append((p, n, a, pr, us, uc, nos))
    for x, c in pr:
        e = nowrite[(c[3], c[1])]; e[1] += 1; e[0] += (3 + c[1]) not in x[2]

for p, n, a, pr, us, uc, nos in allpairs:
    cls['paired sites'] += len(pr)
    for s in nos: cls['UNPAIRED stock: slot not recovered (target not a plain `lwz rT,OFF(rV); mtctr`: computed / register-indirect callee)'] += 1
    for s in us:
        why = 'no C site of this slot in the function (inlined / merged / other call form)' if not any(c[0] == s[1] for _, _, _, _, _, cc, _ in [(0, 0, 0, 0, 0, uc, 0)] for c in cc) and not any(c[0] == s[1] for pp in pr for c in [pp[1]]) else 'count differs for this slot (stock/C site counts not equal after receiver pairing)'
        cls['UNPAIRED stock: ' + why] += 1
        rows.append(('UNPAIRED-STOCK', p, n, a, s[1], 'stock 0x%x' % s[0], why))
    for c in uc:
        cls['UNPAIRED C: no stock bctrl for this slot pairs (decompiler duplicated / merged / slot differs)'] += 1
        rows.append(('UNPAIRED-C', p, n, a, c[0], 'C', c[2]))
    for s, c in pr:
        off = c[0]; k = c[1]; mx = slotmax[off]
        if k >= mx:
            cls['OK'] += 1
            if ALL: rows.append(('OK', p, n, a, off, 'stock 0x%x' % s[0], c[2]))
            continue
        missing = [r for r in range(3 + k, 3 + mx) if r in s[2]]
        kind = 'STALE-LIVE' if (3 + k) in missing else ('STALE-LATER' if missing else 'ARITY-LOWER')
        h = exprhist[c[3]]; sib = sum(v for j, v in h.items() if j > k) >= h[k]
        if sib: kind += '+MINORITY'
        cls[kind] += 1
        rows.append((kind, p, n, a, off, 'stock 0x%x wrote r%s; C passes %d, slot max %d; same-expression arities %s; sites of this arity not writing r%d: %d/%d' % (s[0], ','.join(map(str, missing)) or '-', k, mx, dict(sorted(h.items())), 3 + k, nowrite[(c[3], k)][0], nowrite[(c[3], k)][1]), c[2]))
for r in rows: print('\t'.join(str(x) if not isinstance(x, int) else hex(x) for x in r))
print('SUMMARY', json.dumps(dict(cls)), 'functions', len(funcs), 'slots', len(slotmax), file=sys.stderr)
