#!/usr/bin/env python3
"""r3def.py DIS ENTRY(hex) [nm|ledger names] : CFG-aware (follows every branch from the entry; the true extent is whatever the entry reaches) decode of one function; for every
return site (blr / conditional blr / tail `b` out of the function) the set of instructions that can define r3 on some path reaching it (one level of `mr r3,rX` is chased once more):
a call (bl X), a constant (li), a register copy, a load, an arithmetic result.  Prints the reached extent, the return sites and per-site definer sets."""
import sys, re, collections
dis, entry = sys.argv[1], int(sys.argv[2], 16); names = sys.argv[3] if len(sys.argv) > 3 else None
ins = {}; order = []
for l in open(dis, errors='replace'):
    m = re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)$', l.rstrip('\n'))
    if m: a = int(m.group(1), 16); ins[a] = (m.group(2).rstrip('+-'), m.group(3).split(';')[0].strip(), m.group(3).split(';')[1].strip() if ';' in m.group(3) else ''); order.append(a)
nm = {}
if names:
    for l in open(names):
        p = l.rstrip('\n').split()
        if len(p) >= 3 and re.match('^[0-9a-f]{8}$', p[0]): nm[int(p[0], 16)] = p[2]
        elif len(p) >= 2 and p[0].startswith('0x'):
            try: nm[int(p[0], 16)] = p[1]
            except ValueError: pass
def callee(a):
    t = ins.get(a)
    return None
CB = ('beq', 'bne', 'blt', 'bge', 'bgt', 'ble', 'bnl', 'bng', 'bdnz', 'bdz', 'bso', 'bns')
def succ(a):
    mn, op, cm = ins[a]; nxt = a + 4; f = [x.strip() for x in op.split(',')] if op else []
    if mn == 'blr': return [], 'ret'
    if mn == 'b':
        try: t = int(f[0], 16)
        except ValueError: return [], 'tail:' + op
        return [t], 'b'
    if mn in ('bctr',): return [], 'bctr'
    if mn in CB or (mn.endswith('lr') and mn[:-2] in CB):
        if mn.endswith('lr'): return [nxt], 'condret'
        t = int(f[-1], 16); return [nxt, t], 'cb'
    if mn in ('bl', 'bctrl', 'blrl', 'bla'): return [nxt], 'call'
    return [nxt], None
reach = {}; work = [entry]; rets = []; edges = collections.defaultdict(list)
while work:
    a = work.pop()
    if a in reach or a not in ins: continue
    reach[a] = 1; s, k = succ(a)
    if k == 'ret': rets.append((a, 'blr'))
    elif k == 'condret': rets.append((a, 'condret'))
    elif k and k.startswith('tail'): rets.append((a, k))
    elif k == 'bctr': rets.append((a, 'bctr(switch/tail)'))
    for t in s: edges[t].append(a); work.append(t)
# a `b` to an address that is a local stub (outside reach as part of function): treat target outside [entry, entry+extent) as tail call when it hits a symbol stub
lo, hi = min(reach), max(reach)
def tgtname(op, cm):
    if cm.startswith('symbol stub for:'): return cm.split(':', 1)[1].strip()
    try: t = int(op.split(',')[-1], 16); return nm.get(t, hex(t))
    except ValueError: return op
def defs(a, reg, depth=0, seen=None):
    seen = seen if seen is not None else set(); out = set(); stack = [a]; vis = set()
    while stack:
        x = stack.pop()
        for p in edges.get(x, []):
            if (p, reg) in vis: continue
            vis.add((p, reg)); mn, op, cm = ins[p]; f = [y.strip() for y in op.split(',')] if op else []
            if mn in ('bl', 'bctrl', 'blrl'):
                if reg in ('r3', 'r4', 'r5', 'r6', 'r7', 'r8', 'r9', 'r10', 'r11', 'r12', 'r0'): out.add('call ' + (tgtname(op, cm) if mn == 'bl' else 'indirect')); continue
                stack.append(p); continue
            wr = f[0] if f and mn not in ('stw', 'stb', 'sth', 'stwu', 'stfs', 'stfd', 'cmpw', 'cmpwi', 'cmplw', 'cmplwi', 'b', 'mtspr', 'stmw') and not mn.startswith(('b', 'st', 'cmp', 'mt', 'dcb', 'icb')) else None
            if mn == 'lmw' and wr and int(wr[1:]) <= int(reg[1:]): out.add('lmw-restore'); continue
            if wr == reg:
                if mn in ('or', 'mr', 'or.') and len(f) >= 2 and (mn == 'mr' or f[1] == f[2]) and depth < 2: 
                    src = f[1]
                    if src == reg: out.add('mr ' + src); continue
                    sub = defs(p, src, depth + 1)
                    out.add('copy of %s <- {%s}' % (src, '; '.join(sorted(sub))))
                else: out.add('%s %s @%x' % (mn, op, p) if mn.startswith(('li', 'lwz', 'lbz', 'lhz', 'lha')) else '%s %s' % (mn, op))
                continue
            stack.append(p)
    return out
print('entry %x reached %d insns, range %x..%x' % (entry, len(reach), lo, hi))
for a, k in sorted(rets):
    if k.startswith('tail'):
        mn, op, cm = ins[a]; print('  %x TAIL %s: r3 = that callee\'s return' % (a, tgtname(op, cm))); continue
    d = defs(a, 'r3'); print('  %x %s: r3 <- %s' % (a, k, ' | '.join(sorted(d)) if d else '(entry value: not defined in function = argument r3)'))
