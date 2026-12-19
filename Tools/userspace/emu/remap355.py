#!/usr/bin/env python3
"""remap355.py HEAD354_IMG HEAD355_IMG IN.tsv|IN.data OUT [--runner h355] (fork F, Dec 19): rewrite head-354 offsets for head355.
Rules (checked on e548fc14 -> 2e55d28b): text symbols +0x40 (all calls/pads inside the 8 unwind rows verified instruction-identical at +0x40), data symbols mostly -8 (by symbol name).
TSV: FNFUZZ_LAND=SS:RS:SP:RP[:SEL] -> RS,RP +0x40 (when they are plain head offsets, not equal to the stock site = sc rows); FNFUZZ_STUBFN/ENDAT SADDR=RADDR[:..] -> RADDR mapped by head symbol (fallback +0x40 for text);
runner name solver_run*_h354.sh -> _h355.sh, 'head354' -> 'head355' in the file name is the caller's business. DATA files (lines `NAME<TAB>stock<TAB>head`): head mapped by symbol name."""
import sys, re, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
A, B, IN, OUT = sys.argv[1:5]
a = sr.load_macho(A)[2]; b = sr.load_macho(B)[2]
nb = {}
for k, v in b.items(): nb.setdefault(v, k)
def sym_map(off):
    n = a.get(off)
    if n and n in nb: return nb[n]
    return None
TEXT_MAX = 0xe0000
def mapoff(off):
    m = sym_map(off)
    if m is not None: return m
    return off + 0x40 if off < TEXT_MAX else off - 8
def fix_item(it):
    sa, rest = it.split('=', 1); a_ = rest.split(':', 1)
    return '%s=%x%s' % (sa, mapoff(int(a_[0], 16)), (':' + a_[1]) if len(a_) > 1 else '')
out = []
if IN.endswith('.data'):
    for l in open(IN):
        q = l.rstrip('\n').split('\t')
        if len(q) == 3: q[2] = '%x' % mapoff(int(q[2], 16))
        out.append('\t'.join(q))
else:
    for l in open(IN):
        l = l.rstrip('\n')
        m = re.search(r'FNFUZZ_LAND=([0-9a-f]+):([0-9a-f]+):([0-9a-f]+):([0-9a-f]+)(:-?\d+)?', l)
        if m:
            ss, rs, sp, rp = m.group(1, 2, 3, 4)
            nrs = rs if rs == ss else '%x' % (int(rs, 16) + 0x40)
            nrp = rp if rp == sp else '%x' % (int(rp, 16) + 0x40)
            l = l.replace(m.group(0), 'FNFUZZ_LAND=%s:%s:%s:%s%s' % (ss, nrs, sp, nrp, m.group(5) or ''))
        def sub(mm):
            return mm.group(1) + ','.join(fix_item(i) if '=' in i and not i.startswith('$') else i for i in mm.group(2).split(','))
        l = re.sub(r'(FNFUZZ_(?:STUBFN|ENDAT)=)([0-9a-f]+=[^ \'"\t]*)', sub, l)
        l = l.replace('_h354.sh', '_h355.sh')
        out.append(l)
open(OUT, 'w').write('\n'.join(out) + '\n')
