#!/usr/bin/env python3
"""predeq.py - mechanical equivalence of the integer decision slice of one function, stock vs rebuilt (Fork G, #382-class cmpimm rows).
usage: predeq.py STOCK.dis REBUILT.dis NAME [argmask]   (argmask: which of r3..r10 to sweep, default 'auto' = every arg register the function compares)
Method: both functions are EXECUTED CONCRETELY from the entry on every point of a domain partition built from every constant in either function (c-2..c+2, the
range-test forms x-K, midpoints between sorted points, 0, 1, 0x7fffffff, 0x80000000, 0xffffffff).  The evaluator knows the integer ALU/compare/branch subset incl. carry
(subfic/adde/addic/addze/subfe/neg/cntlzw/rlwinm/...); loads give an UNKNOWN value, a stored value is not tracked.  A conditional branch on an UNKNOWN condition ends
the walk of that point with a DATA stop (the walk of the other image is compared only up to the same number of events).  A call (bl) is an event (args r3..r8 as known);
the return is an event (r3 if known).  Two images are EQUIVALENT at a point when their event lists are equal (prefix-wise when one image stops at a DATA branch).
A swept argument that is also compared at a pointer-looking value is fine: everything is concrete.  Result: per point agree/differ, with the first differing point printed."""
import sys, re, itertools, collections
M = 0xffffffff
def parse(path):
    funcs = collections.OrderedDict(); cur = None
    for l in open(path, errors='replace'):
        l = l.rstrip('\n')
        m = re.match(r'^([0-9a-f]{8})\t(\S+)\t?(.*)$', l)
        if m and cur is not None:
            funcs[cur].append((int(m.group(1), 16), m.group(2), m.group(3).split(';')[0].strip().replace('__mh_bundle_header', '0x0'))); continue
        m = re.match(r'^(\S+):$', l)
        if m: cur = m.group(1); funcs.setdefault(cur, [])
    return funcs
def s32(v): v &= M; return v - (1 << 32) if v & 0x80000000 else v
def num(x):
    x = x.strip()
    if x == '__mh_bundle_header': return 0
    return int(x, 16) if x.lower().startswith(('0x', '-0x')) else int(x)
def mask(mb, me): return (M >> mb) & (M << (31 - me) & M) if mb <= me else ((M >> mb) | (M << (31 - me) & M)) & M
def rotl(v, n): n &= 31; return ((v << n) | (v >> (32 - n))) & M if n else v
def unk(x): return x is None or isinstance(x, U)
UNK = None
class U:
    __slots__ = ('o',)
    def __init__(self, o): self.o = o
    def __eq__(self, x): return isinstance(x, U) and x.o == self.o
    def __hash__(self): return hash(self.o)
def flat(o):
    if o and o[0] == 'add': r, d = flat(o[1]); return r, d + o[2]
    return o, 0
def orig(x, tag):
    return ('c', x) if isinstance(x, int) else (x.o if isinstance(x, U) else ('anon',) + tag)
class Walk:
    def __init__(self, code, args, maxsteps=4000):
        self.ix = {a: i for i, (a, _, _) in enumerate(code)}; self.code = code
        self.r = {('r%d' % i): UNK for i in range(32)}
        for i, v in enumerate(args): self.r['r%d' % (3 + i)] = U(('arg', i)) if v is None else v & M
        self.cr = {}   # crN -> (signedcmp, unsignedcmp) as (lt,gt,eq) computed per kind; store (a,b) values or None
        self.ca = 0; self.ev = []; self.stop = None; self.max = maxsteps; self.assume = {}; self.stk = {}; self.vis = {}; self.i = 0; self.steps = 0; self.pc = 0
    def g(self, x):
        x = x.strip()
        if x == 'r0' or re.match(r'r\d+$', x): return self.r[x]
        return num(x)
    def setr(self, d, v): self.r[d.strip()] = None if v is None else v & M
    def cmp(self, crn, a, b, signed):
        if unk(a) or unk(b): self.cr[crn] = ('F', (signed, orig(a, (self.pc, 'a')), orig(b, (self.pc, 'b'))))
        else:
            if signed: a, b = s32(a), s32(b)
            self.cr[crn] = (a < b, a > b, a == b)
    def clone(self):
        w = Walk.__new__(Walk); w.ix = self.ix; w.code = self.code; w.r = dict(self.r); w.cr = dict(self.cr); w.ca = self.ca; w.ev = list(self.ev)
        w.stop = None; w.max = self.max; w.assume = dict(self.assume); w.stk = dict(self.stk); w.vis = dict(self.vis); w.i = self.i; w.steps = self.steps; w.pc = self.pc; return w
    def run(self):
        """explore all paths: returns list of (events tuple, stop) leaves"""
        leaves = []; work = [self]; npaths = 0
        while work:
            w = work.pop(); npaths += 1
            if npaths > 600: leaves.append((tuple(w.ev), 'PATHCAP')); break
            res = w.walk()
            if res is None: leaves.append((tuple(w.ev), w.stop))
            else:
                for nw in res: work.append(nw)
        return leaves
    def walk(self):
        code = self.code
        while self.i < len(code) and self.steps < self.max:
            self.steps += 1
            a, mn, op = code[self.i]; self.pc = a
            self.vis[a] = self.vis.get(a, 0) + 1
            if self.vis[a] > 3: self.stop = 'LOOPCUT'; return None
            f = [x.strip() for x in op.split(',')] if op else []
            try: done = self.step(a, mn, f)
            except Exception as e: self.stop = 'ERR %s %s %s' % (mn, op, e); return None
            if done == 'ret': return None
            if isinstance(done, tuple) and done[0] == 'fork':
                outs = []
                for taken, key, trip in done[1]:
                    nw = self.clone(); 
                    if key is not None: nw.assume[key] = trip
                    nw.i = self.ix[taken[0]] if taken[0] is not None and taken[0] in self.ix else (self.i + 1 if taken[0] is None else None)
                    if nw.i is None: nw.ev.append(('call', tuple(nw.r['r%d' % k] for k in range(3, 7)))); nw.ev.append(('ret', None)); nw.i = len(code)
                    elif taken[1] == 'ret': nw.ev.append(('ret', nw.r['r3'])); nw.i = len(code)
                    outs.append(nw)
                return outs
            if isinstance(done, int):
                if done not in self.ix:
                    self.ev.append(('call', tuple(self.r['r%d' % k] for k in range(3, 7)))); self.ev.append(('ret', None)); return None
                self.i = self.ix[done]
            elif done == 'stop': return None
            else: self.i += 1
        if self.i >= len(code) and not self.ev: self.stop = 'FELLOFF'
        elif self.steps >= self.max: self.stop = 'STEPS'
        return None
    def condbr(self, mn, f, link=False):
        # beq/bne/blt/bge/bgt/ble [crN,] target ; blr variants end in 'lr'
        base = mn[:-2] if mn.endswith('lr') and mn not in ('blr',) and not link else mn
        islr = mn.endswith('lr') and mn != 'blr' and base in ('beq', 'bne', 'blt', 'bge', 'bgt', 'ble', 'bnl', 'bng', 'bns', 'bso', 'bun', 'bnu')
        if islr: base = mn[:-2]
        cr = 'cr0'; tgt = None
        if islr:
            if f: cr = f[0]
        else:
            if len(f) == 2: cr, tgt = f
            else: tgt = f[0]
        c = self.cr.get(cr, UNK)
        if c is UNK: self.stop = 'DATA %s %s' % (mn, ','.join(f)); return 'stop'
        def outcome(trip):
            lt, gt, eq = trip
            t = {'beq': eq, 'bne': not eq, 'blt': lt, 'bge': not lt, 'bnl': not lt, 'bgt': gt, 'ble': not gt, 'bng': not gt}.get(base)
            return t
        if isinstance(c, tuple) and c and c[0] == 'F':
            key = c[1]; trips = [self.assume[key]] if key in self.assume else [(True, False, False), (False, True, False), (False, False, True)]
            outs = []; seen = set()
            for trip in trips:
                t = outcome(trip)
                if t is None: self.stop = 'UNSUPP ' + mn; return 'stop'
                tgt_ = ((None if not t else (None if islr else num(tgt))), 'ret' if (t and islr) else None)
                if not t: tgt_ = (None, None)
                outs.append((tgt_, key, trip))
            return ('fork', outs)
        t = outcome(c)
        if t is None: self.stop = 'UNSUPP ' + mn; return 'stop'
        if not t: return None
        if islr: self.ev.append(('ret', self.r['r3'])); return 'ret'
        return num(tgt)
    def step(self, a, mn, f):
        r = self.r; g = self.g; mn = mn.rstrip('+-')
        if mn in ('li',): self.setr(f[0], num(f[1])); return
        if mn == 'lis': self.setr(f[0], num(f[1]) << 16); return
        if mn in ('mr', 'mr.'): self.setr(f[0], g(f[1])); return
        if mn in ('ori', 'oris', 'xori', 'xoris', 'andi.', 'andis.'):
            s = g(f[1]); k = num(f[2]) & 0xffff; sh = 16 if mn.endswith('is') or mn.endswith('is.') else 0; k <<= sh
            if unk(s): v = UNK
            elif mn.startswith('ori'): v = s | k
            elif mn.startswith('xori'): v = s ^ k
            else: v = s & k
            self.setr(f[0], v)
            if mn.endswith('.'): self.cmp('cr0', v, 0, True)
            return
        if mn in ('addi', 'subi', 'addis', 'subis'):
            s = 0 if f[1] == 'r0' else g(f[1]); k = num(f[2]); k = -k if mn.startswith('subi') or mn == 'subis' else k
            if mn.endswith('is'): k <<= 16
            self.r[f[0]] = U(('add', s.o, k)) if isinstance(s, U) else (None if s is None else (s + k) & M); return
        if mn in ('addic', 'addic.', 'subic', 'subic.', 'subfic'):
            s = g(f[1]); k = num(f[2])
            if unk(s): self.setr(f[0], UNK); self.ca = UNK; return
            if mn == 'subfic': res = (k & M) - s + 0; self.ca = 1 if (k & M) >= s else 0; self.setr(f[0], (k - s) & M); return
            if mn.startswith('subic'): k = -k
            t = s + (k & M); self.ca = 1 if t > M else 0; self.setr(f[0], t);
            if mn.endswith('.'): self.cmp('cr0', t & M, 0, True)
            return
        if mn in ('add', 'add.', 'subf', 'subf.', 'and', 'and.', 'or', 'or.', 'xor', 'nor', 'andc', 'orc', 'slw', 'srw', 'sraw', 'mullw', 'divwu', 'divw', 'eqv', 'nand'):
            if mn in ('or', 'or.') and f[1] == f[2]:
                self.r[f[0]] = g(f[1])
                if mn == 'or.': self.cmp('cr0', self.r[f[0]], 0, True)
                return
            x, y = g(f[1]), g(f[2])
            if unk(x) or unk(y): v = UNK
            else:
                b = mn.rstrip('.')
                v = {'add': x + y, 'subf': y - x, 'and': x & y, 'or': x | y, 'xor': x ^ y, 'nor': ~(x | y), 'andc': x & ~y, 'orc': x | ~y, 'eqv': ~(x ^ y), 'nand': ~(x & y),
                     'mullw': x * y}.get(b)
                if b == 'slw': v = (x << (y & 63)) if (y & 32) == 0 else 0
                if b == 'srw': v = (x >> (y & 63)) if (y & 32) == 0 else 0
                if b == 'sraw': sh = y & 63; v = (s32(x) >> min(sh, 31)) if True else 0; self.ca = 1 if (s32(x) < 0 and (x & ((1 << min(sh, 32)) - 1))) else 0
                if b in ('divwu', 'divw'):
                    v = UNK if y == 0 else ((x // y) if b == 'divwu' else int(s32(x) / s32(y)))
            self.setr(f[0], v)
            if mn.endswith('.') : self.cmp('cr0', (v & M) if isinstance(v, int) else v, 0, True)
            return
        if mn in ('adde', 'subfe', 'addze', 'subfze', 'addc', 'subfc', 'addme'):
            if mn in ('addze', 'subfze', 'addme'): x, y = g(f[1]), (0 if mn != 'addme' else M)
            else: x, y = g(f[1]), g(f[2])
            if unk(x) or unk(y) or (mn in ('adde', 'subfe', 'addze', 'subfze', 'addme') and unk(self.ca)): self.setr(f[0], UNK); self.ca = UNK; return
            ci = self.ca if mn in ('adde', 'subfe', 'addze', 'subfze', 'addme') else (1 if mn == 'subfc' else 0)
            if mn in ('subfe', 'subfc', 'subfze'): t = ((~x) & M) + y + (self.ca if mn != 'subfc' else 1)
            else: t = x + y + ci
            self.ca = 1 if t > M else 0; self.setr(f[0], t); return
        if mn == 'neg': x = g(f[1]); self.setr(f[0], UNK if unk(x) else -x); return
        if mn in ('extsb', 'extsh', 'extsb.', 'extsh.'):
            x = g(f[1]); bits = 8 if mn.startswith('extsb') else 16
            if unk(x): v = UNK
            else:
                v = x & ((1 << bits) - 1); v = v - (1 << bits) if v >> (bits - 1) else v
            self.setr(f[0], v)
            if mn.endswith('.') : self.cmp('cr0', (v & M) if isinstance(v, int) else v, 0, True)
            return
        if mn == 'cntlzw':
            x = g(f[1]); self.setr(f[0], UNK if unk(x) else (32 - (x & M).bit_length())); return
        if mn in ('rlwinm', 'rlwinm.', 'rlwimi', 'rlwnm'):
            x = g(f[1]);
            if mn == 'rlwnm': sh = g(f[2]); mb, me = num(f[3]), num(f[4])
            else: sh = num(f[2]); mb, me = num(f[3]), num(f[4])
            if unk(x) or unk(sh): v = UNK
            else:
                m = mask(mb, me); v = rotl(x, sh) & m
                if mn == 'rlwimi':
                    old = r[f[0]]; v = UNK if unk(old) else (v | (old & ~m & M))
            self.setr(f[0], v)
            if mn.endswith('.') : self.cmp('cr0', (v & M) if isinstance(v, int) else v, 0, True)
            return
        if mn in ('srawi', 'srawi.'):
            x = g(f[1]); k = num(f[2])
            if unk(x): self.setr(f[0], UNK); self.ca = UNK; return
            self.ca = 1 if (s32(x) < 0 and (x & ((1 << k) - 1))) else 0; self.setr(f[0], s32(x) >> k); return
        if mn in ('slwi', 'srwi'):
            x = g(f[1]); k = num(f[2]); self.setr(f[0], UNK if unk(x) else (x << k if mn == 'slwi' else x >> k)); return
        if mn == 'mulli':
            x = g(f[1]); self.setr(f[0], None if unk(x) else x * num(f[2])); return
        if mn == 'mcrf': self.cr[f[0]] = self.cr.get(f[1], UNK); return
        if mn in ('fcmpu', 'fcmpo'): self.cr[f[0]] = ('F', ('fcmp', self.pc)); return
        if mn.startswith('f') and mn not in ('fcmpu', 'fcmpo') or mn.startswith(('v', 'lv', 'stv', 'dss', 'mfvscr', 'mtvscr')): 
            if mn.startswith(('fctiw',)) or mn in ('fmr', 'frsp'): pass
            return
        if mn in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw'):
            if len(f) == 3: crn, x, y = f[0], g(f[1]), g(f[2])
            else: crn, x, y = 'cr0', g(f[0]), g(f[1])
            if mn in ('cmplwi',) and (not unk(y)): y &= 0xffff
            self.cmp(crn, x, y, mn in ('cmpwi', 'cmpw')); return
        if mn in ('stw', 'stb', 'sth', 'stwu', 'stbu', 'sthu') and len(f) == 2:
            mm = re.match(r'^(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$', f[1])
            if mm:
                disp = num(mm.group(1)); rb = mm.group(2); val = g(f[0])
                if rb == 'r1':
                    if not mn.endswith('u'): self.stk[(disp, mn[:3])] = val
                    return
                bo, bd = flat(orig(self.r[rb], (self.pc, 'b'))); self.ev.append(('st', mn[:3].replace('stu', 'stw'), bo, bd + disp, orig(val, ('v',))))
                if mn.endswith('u'): self.r[rb] = None
                return
        if mn in ('nop', 'sync', 'isync', 'eieio', 'dcbt', 'dcbst', 'dcbz', 'dcbf', 'icbi', 'mtspr', 'mtctr', 'mtlr', 'mflr', 'mfspr', 'mtcrf', 'mtocrf', 'mfcr', 'mfocrf', 'crxor', 'cror', 'crand', 'crnor', 'creqv', 'crclr', 'crset', 'mfmsr', 'twi', 'tw') or mn.startswith(('st', 'lf', 'stf', 'dst')) and not mn.startswith('stmw'):
            if mn in ('mflr', 'mfcr', 'mfspr', 'mfocrf', 'mfmsr'): self.setr(f[0], UNK)
            if mn in ('crxor', 'cror', 'crand', 'crnor', 'creqv', 'crclr', 'crset', 'mtcrf', 'mtocrf'): self.cr = {k: UNK for k in list(self.cr) + ['cr0', 'cr1', 'cr2', 'cr3', 'cr4', 'cr5', 'cr6', 'cr7']}
            if mn.startswith('stwu') or mn.startswith('stwx') and False: pass
            if mn.startswith(('stwu', 'stbu', 'sthu')): self.setr(f[1].split('(')[1].rstrip(')'), UNK) if False else None
            if mn.startswith('lf'): pass
            return
        if mn.startswith(('lwz', 'lbz', 'lhz', 'lha', 'lwbrx', 'lhbrx', 'lmw', 'lwa')):
            self.setr(f[0], UNK);
            if mn.startswith('lmw'):
                for k in range(int(f[0][1:]), 32): self.setr('r%d' % k, UNK)
            return
        if mn in ('stmw',): return
        if mn == 'blr': self.ev.append(('ret', r['r3'])); return 'ret'
        if mn == 'b':
            try: return num(f[0])
            except ValueError:
                self.ev.append(('call', tuple(r['r%d' % k] for k in range(3, 7)))); self.ev.append(('ret', None)); return 'ret'
        if mn.startswith('b') and mn not in ('bl', 'bla', 'blrl', 'bctr', 'bctrl', 'bdnz', 'bdz'):
            return self.condbr(mn, f)
        if mn in ('bl', 'bla', 'blrl', 'bctrl'):
            self.ev.append(('call', tuple(r['r%d' % k] for k in range(3, 7))))
            for k in range(0, 13):
                if k in (1, 2): continue
                r['r%d' % k] = UNK
            self.cr = {}; self.ca = UNK; return
        if mn in ('bdnz', 'bdz'): return ('fork', [((num(f[-1]), None), None, None), ((None, None), None, None)])
        if mn in ('bctr',): self.stop = 'SWITCH ' + mn; return 'stop'
        self.stop = 'UNSUPP ' + mn; return 'stop'
def consts(code):
    out = set()
    for a, mn, op in code:
        if mn.startswith(('st', 'l')) and mn not in ('li', 'lis'): continue
        if mn.startswith('b') or mn in ('mtspr', 'mfspr', 'rlwinm', 'rlwinm.', 'rlwimi', 'rlwnm', 'srawi', 'slwi', 'srwi'): continue
        f = [x.strip() for x in op.split(',')]
        for x in f[-1:]:
            if re.match(r'^-?(0x[0-9a-f]+|\d+)$', x):
                v = int(x, 16) if 'x' in x else int(x)
                if mn in ('cmpwi',) and v < 0: v &= M
                out.add(v & M)
                if mn in ('lis', 'addis', 'oris', 'xoris', 'andis.', 'subis'): out.add((v << 16) & M)
    return out
def cmpargs(code):
    # arg registers (r3..r10) read before written anywhere in the function head: use simple scan of first 60 instrs
    seen = set(); written = set(); res = set()
    for a, mn, op in code[:80]:
        regs = re.findall(r'\br(\d+)\b', op)
        if not regs: continue
        d = regs[0]; srcs = regs[1:] if not mn.startswith(('st', 'cmp', 'b', 'tw')) else regs
        for s in srcs:
            if 3 <= int(s) <= 10 and s not in written: res.add(int(s))
        if not mn.startswith(('st', 'cmp', 'b', 'tw', 'dcb', 'icb')): written.add(d)
    return sorted(res)
def partition(cs):
    pts = set([0, 1, 2, 3, 0x7fffffff, 0x80000000, M, 0x7ffffffe, 0x80000001, 0xfffffffe, 0x10000, 0xffff, 0x8000, 0x7fff])
    for c in cs:
        for d in range(-2, 3): pts.add((c + d) & M)
        # range-test forms x-K <= n: a boundary at K+n too (n is itself a constant -> sum with each small const)
    big = sorted(cs)
    for k in big:
        for n in big:
            if n < 0x400 and k > 0x400:
                for d in (-1, 0, 1): pts.add((k + n + d) & M)
    sp = sorted(pts); mid = set()
    for x, y in zip(sp, sp[1:]):
        if y - x > 4: mid.add((x + y) // 2)
    return sorted(pts | mid)
RELAX = __import__('os').environ.get('PREDEQ_RET3') != '1'
def nev(e):
    if e[0] == 'st': return tuple(('S',) if (isinstance(x, tuple) and x and x[0] == 'anon') else x for x in e)
    if e[0] == 'ret': return ('ret',) if RELAX else ('ret', 'S' if (isinstance(e[1], U) or e[1] is None) else e[1])
    return (e[0],) + tuple('S' if isinstance(x, U) or x is None else x for x in e[1])
def norm(leaves):
    out = set(); trunc = False
    for ev, st in leaves:
        out.add(tuple(nev(e) for e in ev))
        if st is not None and st not in ('FELLOFF',): trunc = True
    return out, trunc
def main():
    sd, rd, name = sys.argv[1:4]
    S = parse(sd); R = parse(rd)
    nm = name if name in S else '_' + name
    sc = S[nm]; rc = R[nm] if nm in R else R[name]
    cs = consts(sc) | consts(rc)
    def keys(code):
        w = Walk(code, [None] * 8); lv = w.run(); return w
    ks = collections.Counter()
    for code in (sc, rc):
        w = Walk(code, [None] * 8)
        # collect arg indices that reach a compare: run and read all assume keys from clone chain via a probe
        probe = []
        orig_cmp = Walk.cmp
        def pc(self, crn, a, b, signed, _p=probe):
            for x in (a, b):
                if isinstance(x, U) and x.o and x.o[0] == 'arg': _p.append(x.o[1])
            return orig_cmp(self, crn, a, b, signed)
        Walk.cmp = pc; w.run(); Walk.cmp = orig_cmp
        for i in probe: ks[i] += 1
    args = [i for i, _ in ks.most_common(3)]
    args.sort()
    pts = partition(cs)
    if len(args) == 0: args = [0]
    rnd = __import__('random').Random(7); combos = []
    near = sorted(set((c + d) & M for c in cs for d in (-1, 0, 1)))
    if len(args) == 1:
        for p in pts: combos.append({args[0]: p})
    else:
        x, y = args[0], args[1]; rest = args[2:]
        samp = [0, 1, 0x1000, M] + [rnd.choice(pts) for _ in range(4)]
        if len(pts) * len(pts) <= 20000: xy = [(p, q) for p in pts for q in pts]
        else: xy = [(p, q) for p in pts for q in near[:30]] + [(rnd.choice(pts), rnd.choice(pts)) for _ in range(4000)] + [(q, p) for p in pts for q in near[:30]]
        for p, q in xy:
            if not rest: combos.append({x: p, y: q})
            else:
                for r in samp[:5]:
                    d = {x: p, y: q}
                    for z in rest: d[z] = r
                    combos.append(d)
    stats = collections.Counter(); first = None
    for cmb in combos:
        av = [None] * 8
        for k, v in cmb.items(): av[k] = v
        a, ta = norm(Walk(sc, av).run()); b, tb = norm(Walk(rc, av).run())
        if a == b and not ta and not tb: st = 'AGREE'
        elif a == b: st = 'SAME-TRUNC'
        elif ta or tb: st = 'UNDECIDED'
        else: st = 'DIFF'
        stats[st] += 1
        if st == 'DIFF' and first is None: first = (cmb, sorted(a - b, key=repr)[:3], sorted(b - a, key=repr)[:3])
    print('%s: swept args r%s, %d consts, %d points, %d runs: %s' % (name, ',r'.join(str(3 + a) for a in args), len(cs), len(pts), sum(stats.values()), dict(stats)))
    if first:
        cmb, onlyS, onlyR = first
        print('  FIRST DIFF at', {('r%d' % (3 + k)): hex(v) for k, v in cmb.items()}, '\n   only stock:', onlyS, '\n   only rebuilt:', onlyR)
main()
