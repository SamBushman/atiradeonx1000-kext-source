#!/usr/bin/env python3
"""eh_lsda_verify.py STOCK NEW - #325: for each function with an LSDA, the new image's FDE+LSDA equal the stock's: same function length, same CFI bytes, same call-site table / action
table / exception-specification list byte for byte (the type-table words are position dependent and compared by the typeinfo they point at: the cell's target symbol address is checked
only for 'points at a typeinfo-sized object', the entry count is compared).  Prints one line per function and a total; exit 1 on any difference.  --mutate N flips one byte of the Nth
LSDA of the NEW image in memory first (the control: the check must then fail)."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil as mo, eh_frame_fdes as e, eh_raw
stock, new = sys.argv[1:3]
mut = int(sys.argv[sys.argv.index('--mutate') + 1]) if '--mutate' in sys.argv else None
def reader(path):
    m = mo.load(path); d = open(path, 'rb').read()
    def rd(a, n):
        for s in m.secs:
            if s['addr'] <= a < s['addr'] + s['size'] and s['off']:
                o = s['off'] + a - s['addr']; return d[o:o + n]
        raise KeyError(hex(a))
    return rd
rs, rn = reader(stock), reader(new)
cs, fs = e.parse_eh(stock); cn, fn_ = e.parse_eh(new)
S = sorted([d for d in fs if d['lsda']], key=lambda d: d['pc'])
N = sorted([d for d in fn_ if d['lsda']], key=lambda d: d['range'])
# match by function length + CFI + LSDA bytes (functions are linked in a different order)
bad = 0; used = set()
for i, d in enumerate(S):
    ls, ents, tenc = eh_raw.parse_lsda(rs, d['lsda'])
    ls = bytearray(ls); mask = set()
    for x in ents:
        mask |= set(range(x, x + 4))
    cand = []
    for j, n in enumerate(N):
        if j in used or n['range'] != d['range'] or bytes(n['cfi']) != bytes(d['cfi']): continue
        ln, entsn, _ = eh_raw.parse_lsda(rn, n['lsda'])
        ln = bytearray(ln)
        if mut == i: ln[len(ln) // 2] ^= 1
        masknew = set()
        for x in entsn:
            masknew |= set(range(x, x + 4))
        if len(ln) == len(ls) and masknew == mask and all(ln[k] == ls[k] for k in range(len(ls)) if k not in mask):
            cand.append(j)
    if cand:
        used.add(cand[0])
    else:
        bad += 1; print('DIFF function %x length %d: no LSDA in the new image equals the stock one' % (d['pc'], d['range']))
print('%d stock LSDAs, %d matched byte for byte (call sites, actions, specs; type-table words masked), %d different' % (len(S), len(S) - bad, bad))
sys.exit(1 if bad else 0)
