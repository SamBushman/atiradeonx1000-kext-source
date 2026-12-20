#!/usr/bin/env python3
"""d38_r3class.py STOCK.dis HEAD.dis ROWS.tsv(name<TAB>stock_addr<TAB>head_addr) : mechanical D38 decode (Fork G, Dec 20).
For every function (CFG-reached extent from the entry) and every return site (blr / conditional blr; a tail `b`/bctr out of the function is UNKNOWN):
  class of r3 at the site = ENTRY (no instruction on any path writes r3: the incoming r3 = ctx) | CTX+off (every definer is `addi r3,rX,off` with rX a pure copy of the incoming r3) | OTHER:<definer text>
  (a site where different paths give different classes shows the union: ENTRY|CTX+0x7574).
D38-eligible (mechanical criterion): stock: every return site is ENTRY (so stock r3 = ctx on every return path);
  head: every return site's class set is a subset of {ENTRY, CTX+0x7574}; and the row is not UNKNOWN (no tail/bctr exit) in either image.  'no other output differs' is NOT decided here: it needs the row's differential run
  (digest/status/f1 equal on every informative trial, i.e. the only DT field is r3)."""
import sys, re, collections
def load(p):
    ins = {}
    for l in open(p, errors='replace'):
        m = re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)$', l.rstrip('\n'))
        if m: ins[int(m.group(1), 16)] = (m.group(2).rstrip('+-'), m.group(3).split(';')[0].strip(), m.group(3).split(';')[1].strip() if ';' in m.group(3) else '')
    return ins
CB = ('beq', 'bne', 'blt', 'bge', 'bgt', 'ble', 'bnl', 'bng', 'bdnz', 'bdz', 'bso', 'bns')
def analyse(ins, entry, mem=None):
    def succ(a):
        mn, op, cm = ins[a]; f = [x.strip() for x in op.split(',')] if op else []
        if mn == 'blr': return [], 'ret'
        if mn == 'b':
            try: return [int(f[0], 16)], 'b'
            except ValueError: return [], 'tail'
        if mn == 'bctr':
            if mem is not None:   # inline jump table after the bctr: entries (bound K from the cmplwi before it) are 32-bit offsets relative to the table address (F's leader_sets convention)
                k = None
                for b in range(1, 15):
                    q = ins.get(a - 4 * b)
                    if q and q[0].startswith('cmpl') and q[1].count(',') >= 2:
                        try: k = int(q[1].split(',')[-1].strip(), 0); break
                        except ValueError: pass
                if k is not None and 0 <= k < 512:
                    tb = a + 4; tg = []
                    for e in range(k + 1):
                        w = int.from_bytes(mem[tb + 4 * e: tb + 4 * e + 4], 'big'); t = (tb + w) & 0xffffffff
                        if t in ins: tg.append(t)
                    if tg: return tg, 'jt'
            return [], 'bctr'
        if mn in CB or (mn.endswith('lr') and mn[:-2] in CB):
            if mn.endswith('lr'): return [a + 4], 'condret'
            return [a + 4, int(f[-1], 16)], 'cb'
        return [a + 4], None
    jt_seen = set(); reach = {}; work = [entry]; rets = []; edges = collections.defaultdict(list); unknown = False
    while work:
        a = work.pop()
        if a in reach or a not in ins: continue
        reach[a] = 1; s, k = succ(a)
        if k in ('ret', 'condret'): rets.append(a)
        if k in ('tail', 'bctr'): unknown = True
        if k == 'jt': jt_seen.add(a)
        for t in s: edges[t].append(a); work.append(t)
    # an unconditional `b` whose target leaves the function's CFG range counts as a tail exit when the target is another symbol (heuristic: not reached by fallthrough from the entry region)
    def defs(site, reg, depth=0):
        out = set(); stack = [site]; vis = set()
        while stack:
            x = stack.pop()
            for p in edges.get(x, []):
                if (p, reg) in vis: continue
                vis.add((p, reg)); mn, op, cm = ins[p]; f = [y.strip() for y in op.split(',')] if op else []
                if mn in ('bl', 'bctrl', 'blrl'):
                    if reg in ('r3', 'r4', 'r5', 'r6', 'r7', 'r8', 'r9', 'r10', 'r11', 'r12', 'r0'): out.add('CALL'); continue
                    stack.append(p); continue
                wr = f[0] if f and not mn.startswith(('st', 'cmp', 'mt', 'b', 'dcb', 'icb')) else None
                if mn == 'lmw' and wr and int(wr[1:]) <= int(reg[1:]): out.add('OTHER:lmw'); continue
                if wr == reg:
                    if mn in ('or', 'mr', 'or.') and len(f) >= 2 and (mn == 'mr' or f[1] == f[2]):
                        src = f[1]
                        sub = defs(p, src, depth + 1) if depth < 3 else {'OTHER:deep'}
                        out |= {('COPY(' + src + ')<-' + s) for s in sub} if sub else {'COPY(' + src + ')'}
                    elif mn in ('addi', 'addic') and len(f) == 3:
                        sub = defs(p, f[1], depth + 1) if depth < 3 else {'OTHER:deep'}
                        off = int(f[2], 0); out |= {('ADD%+d(' % off + f[1] + ')<-' + s) for s in sub} if sub else {'ADD%+d(%s)' % (off, f[1])}
                    else: out.add('OTHER:%s %s' % (mn, op))
                    continue
                stack.append(p)
        return out
    def cls(site):
        d = defs(site, 'r3'); res = set()
        if not d: return {'ENTRY'}
        for s in d:
            m = re.fullmatch(r'COPY\((r\d+)\)', s)
            if s == 'CALL': res.add('OTHER:CALL')
            elif s.startswith('OTHER'): res.add(s)
            else:
                # chains of COPY/ADD ending at the entry value of r3: COPY(rX)<-...: resolve text
                t = s; off = 0
                while True:
                    m1 = re.match(r'ADD([+-]\d+)\((r\d+)\)(?:<-(.*))?$', t); m2 = re.match(r'COPY\((r\d+)\)(?:<-(.*))?$', t)
                    if m1: off += int(m1.group(1)); src = m1.group(2); t = m1.group(3) or ''
                    elif m2: src = m2.group(1); t = m2.group(2) or ''
                    else: break
                    if not t: break
                if t == '' and src == 'r3' : res.add('ENTRY' if off == 0 else 'CTX%+#x' % off)
                elif t == '' : res.add('OTHER:entry value of ' + src)
                else: res.add('OTHER:' + s[:60])
        return res
    return len(reach), unknown, {a: cls(a) for a in rets}
sys.path.insert(0, '/home/sam/g5logs/g181/emu')
import emurun
SM = emurun.Img(sys.argv[4], 0).mem; HM = emurun.Img(sys.argv[5], 0).mem
S = load(sys.argv[1]); H = load(sys.argv[2])
print('row\tverdict\tstock_sites\thead_sites')
for l in open(sys.argv[3]):
    p = l.rstrip('\n').split('\t')
    if len(p) < 3: continue
    nm, sa, ha = p[0], int(p[1], 16), int(p[2], 16)
    try: ns, us, cs = analyse(S, sa, SM); nh, uh, ch = analyse(H, ha, HM)
    except Exception as e: print('%s\tERROR\t%r\t' % (nm, e)); continue
    sset = [sorted(v) for v in cs.values()]; hset = [sorted(v) for v in ch.values()]
    why = []
    if us or uh: why.append('tail/bctr exit (UNKNOWN)')
    if not cs or not ch: why.append('no ret site')
    if any(v != {'ENTRY'} for v in cs.values()): why.append('stock r3 not ENTRY on every path')
    if any(not v <= {'ENTRY', 'CTX+0x7574'} for v in ch.values()): why.append('head r3 outside {ENTRY, CTX+0x7574}')
    verdict = 'D38-ELIGIBLE' if not why else 'INELIGIBLE: ' + '; '.join(why)
    print('%s\t%s\t%s\t%s' % (nm, verdict, ' '.join('|'.join(x) for x in sset), ' '.join('|'.join(x) for x in hset)))
