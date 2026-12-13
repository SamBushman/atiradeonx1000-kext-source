#!/usr/bin/env python3
"""reg_live_ret.py PPC_DIR STOCK_BINARY f1|r4  (issue #324 / #335 sibling: the f1 and the r4 (second word of a 64-bit return) analogue of r3_live_ret.py)

For every function the C owns: which definition of the register reaches each `blr` / tail `b` / tail `bctr` of the STOCK function:
  ENTRY  the function's incoming value (an argument: f1 = first FP argument, r4 = second word / second argument)
  CALL   the result of a call (bl / bctrl) or of a tail call
  OTHER  computed or loaded by the function itself
The C return type (the header line) is read; `fp` = double/float, `64` = longlong/ulonglong/undefined8, otherwise `int`/`void`/pointer.
A function is a CANDIDATE when the stock returns ENTRY/CALL/OTHER in the register on some exit, the C does NOT return that kind of value (f1: C not fp; r4: C not 64-bit),
and at least one stock caller READS the register after the call before writing it (callers_read).  For the f1 mode the opposite class UNINIT is also listed: the C returns a
double/float that is a LOCAL never assigned (undefined behaviour kept alive by the compiler's register choice).
Output columns: class, part, name, addr, size, stock kinds, C type, callers (bl sites), callers reading the register, detail."""
import sys, re, glob, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock_words
d, b, mode = sys.argv[1:4]
SW = stock_words.StockWords(b)
R = 1 if mode == 'f1' else 4
def sx(v, bits): return v - (1 << bits) if v & (1 << (bits - 1)) else v
def is_call(w): return ((w >> 26) == 18 and (w & 1)) or w in (0x4e800421, 0x4e800021)

def gpr_writes(w):
    op = w >> 26; rt = (w >> 21) & 31; ra = (w >> 16) & 31
    if op in (14, 15, 12, 13, 7, 8, 32, 33, 34, 35, 40, 41, 42, 43): return rt
    if op in (28, 29): return ra
    if op in (24, 25, 26, 27, 21, 20, 23): return ra
    if op == 46 and False: return None
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 23, 87, 279, 343, 311, 55, 119, 375, 339, 19, 83, 234, 457, 489, 20, 21, 53, 151 - 0): return rt if xo != 151 else None
        if xo in (444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284): return ra
    return None
def fpr_writes(w):
    op = w >> 26; frt = (w >> 21) & 31
    if op in (48, 49, 50, 51, 59, 63):
        if op == 63 and ((w >> 1) & 0x3ff) in (0, 32, 64, 38, 70, 134, 583 - 0): return None     # fcmpu/fcmpo/mcrfs/mtfsb*/mffs writes handled loosely
        return frt
    if op == 31 and ((w >> 1) & 0x3ff) in (535, 567, 599, 631): return frt
    return None
def fpr_reads(w):
    op = w >> 26; s = set()
    if op in (59, 63):
        xo10 = (w >> 1) & 0x3ff; xo5 = (w >> 1) & 31; fa, fb, fc = (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
        if op == 63 and xo10 in (0, 32): s.update((fa, fb))                         # fcmpu / fcmpo
        elif op == 63 and xo10 in (12, 14, 15, 40, 72, 136, 264, 583, 711, 814, 815, 846): s.add(fb)   # frsp fctiw(z) fneg fmr fnabs fabs ...
        elif xo5 in (18, 20, 21): s.update((fa, fb))
        elif xo5 == 25: s.update((fa, fc))
        elif xo5 in (24, 26): s.add(fb)
        elif xo5 in (23, 28, 29, 30, 31): s.update((fa, fb, fc))
    elif op in (52, 53, 54, 55): s.add((w >> 21) & 31)
    elif op == 31 and ((w >> 1) & 0x3ff) in (663, 695, 727, 759): s.add((w >> 21) & 31)
    return s
def gpr_reads(w):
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
        if xo in (266, 40, 104, 235, 491, 459, 75, 11, 10, 8, 136, 138, 200, 202, 233, 0, 32): r.update((ra, rb))
        elif xo in (444, 28, 316, 24, 536, 792, 824, 26, 954, 922, 124, 60, 412, 476, 284, 467): r.add(rs); r.add(rb)
        elif xo in (23, 87, 279, 343, 55, 119, 311, 375, 535, 567, 599, 631): r.update((ra, rb)) if ra else r.add(rb)
        elif xo in (151, 215, 407, 150, 183, 247, 439, 724, 663, 695, 727, 759): r.update((rs, ra, rb))
    return r
def writes(w): return fpr_writes(w) if mode == 'f1' else gpr_writes(w)
def reads(w): return fpr_reads(w) if mode == 'f1' else gpr_reads(w)

def exit_kinds(a, sz):
    """reaching definition kinds of the register at each exit; forward walk with (pc, kind) states"""
    kinds = collections.Counter(); seen = set(); stack = [(a, 'ENTRY')]; n = 0
    while stack and n < 20000:
        pc, k = stack.pop()
        while a <= pc < a + sz:
            if (pc, k) in seen: break
            seen.add((pc, k)); n += 1; w = SW.word(pc)
            if w is None: break
            op = w >> 26
            if w == 0x4e800020: kinds[k] += 1; break
            if w == 0x4e800420: kinds['CALL'] += 1; break                          # bctr: tail call
            if is_call(w):
                k = 'CALL'
            else:
                if writes(w) == R: k = 'OTHER'
                if op == 18 and not (w & 1):
                    t = (pc + sx(w & 0x3fffffc, 26)) if not (w & 2) else sx(w & 0x3fffffc, 26)
                    if not (a <= t < a + sz): kinds['CALL'] += 1; break           # b to another function: tail call
                    pc = t; continue
                if op == 16:
                    t = (pc + sx(w & 0xfffc, 16)) if not (w & 2) else sx(w & 0xfffc, 16)
                    stack.append((t, k))
            pc += 4
    return kinds

hdr = re.compile(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n', re.M)
funcs = []
for p in sorted(glob.glob(d + '/part_*.c') + glob.glob(d + '/unowned_code/part_*.c')):
    t = open(p, errors='replace').read(); ms = list(hdr.finditer(t))
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(t)
        funcs.append((os.path.relpath(p, d), m.group(1), int(m.group(2), 16), int(m.group(3)), t[m.end():end]))
byaddr = {f[2]: f for f in funcs}

# callers: direct bl sites; does the caller read the register after the call before writing it?
callers = collections.defaultdict(list)
for (p, n, a, sz, body) in funcs:
    for x in range(a, a + sz, 4):
        w = SW.word(x)
        if w is not None and (w >> 26) == 18 and (w & 1) and not (w & 2):
            t = x + sx(w & 0x3fffffc, 26)
            if t in byaddr: callers[t].append(x)
def reads_after(x):
    for y in range(x + 4, x + 4 + 40, 4):
        w = SW.word(y)
        if w is None: return False
        if R in reads(w): return True
        if writes(w) == R: return False
        if is_call(w) or w in (0x4e800020, 0x4e800420) or ((w >> 26) == 18 and not (w & 1)): return False
    return False

def ctype(body):
    m = re.match(r'(?:/\*.*?\*/\s*)?((?:unsigned |signed )?[A-Za-z_][\w ]*?[\s\*]+)\**\w+\s*\(', body)
    h = body.split('\n', 1)[0]
    m = re.match(r'([A-Za-z_][\w ]*?)\s*\**\s*[\w]+\s*\(', h)
    return (m.group(1).strip() if m else '?')
FP = {'double', 'float'}; W64 = {'longlong', 'ulonglong', 'undefined8', 'long long', 'unsigned long long'}
out = []; cnt = collections.Counter()
for (p, n, a, sz, body) in funcs:
    ty = ctype(body); isfp = ty in FP; is64 = ty in W64
    kinds = exit_kinds(a, sz)
    if not kinds: continue
    cr = [x for x in callers.get(a, []) if reads_after(x)]
    if os.environ.get('NAMES') and re.search(os.environ['NAMES'], n): print('NAME', n, hex(a), dict(kinds), 'C', ty, 'callers', len(callers.get(a, [])), 'readers', [hex(x) for x in cr])
    stock_has = set(kinds)
    if mode == 'f1':
        if not isfp and cr:
            cnt['CANDIDATE'] += 1; out.append(('CANDIDATE', p, n, a, sz, dict(kinds), ty, len(callers.get(a, [])), len(cr), 'C returns %s; callers read f1 after the call' % ty))
        elif isfp:
            # a returned double/float local that is never assigned
            m = re.search(r'^  (?:double|float) (\w+);', body, re.M)
            for rm in re.finditer(r'return (\w+);', body):
                v = rm.group(1)
                if re.search(r'^  (?:double|float) %s;' % re.escape(v), body, re.M) and not re.search(r'(?<![\w.])%s\s*(=|\+\+|--)|&\s*%s\b' % (re.escape(v), re.escape(v)), body):
                    cnt['UNINIT'] += 1; out.append(('UNINIT', p, n, a, sz, dict(kinds), ty, len(callers.get(a, [])), len(cr), 'returns the never-assigned local %s' % v)); break
    else:
        if not is64 and cr and stock_has - {'ENTRY'}:
            cnt['CANDIDATE'] += 1; out.append(('CANDIDATE', p, n, a, sz, dict(kinds), ty, len(callers.get(a, [])), len(cr), 'C returns %s; the stock sets r4 on exit (%s) and callers read r4 after the call' % (ty, '/'.join(sorted(stock_has)))))
for r in out: print('\t'.join(hex(x) if isinstance(x, int) and x > 4096 else str(x) for x in r))
print('SUMMARY', mode, dict(cnt), 'functions', len(funcs), file=sys.stderr)
