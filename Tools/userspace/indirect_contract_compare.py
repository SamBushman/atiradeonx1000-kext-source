#!/usr/bin/env python3
"""indirect_contract_compare.py STOCK_DIS REBUILT_DIS - finds indirect calls / indirect tail calls (bctr/bctrl on a slot read) whose INPUT CONTRACT differs between
the stock and the rebuilt GLEngine (issue #311; `otool -tV` dumps with function labels, the stock one labelled from the corpus `/* name @ 0xADDR */` comments).

Unlike indirect_setup_compare.py (one basic block), the window of a site is every instruction since the previous call (`bl`, `bctrl`, `bctr`, `blr`) or the function start, in
address order, so a register loaded before a conditional (stock _glVertex2f_Exec: `lwz r8,0x4858(r3)` before the compare, then `bctr`) is seen. Two signals, both only-stock:
  MEMREG  a stock argument register r4..r10 (or f1..f13 for lfs/lfd) defined in the window by a load from a NON-stack base+offset (`lwz r8,0x4858(r3)`): the rebuilt window must contain a
          load of the same offset into ANY register (the value was read) - otherwise the rebuilt call cannot pass it.
  STACK   stock stores to the outgoing argument area (`stw/stfs/stfd/stb/sth rN,0x38..0x7c(r1)`) in the window: the count of distinct slots must not exceed the rebuilt's
          (a dropped 9th+ argument; indirect calls were never extended with stack arguments).
GATE mode (`--gate 0x4858,0x485c,...`; prints only GATE rows, exit status 1 if any): a stock register loaded from one of the listed implicit-argument offsets (the vertex cursor ctx+0x4858 is r8 of every vertex-submit call, #311) in the window of an indirect call, where the rebuilt FUNCTION never reads that offset at all (a load, or the `addi rX,rY,OFF` the compiler hoists); the rebuilt must read the value somewhere before it can pass it. The windowed rows stay a candidate list.
Each site k of a function in the stock is paired with site k of the rebuilt; a differing site count is printed as COUNT. This is a CANDIDATE FILTER: confirm by gdb register/stack dump
at the callee entry (stock vs rebuilt) or by reading both. Rows: kind, function, site, detail."""
import re, sys, collections

def parse(path):
    funcs = collections.OrderedDict(); cur = None
    for l in open(path, errors='replace'):
        l = l.rstrip('\n')
        m = re.match(r'^([A-Za-z_$.][^\s:]*):\s*$', l)
        if m: cur = m.group(1); funcs.setdefault(cur, []); continue
        t = l.split('\t')
        if cur is not None and len(t) >= 2 and re.fullmatch(r'[0-9a-f]{8}', t[0]):
            funcs[cur].append((int(t[0], 16), t[1].strip(), t[2].strip() if len(t) > 2 else ''))
    return funcs

MEM = re.compile(r'^(?:0x[0-9a-f]+|-?\d+)\((r\d+)\)$')
def memop(arg):
    p = [x.strip() for x in arg.split(';')[0].split(',')]
    if len(p) < 2: return None
    m = re.fullmatch(r'(r|f)(\d+)', p[0])
    mm = re.fullmatch(r'(0x[0-9a-f]+|-?\d+)\((r\d+)\)', p[1])
    if not (m and mm): return None
    return (m.group(1), int(m.group(2)), mm.group(1), mm.group(2))

LOADS = ('lwz', 'lbz', 'lhz', 'lha', 'lfs', 'lfd')
STORES = ('stw', 'stb', 'sth', 'stfs', 'stfd')

def sites(ins):
    out = []; win = []
    for a, op, ar in ins:
        if op in ('bctr', 'bctrl'):
            out.append((a, op, list(win)))
            win = []; continue
        if op in ('bl', 'bla', 'blrl', 'blr') or (op == 'b' and False):
            win = []; continue
        win.append((a, op, ar))
    return out

def sig(win):
    """Abstract value of every argument register at the site: ('ld', offset) = loaded from a non-stack base+offset (possibly through register copies and a stack
    spill/reload of the SAME width), ('?',) anything else. Straight-line over the window in address order (branch joins are not modelled: a CANDIDATE filter)."""
    val = {}; slot = {}; stack = set()
    def key(k, r): return val.get((k, r), ('?',))
    for a, op, ar in win:
        p = [x.strip() for x in ar.split(';')[0].split(',')]
        if op in LOADS:
            m = memop(ar)
            if not m: continue
            k, r, off, base = m
            if base != 'r1': val[(k, r)] = ('ld', off)
            else:
                o = int(off, 16) if off.startswith('0x') else int(off)
                val[(k, r)] = slot.get((o, op), ('?',))
        elif op in STORES:
            m = memop(ar)
            if not m: continue
            k, r, off, base = m
            if base == 'r1':
                o = int(off, 16) if off.startswith('0x') else int(off)
                if 0x38 <= o < 0x80: stack.add(o)
                # a doubleword store spilled to a slot; a later lwz of either half is NOT the same value as a word load: tag it
                slot[(o, 'lwz' if op in ('stw',) else 'lfd' if op == 'stfd' else 'lfs')] = key(k, r)
                if op == 'stfd':
                    slot[(o, 'lwz')] = ('half', key(k, r)); slot[(o + 4, 'lwz')] = ('half', key(k, r))
        elif op in ('or', 'mr', 'fmr') and len(p) >= 2:
            mm = re.fullmatch(r'(r|f)(\d+)', p[0]); m2 = re.fullmatch(r'(r|f)(\d+)', p[1])
            if mm and m2 and (op != 'or' or len(p) < 3 or p[1] == p[2]): val[(mm.group(1), int(mm.group(2)))] = key(m2.group(1), int(m2.group(2)))
            elif mm: val[(mm.group(1), int(mm.group(2)))] = ('?',)
        else:
            mm = re.fullmatch(r'(r|f)(\d+)', p[0]) if p else None
            if mm and not op.startswith(('cmp', 'fcmp', 'b', 'mt', 'st', 'tw')): val[(mm.group(1), int(mm.group(2)))] = ('?',)
    return val, stack, None

def main():
    gate = None; fw = '--funcwide' in sys.argv
    if fw: sys.argv.remove('--funcwide')
    if '--gate' in sys.argv:
        i = sys.argv.index('--gate'); gate = set(x.strip().lower() for x in sys.argv[i + 1].split(',')); del sys.argv[i:i + 2]
    S = parse(sys.argv[1]); R = parse(sys.argv[2])
    nm = ns = ng = 0
    for f, sins in S.items():
        if f not in R or not sins: continue
        ss = sites(sins); rs = sites(R[f])
        if len(ss) != len(rs):
            if gate is None: print('COUNT\t%s\tstock %d rebuilt %d' % (f, len(ss), len(rs)))
            continue
        for i, ((sa, sop, sw), (ra, rop, rw)) in enumerate(zip(ss, rs)):
            sv, sst, _ = sig(sw); rv, rst, _ = sig(rw)
            miss = []
            roffs = set()
            for a_, op_, ar_ in rw:
                if op_ in LOADS:
                    m_ = memop(ar_)
                    if m_ and m_[3] != 'r1': roffs.add(m_[2])
            for (k, r), v in sorted(sv.items()):
                if v[0] != 'ld' or not ((k == 'r' and 4 <= r <= 10) or (k == 'f' and 1 <= r <= 13)): continue
                if rv.get((k, r)) != v and v[1] not in roffs: miss.append('%s%d<-%s (rebuilt %s)' % (k, r, v[1], rv.get((k, r), ('?',))[0] if rv.get((k, r), ('?',))[0] != 'ld' else 'ld ' + str(rv[(k, r)][1])))
            if gate is not None:
                froffs = set()
                for a_, op_, ar_ in R[f]:
                    if op_ == 'addi' and ar_.count(',') >= 2: froffs.add(ar_.split(';')[0].split(',')[2].strip().lower())      # the compiler hoisted the address ctx+OFF into a register (`addi r28,r31,0x4858`, loads then use offset 0)
                    if op_ in LOADS:
                        m_ = memop(ar_)
                        if m_ and m_[3] != 'r1': froffs.add(m_[2].lower())
                for (k, r), v in sorted(sv.items()):
                    if v[0] == 'ld' and str(v[1]).lower() in gate and str(v[1]).lower() not in froffs: print('GATE\t%s\t#%d\t%s%d<-%s never read by the rebuilt function' % (f, i, k, r, v[1])); ng += 1
                continue
            if fw:
                froffs2 = set()
                for a_, op_, ar_ in R[f]:
                    if op_ == 'addi' and ar_.count(',') >= 2: froffs2.add(ar_.split(';')[0].split(',')[2].strip().lower())
                    if op_ in LOADS:
                        m_ = memop(ar_)
                        if m_ and m_[3] != 'r1': froffs2.add(m_[2].lower())
                miss = [x for x in miss if re.search(r'<-(\S+)', x).group(1).lower() not in froffs2]
                rst = sst            # STACK is judged per function below
            if miss: print('MEMREG\t%s\t#%d\t%s' % (f, i, ' '.join(miss))); nm += 1
            if len(sst) > len(rst): print('STACK\t%s\t#%d\tstock slots %s rebuilt %s' % (f, i, ','.join(hex(x) for x in sorted(sst)), ','.join(hex(x) for x in sorted(rst)))); ns += 1
    if fw:
        for f, sins in S.items():
            if f not in R or not sins: continue
            ss = sites(sins); rs = sites(R[f])
            if len(ss) != len(rs): continue
            a = sorted(len(sig(w)[1]) for _, _, w in ss); b = sorted(len(sig(w)[1]) for _, _, w in rs)
            if any(x > y for x, y in zip(a, b)): print('STACKFN\t%s\tstock per-site stack-slot counts %s rebuilt %s' % (f, a, b)); ns += 1
    if gate is not None: print('# GATE rows %d' % ng); sys.exit(1 if ng else 0)
    print('# MEMREG rows %d, STACK rows %d' % (nm, ns))
main()
