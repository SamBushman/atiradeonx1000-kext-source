#!/usr/bin/env python3
"""cmpimm_diff.py STOCK.dis STOCK_LEDGER.tsv REBUILT.dis REBUILT.nm [extra_ledger.tsv...]   (fork G, #382)

Static scan for 'lost compare' defects (class of #382: stock `cmplwi r28,0x2101; ble` vanished from the corpus C).  Per function present in both images,
collect the compare immediates: cmpwi/cmplwi rA,IMM, and cmpw/cmplw rA,rB where rB was set by `li rB,K` (optionally `ori rB,rB,K2`) within the 4 previous
instructions.  A value is LOST when it occurs in the stock function but never in the rebuilt one; GAINED the other way round.  Output TSV:
name stock_addr rebuilt_addr lost gained stock_count rebuilt_count.   Values are signed-normalised hex.  Noise sources (compiler range folding, a switch
turned into a jump table or back) show as paired lost/gained or a changed count; rows with `lost` and no `gained` are the interesting ones."""
import sys, re, bisect
sdis, sled, rdis, rnm = sys.argv[1:5]; extra = sys.argv[5:]
def parse(path):
    ins = {}
    for l in open(path, errors='replace'):
        m = re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)', l.rstrip())
        if m: ins[int(m.group(1), 16)] = (m.group(2), m.group(3))
    return ins
def num(x):
    x = x.strip()
    try: v = int(x, 16) if x.startswith(('0x', '-0x')) else int(x)
    except ValueError: return -1
    return v & 0xffff if v < 0 else v
def anyimms(ins, lo, hi):
    """every immediate the function materialises or folds into arithmetic (li, li+ori, lis+ori, addi/addis/subi, cmp imm, andi/ori): a compare value that was merged into a
    variable or turned into a range test (x-K) still appears here, so 'lost' = absent from this set in the rebuilt = really gone from the code"""
    out = set(); li = {}
    for a in range(lo, hi, 4):
        if a not in ins: continue
        op, ar = ins[a]; f = [x.strip() for x in ar.split(',')]
        try:
            if op in ('li', 'lis') and len(f) == 2:
                v = num(f[1]); li[f[0]] = v << 16 if op == 'lis' else v; out.add(li[f[0]])
            elif op == 'ori' and len(f) == 3:
                v = num(f[2]); out.add(v)
                if f[1] in li: out.add(li[f[1]] | v)
            elif op in ('addi', 'subi', 'addic', 'addic.', 'subic', 'andi.', 'xori', 'mulli') and len(f) == 3:
                v = num(f[2]); out.add(v); out.add((-v) & 0xffff)
            elif op in ('cmpwi', 'cmplwi') and len(f) == 3: out.add(num(f[2]))
        except ValueError: pass
    return out
def imms(ins, lo, hi):
    out = []; li = {}   # reg -> (value)  from li / li+ori in the recent window
    pcs = [a for a in range(lo, hi, 4) if a in ins]
    recent = []
    for a in pcs:
        op, ar = ins[a]; f = [x.strip() for x in ar.split(',')]
        if op in ('cmpwi', 'cmplwi') and len(f) == 3: out.append(num(f[2]))
        elif op in ('cmpw', 'cmplw') and len(f) == 3 and f[2] in li: out.append(li[f[2]])
        if op == 'li' and len(f) == 2:
            v = num(f[1]); li[f[0]] = v
        elif op == 'ori' and len(f) == 3 and f[0] == f[1] and f[0] in li: li[f[0]] = li[f[0]] | num(f[2])
        elif op == 'lis' and len(f) == 2: li[f[0]] = num(f[1]) << 16
        elif f and f[0] in li and op not in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw', 'stw', 'stb', 'sth', 'stfs', 'stfd', 'bne', 'beq', 'blt', 'bgt', 'ble', 'bge') and not op.startswith(('st', 'b')): li.pop(f[0], None)
    return out
led = {}
for p in [sled] + extra:
    for l in open(p):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 3 and q[0].startswith('0x'):
            try: led[q[2]] = (int(q[0], 16), int(q[1], 0))
            except ValueError: pass
S = parse(sdis); R = parse(rdis)
syms = []
for l in open(rnm):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT': syms.append((int(p[0], 16), p[2]))
syms.sort(); saddr = [a for a, _ in syms]
byname = {}
for a, n in syms: byname.setdefault(n, a); byname.setdefault(n.lstrip('_'), a)
pass #\trebuilt_addr\tlost\tgained\tstock_count\trebuilt_count')
from collections import Counter
for name, (sa, sz) in sorted(led.items(), key=lambda x: x[1][0]):
    ra = byname.get(name) or byname.get('_' + name)
    if ra is None: continue
    i = bisect.bisect_right(saddr, ra); rsz = (saddr[i] - ra) if i < len(saddr) else 0
    if rsz <= 0 or rsz > 200000: continue
    a = Counter(imms(S, sa, sa + sz)); b = Counter(imms(R, ra, ra + rsz))
    ball = anyimms(R, ra, ra + rsz); aall = anyimms(S, sa, sa + sz)
    lost = sorted(v for v in a if v not in b and v not in ball); gained = sorted(v for v in b if v not in a and v not in aall)
    if lost or gained:
        nl=[v for v in lost if (v-1 in ball or v+1 in ball)]; ng=[v for v in gained if (v-1 in aall or v+1 in aall)]
        print('%s\t%x\t%x\t%s\t%s\t%s\t%s' % (name, sa, ra, ','.join('0x%x' % v for v in lost) or '-', ','.join('0x%x' % v for v in gained) or '-', ','.join('0x%x'%v for v in lost if v not in nl) or '-', ','.join('0x%x'%v for v in gained if v not in ng) or '-'))
