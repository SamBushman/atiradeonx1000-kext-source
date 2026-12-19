#!/usr/bin/env python3
"""callflow.py - per-call-site argument VALUE-FLOW comparison, stock vs rebuilt head (fork F, Dec 19; request: H, #360 follow-up).

Why: #360 (_RepifyConstantLoopSimple passed a float count to the K&R-declared _AddConstantParam; the head promoted it to double so r7/r8 held the
double's words instead of the float bits) passed every differential because the callee never completed on the fuzz inputs.  This tool compares,
statically, WHAT VALUE each call passes in each ABI argument location, for the paired function of every closed ledger row.

Method (see README_callflow.md):
 * stock function = ledger row (corp, name, stock_addr, size); head function = the head image's symbol of the same NAME (name, _name, __name, alias map,
   demangled C++ name), extent = symbol to the next function symbol.  No symbol -> UNPAIRED.  (Never the ledger head_addr column: it is stale.)
 * CFG per function (blocks split at branch targets / after branches, inline jump tables, bdnzl .+4 get-pc idiom); forward symbolic dataflow
   (worklist, joins merge: equal -> kept, different -> TOP = unresolved).  State: GPR/FPR forms, r1-relative frame cells keyed by distance from the
   function-entry sp (so frames of different sizes line up), LR/CTR.  Incoming parameters are ARGk / FARGk.
 * Value forms (hashable tuples): const, arg, ld(base,off,size), res(callee,args-hash), op(class, operands) with commutative sorting and a few
   normalisations (mr/ori 0/addi 0, lis+ori, rlwinm aliases), frame spills round-trip (stw/lwz, stfs/lwz = f32bits(v), stfd/lwz = hi(v)/lo(v), int->float
   magic-double idiom = i2f(x)).  Loads from the read-only text segment are folded to constants; unnamed global addresses compare equal to any global
   address (weak, counted).
 * Call sites: bl/bla, bctrl (target = CTR form: import via the lazy/non-lazy pointer or stub name, else indirect), tail calls (b/bctr out of the extent).
   Callee identity: import stub / pointer -> import name (both images); in-image -> ledger name (stock addr) / head symbol -> canonical name.
 * Per call site the compared locations are r3..r10, f1..f13 and the outgoing stack words 0x38..0x70.  A location is 'live' when it was written since the previous
   call on the path (fresh), or still holds its own incoming parameter.  Sites are paired per callee by data-flow equivalence (then by order).
 * Verdict per function: SAME-FLOW / DIFFERENT (site, location, stock form, head form; VALUE, FPCLASS or COUNT or EXTRA) / UNRESOLVED (TOP or unknown callee on a
   compared location) / UNPAIRED / ERROR.
Output TSV: corpus,row,verdict,site,reg,stock_form,head_form.   usage: callflow.py [--head-glprog NAME] [--only CORP] [--name NAME] [--out FILE] [--verbose]"""
import sys, os, re, struct, bisect, collections, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN); md.detail = False
IMG = os.path.expanduser('~/g5logs/proof_ledger/ca/img/')
LEDGER = os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')
ALIAS = os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/long_name_alias.map')
CLOSED = {'PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL', 'DOCUMENTED-DEVIATION', 'INTEGRATION-COVERED'}
CORP = {'GLEngine': ('stock_gleng_GLEngine', 'head_gleng'), 'GLDriver': ('stock_gld_ATIRadeonX1000GLDriver', 'head_gld'),
        'libGLProgrammability': ('stock_libGLProgrammability.dylib', 'head_glprog'), 'GA': ('stock_ga_ATIRadeonX1000GA', 'head_ga'),
        'VA': ('stock_va_ATIRadeonX1000VADriver', 'head_va')}
M32 = 0xffffffff
TOP = ('top',)
UNDEF = ('undef',)
ARGR = ['r%d' % i for i in range(3, 11)]; ARGF = ['f%d' % i for i in range(1, 14)]
VOLG = ['r0'] + ['r%d' % i for i in range(3, 13)]; VOLF = ['f%d' % i for i in range(0, 14)]
STACK_ARGS = range(0x38, 0x58, 4)

def s32(x): x &= M32; return x - (1 << 32) if x & 0x80000000 else x
def C(n): return ('c', n & M32)

# --------------------------------------------------------------------------------------------- images
class Img:
    def __init__(self, path, is_stock, ledger_names=None):
        self.m = machoutil.load(path); self.stock = is_stock; m = self.m
        self.fsyms = {}; self.dsyms = []
        for s in m.syms:
            if s['sect'] > 0 and (s['type'] & 0xe) == 0xe and s['name']:
                (self.fsyms if self._in_text(s['value']) else None) is not None and self.fsyms.setdefault(s['name'], s['value'])
        self.fstarts = sorted(set(self.fsyms.values()))
        self.addr2name = {}
        for n, a in self.fsyms.items(): self.addr2name.setdefault(a, n)
        if ledger_names:
            for a, n in ledger_names.items(): self.addr2name.setdefault(a, n)
            self.fstarts = sorted(set(self.fstarts) | set(ledger_names))
        self.dsyms = sorted((s['value'], s['name']) for s in m.syms if s['sect'] > 0 and not self._in_text(s['value']) and s['name'])
        self.dstarts = [a for a, _ in self.dsyms]
        self.imp_stub = {}; self.imp_slot = {}
        sy = m.syms
        for sec in m.secs:
            n = sec['name']
            if n.startswith('__picsymbolstub') or n in ('__symbol_stub', '__picsymbol_stub'):
                sz = sec['r2'] or 32
                for k in range(sec['size'] // sz if sz else 0):
                    ix = sec['r1'] + k
                    if ix < len(m.indirect) and m.indirect[ix] < len(sy): self.imp_stub[sec['addr'] + k * sz] = sy[m.indirect[ix]]['name']
            elif n in ('__la_symbol_ptr', '__nl_symbol_ptr'):
                for k in range(sec['size'] // 4):
                    ix = sec['r1'] + k
                    if ix < len(m.indirect) and m.indirect[ix] < len(sy): self.imp_slot[sec['addr'] + 4 * k] = sy[m.indirect[ix]]['name']
        # external relocations on data words (head images link imports through relocs)
        self.text_lo = min((s['vmaddr'] for s in m.segs if s['name'] == '__TEXT'), default=0)
        self.text_hi = max((s['vmaddr'] + s['vmsize'] for s in m.segs if s['name'] == '__TEXT'), default=0)
    def _in_text(self, a):
        for s in self.m.secs:
            if s['name'] == '__text' and s['addr'] <= a < s['addr'] + s['size']: return True
        return False
    def word(self, a):
        try: return struct.unpack('>I', self.m.read(a, 4))[0]
        except Exception: return None
    def read(self, a, n):
        try: return self.m.read(a, n)
        except Exception: return None
    def fn_extent(self, a, hint=None):
        i = bisect.bisect_right(self.fstarts, a)
        end = self.fstarts[i] if i < len(self.fstarts) else a + (hint or 0x400)
        return end
    def in_text(self, a): return self.text_lo <= a < self.text_hi
    def sym_for(self, a):
        i = bisect.bisect_right(self.dstarts, a) - 1
        if i >= 0 and a - self.dsyms[i][0] < 0x10000: return (self.dsyms[i][1], a - self.dsyms[i][0])
        return None

def load_aliases():
    al = {}
    try:
        for l in open(ALIAS):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 2: al[p[0]] = p[1]; al[p[1]] = p[0]
    except Exception: pass
    return al

def canon(n):
    n = n.lstrip('_') if n else n
    return n

def build_head_index(H):
    idx = {}
    for n, a in H.fsyms.items(): idx.setdefault(canon(n), a)
    ms = [n for n in H.fsyms if n.startswith(('_Z', '__Z'))]
    if ms:
        out = subprocess.run(['c++filt'], input='\n'.join(n[1:] if n.startswith('__Z') else n for n in ms), capture_output=True, text=True).stdout.split('\n')
        for n, d in zip(ms, out):
            q = re.sub(r'\(.*$', '', d).replace('::', '__')
            idx.setdefault(canon(q), H.fsyms[n]); idx.setdefault(canon(n), H.fsyms[n])
    return idx

# --------------------------------------------------------------------------------------------- decode
class Ins:
    __slots__ = ('a', 'm', 'ops', 'raw')
def parse_ops(s):
    return [x.strip() for x in s.split(',')] if s.strip() else []
def num(s):
    s = s.strip()
    try: return int(s, 0)
    except Exception: return None
def memop(s):
    m = re.match(r'^(-?(?:0x[0-9a-fA-F]+|\d+))?\((r\d+)\)$', s.replace(' ', ''))
    if not m: return None
    return (num(m.group(1)) if m.group(1) else 0, m.group(2))

DECSTAT = [None]
def decode(img, lo, hi):
    code = img.read(lo, hi - lo)
    if code is None: return None
    out = {}
    pos = lo; nskip = 0
    while pos < lo + len(code):           # Capstone stops at the first undecodable word (an inline jump table after a bctr): resync one word later
        last = pos
        for i in md.disasm(code[pos - lo:], pos):
            x = Ins(); x.a = i.address; x.m = i.mnemonic; x.ops = parse_ops(i.op_str); x.raw = struct.unpack('>I', code[i.address - lo:i.address - lo + 4])[0]
            out[i.address] = x; last = i.address + 4
        if last > pos or pos in out: pos = last + 4; nskip += 1 if last + 4 <= lo + len(code) and last not in out else 0
        else: pos = last + 4; nskip += 1
    DECSTAT[0] = (len(out), nskip, len(code) // 4)
    return out

def const_switch(words, start, pc):
    """Darwin gcc constant-index jump (`addis rT,rBase,hi; addi rT,rT,lo; lwz rX,d(rT); add rX,rX,rT; mtctr rX; bctr`, no bound compare):
    single live target = tbl + word[tbl+d], tbl = base+hi*65536+lo, base = the `bl .+4`/`mflr rBase` pc. Returns the address or None."""
    end = start + 4 * len(words)
    def W(a): return words[(a - start) // 4]
    i = (pc - start) // 4
    if i < 4: return None
    mt = W(pc - 4)
    if (mt >> 26) != 31 or ((mt >> 1) & 0x3ff) != 467: return None
    ad = W(pc - 8)
    if (ad >> 26) != 31 or ((ad >> 1) & 0x1ff) != 266: return None
    rX = (mt >> 21) & 31; ra = (ad >> 16) & 31; rb = (ad >> 11) & 31
    if (ad >> 21) & 31 != rX: return None
    rT = rb if ra == rX else ra
    d = None; lo = hi = rB = None
    for k in range(3, 40):
        if i - k < 0: break
        w = W(pc - 4 * k); op = w >> 26
        if op == 32 and d is None and ((w >> 21) & 31) == rX and ((w >> 16) & 31) == rT:      # lwz rX,d(rT)
            d = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 14 and ((w >> 21) & 31) == rT and ((w >> 16) & 31) == rT and lo is None and d is not None:
            lo = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 15 and ((w >> 21) & 31) == rT and lo is not None and hi is None:
            rB = (w >> 16) & 31; hi = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        if hi is not None: break
    if d is None or lo is None or hi is None: return None
    base = None
    for j in range(0, i):
        w = W(start + 4 * j)
        if (w >> 26) == 31 and ((w >> 1) & 0x3ff) == 339 and ((w >> 21) & 31) == rB and j >= 1:     # mflr rB
            for q in range(1, 9):
                if j - q < 0: break
                b = W(start + 4 * (j - q))
                if (b >> 26) in (16, 18) and (b & 1):
                    off = b & 0x03fffffc if (b >> 26) == 18 else b & 0xfffc
                    if (b >> 26) == 18 and off & 0x02000000: off -= 0x04000000
                    if (b >> 26) == 16 and off & 0x8000: off -= 0x10000
                    if off == 4: base = start + 4 * (j - q) + 4
    if base is None: return None
    a = base + hi * 65536 + lo + d
    if not (start <= a < end): return None
    off = W(a); off = off - (1 << 32) if off & 0x80000000 else off
    t = (base + hi * 65536 + lo + off) & 0xffffffff
    return t if t & 3 == 0 else None

def unbounded_switch(words, start, pc):
    """PIC jump table with no `cmplwi` bound in reach (`addis rT,rBase,hi; addi rT,rT,lo; lwzx rX,rI,rT; add rX,rX,rT; mtctr rX; bctr`): arms = consecutive table words whose
    tbl+word is a 4-aligned address inside the window, stopping at the first word that is not (>=2 entries required). Returns the target list or None."""
    end = start + 4 * len(words)
    def W(a): return words[(a - start) // 4]
    i = (pc - start) // 4
    if i < 4: return None
    mt = W(pc - 4)
    if (mt >> 26) != 31 or ((mt >> 1) & 0x3ff) != 467: return None
    ad = W(pc - 8)
    if (ad >> 26) != 31 or ((ad >> 1) & 0x1ff) != 266: return None
    rX = (mt >> 21) & 31; ra = (ad >> 16) & 31; rb = (ad >> 11) & 31
    if (ad >> 21) & 31 != rX: return None
    rT = rb if ra == rX else ra
    lo = hi = rB = None
    for k in range(3, 40):
        if i - k < 0: break
        w = W(pc - 4 * k); op = w >> 26
        if op == 14 and ((w >> 21) & 31) == rT and ((w >> 16) & 31) == rT and lo is None:
            lo = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 15 and ((w >> 21) & 31) == rT and lo is not None and hi is None:
            rB = (w >> 16) & 31; hi = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        if hi is not None: break
    if lo is None or hi is None: return None
    base = None
    for j in range(0, i):
        w = W(start + 4 * j)
        if (w >> 26) == 31 and ((w >> 1) & 0x3ff) == 339 and ((w >> 21) & 31) == rB and j >= 1:
            for q in range(1, 9):
                if j - q < 0: break
                b = W(start + 4 * (j - q))
                if (b >> 26) in (16, 18) and (b & 1):
                    off = b & 0x03fffffc if (b >> 26) == 18 else b & 0xfffc
                    if (b >> 26) == 18 and off & 0x02000000: off -= 0x04000000
                    if (b >> 26) == 16 and off & 0x8000: off -= 0x10000
                    if off == 4: base = start + 4 * (j - q) + 4
    if base is None: return None
    tbl = base + hi * 65536 + lo; out = []; a = tbl
    while start <= a < end and len(out) < 512:
        off = W(a); off = off - (1 << 32) if off & 0x80000000 else off
        t = (tbl + off) & 0xffffffff
        if t & 3 or not (start <= t < end): break
        out.append(t); a += 4
    return out if len(out) >= 2 else None

def find_tables(ins, lo, hi, img):
    skip = set(); jt = {}   # bctr addr -> [targets]
    addrs = sorted(ins)
    for ad in addrs:
        if ad in skip: continue
        i = ins[ad]
        if i.m == 'bctr':
            k = None
            for b in range(1, 14):
                p = ins.get(ad - 4 * b)
                if p is not None and p.m.startswith('cmpl') and len(p.ops) >= 2:
                    v = num(p.ops[-1])
                    if v is not None: k = v; break
            try:                                  # Darwin PIC jump table (addis/addi from the pic base, offsets relative to the table): proof_cov.switch_targets recovers the arms
                sys.path.insert(0, os.path.expanduser('~/g5logs/proof_ledger/wt/Tools/userspace')); import proof_cov
                raw_ = img.read(lo, hi - lo)
                words_ = list(struct.unpack('>%dI' % (len(raw_) // 4), raw_[:len(raw_) // 4 * 4])) if raw_ else []
                sw_ = proof_cov.switch_targets(words_, lo, ad) if words_ else None
            except Exception: sw_ = None
            if sw_:
                jt[ad] = [t for t in sw_ if lo <= t < hi]; continue
            try:
                ub_ = unbounded_switch(words_, lo, ad) if words_ and k is None else None
            except Exception: ub_ = None
            if ub_:
                jt[ad] = [t for t in ub_ if lo <= t < hi]; continue
            try:                                  # constant-index PIC table: `lwz rX,d(rT); add rX,rX,rT; mtctr rX; bctr` with rT = base+hi<<16+lo -> exactly one live arm
                cs_ = const_switch(words_, lo, ad) if words_ else None
            except Exception: cs_ = None
            if cs_ is not None:
                if lo <= cs_ < hi: jt[ad] = [cs_]
                else: jt[ad] = []
                continue
            tb = ad + 4
            if k is None:
                n_ = 0
                while (img.word(tb + 4 * n_) or 0xffffffff) >> 26 == 0 and tb + 4 * n_ < hi: n_ += 1
                k = n_ - 1 if n_ else None
            if k is not None and k < 4096:
                tg = []
                for e in range(k + 1):
                    w = img.word(tb + 4 * e); skip.add(tb + 4 * e)
                    if w is None: break
                    t = (tb + w) & M32
                    if lo <= t < hi: tg.append(t)
                jt[ad] = tg
    return skip, jt

# --------------------------------------------------------------------------------------------- value normalisation
COMM = {'add', 'mullw', 'and', 'or', 'xor', 'mulhw', 'mulhwu', 'fadd', 'fmul'}
def possible_bits(x):
    if not isinstance(x, tuple) or not x: return M32
    if x[0] == 'c': return x[1] & M32
    if x[0] == 'op' and len(x) == 4:
        if x[1] == 'and': return possible_bits(x[2]) & possible_bits(x[3])
        if x[1] == 'lshr' and isc(x[3]): return possible_bits(x[2]) >> x[3][1]
    return M32
def mkop(name, *a):
    if any(x == TOP for x in a): return TOP
    if any(x == UNDEF for x in a): return UNDEF
    if name == 'and' and len(a) == 2 and sum(1 for x in a if isc(x)) == 1:
        k_ = a[0] if isc(a[0]) else a[1]; y_ = a[1] if isc(a[0]) else a[0]; m_ = k_[1]
        if isinstance(y_, tuple) and len(y_) == 4 and y_[0] == 'op' and y_[1] == 'and':
            c_ = y_[3] if isc(y_[3]) else y_[2] if isc(y_[2]) else None
            if c_ is not None: return mkop('and', y_[2] if c_ is y_[3] else y_[3], C(m_ & c_[1]))
        if possible_bits(y_) & ~m_ & M32 == 0: return y_
        if isinstance(y_, tuple) and len(y_) == 4 and y_[0] == 'op' and y_[1] == 'lshr' and isc(y_[3]):
            n_ = y_[3][1]; mm_ = m_ & (M32 >> n_)
            return mkop('lshr', mkop('and', y_[2], C((mm_ << n_) & M32)), y_[3])
        if m_ == M32: return y_
    if a and all(isinstance(x, tuple) and x and x[0] == 'c' for x in a):
        v = [x[1] for x in a]
        try:
            if name == 'slw': return C(v[0] << (v[1] & 63) if (v[1] & 63) < 32 else 0)
            if name == 'srw': return C(v[0] >> (v[1] & 63) if (v[1] & 63) < 32 else 0)
            if name == 'rotlw': n = v[1] & 31; return C(((v[0] << n) | (v[0] >> (32 - n))) if n else v[0])
            if name == 'subfic': return C(v[1] - v[0])
            if name == 'or': return C(v[0] | v[1])
            if name == 'and': return C(v[0] & v[1])
            if name == 'xor': return C(v[0] ^ v[1])
            if name == 'srawi': return C(s32(v[0]) >> v[1])
        except Exception: pass
    if name in COMM: a = tuple(sorted(a, key=repr))
    return ('op', name) + tuple(a)
def isc(x): return x[0] == 'c'
def lin_of(v):
    if v[0] == 'lin': return v[1], dict(v[2])
    if v[0] == 'c': return v[1], {}
    return 0, {v: 1}
def mk_lin(c, terms):
    t = {k: (x & M32) for k, x in terms.items() if (x & M32)}
    c &= M32
    if not t: return C(c)
    if c == 0 and len(t) == 1:
        (k, x), = t.items()
        if x == 1: return k
    return ('lin', c, tuple(sorted(t.items(), key=repr)))
def lin_combine(a, b, sgn=1):
    if TOP in (a, b) or UNDEF in (a, b): return TOP if TOP in (a, b) else UNDEF
    ca, ta = lin_of(a); cb, tb = lin_of(b)
    for k, x in tb.items(): ta[k] = ta.get(k, 0) + sgn * x
    return mk_lin(ca + sgn * cb, ta)
def _mask_of(mb, me):
    m = 0
    for bit in range(32):
        if (mb <= me and mb <= bit <= me) or (mb > me and (bit >= mb or bit <= me)): m |= 1 << (31 - bit)
    return m
def _rotl(v, n): n &= 31; return ((v << n) | (v >> (32 - n))) & M32 if n else v
def rlw_norm(x, sh, M):
    """canonical form of rotl(x, sh) & M for non-constant x: masks and shifts that do not wrap are expressed as (and x m) / lin scale / lshr"""
    if isinstance(x, tuple) and len(x) == 4 and x[0] == 'op' and x[1] == 'and' and isc(x[3]): M &= _rotl(x[3][1], sh); x = x[2]
    sh &= 31
    if sh == 0:
        return x if M == M32 else mkop('and', x, C(M))
    if M & ((1 << sh) - 1) == 0:
        src = M >> sh
        y = x if src == (M32 >> sh) else mkop('and', x, C(src))
        return lin_scale(y, 1 << sh)
    n = 32 - sh
    if M >> sh == 0:
        src = (M << n) & M32
        y = x if src == ((M32 << n) & M32) else mkop('and', x, C(src))
        return mkop('lshr', y, C(n))
    for mb in range(32):
        for me in range(32):
            if _mask_of(mb, me) == M: return mkop('rlw', x, C(sh), C(mb), C(me))
    return mkop('rlwm', x, C(sh), C(M))
def lin_scale(a, k):
    if a in (TOP, UNDEF): return a
    ca, ta = lin_of(a)
    return mk_lin(ca * k, {t: x * k for t, x in ta.items()})
def add_f(a, b):
    if a in (TOP, UNDEF) or b in (TOP, UNDEF): return TOP if TOP in (a, b) else UNDEF
    if a[0] == 'sp' and isc(b): return ('sp', a[1] + s32(b[1]))
    if b[0] == 'sp' and isc(a): return ('sp', b[1] + s32(a[1]))
    if a[0] == 'gaddr' and isc(b): return ('gaddr', (a[1] + b[1]) & M32)
    if b[0] == 'gaddr' and isc(a): return ('gaddr', (b[1] + a[1]) & M32)
    return lin_combine(a, b)

class State:
    __slots__ = ('r', 'mem', 'fresh', 'cmp', 'cmpf')
    def __init__(self): self.r = {}; self.mem = {}; self.fresh = set(); self.cmp = None; self.cmpf = None
    def copy(self):
        s = State(); s.r = dict(self.r); s.mem = dict(self.mem); s.fresh = set(self.fresh); s.cmp = self.cmp; s.cmpf = self.cmpf; return s
TOPWHY = {}
PHIU = {}
def reaches(g, a, b):
    seen = {a}; st = [a]
    while st:
        x = st.pop()
        if x == b: return True
        for y in g.get(x, ()):
            if y not in seen: seen.add(y); st.append(y)
    return False
def subst(v, old, new):
    if v == old: return new
    if isinstance(v, tuple):
        t = tuple(subst(x, old, new) for x in v)
        return t[1] if len(t) == 2 and t[0] == 'phi' and isinstance(t[1], tuple) and t[1] and t[1][0] == 'phi' else t
    if isinstance(v, frozenset): return frozenset(subst(x, old, new) for x in v)
    return v
def mkphi(x):
    """('phi', init): the loop-carried value; phi(phi(x)) = phi(x); phi of a selection keeps the (normalised) selection."""
    if isinstance(x, tuple) and x and x[0] == 'phi': return x
    return ('phi', x)
def occurs(e, v):
    if v == e: return True
    if isinstance(v, (tuple, frozenset)): return any(occurs(e, x) for x in v)
    return False
def mksel(u):
    """selection of alternatives: flatten, drop an alternative x when phi(x) is also present (the loop value subsumes its init), singleton -> element."""
    flat = set()
    for e in u:
        if isinstance(e, tuple) and e and e[0] == 'sel': flat |= e[1]
        else: flat.add(e)
    for p_ in [e for e in flat if isinstance(e, tuple) and e and e[0] == 'phi']:
        for e in [e for e in flat if not (isinstance(e, tuple) and e and e[0] == 'phi')]:
            if p_[1] != e and occurs(e, p_[1]) and p_ in flat: flat.discard(p_); flat.add(('phi', e)); PHIU.setdefault(e, set()).update(subst(u, p_, ('phi', e)) for u in PHIU.get(p_[1], ()))      # sel{x, phi(g(x))}: the walk from x (list/pointer chase) = phi(x); rev 10: the rotated loop's updates move to the new phi
    flat = {e for e in flat if not (isinstance(e, tuple) and e and e[0] != 'phi' and ('phi', e) in flat)}
    ph_ = [e[1] for e in flat if isinstance(e, tuple) and e and e[0] == 'phi']
    flat = {e for e in flat if (isinstance(e, tuple) and e and e[0] == 'phi') or not any(i_ != e and occurs(i_, e) for i_ in ph_)}   # a value derived from a loop phi's init is subsumed by that phi (the walk)
    if len(flat) == 1: return next(iter(flat))
    if len(flat) > 4: return TOP
    return ('sel', frozenset(flat))
def _join(k, x, y, back):
    """rev 9 value join.  x = value already at the block entry, y = incoming.  Different values: TOP only when one side is TOP/undefined; a BACK edge builds the loop phi
    ('phi', init) (init = the forward-arrival value, register-agnostic; the update forms are collected in PHIU[init] and compared between the images afterwards); a forward join builds
    the symmetric selection ('sel', frozenset of alternatives) (at most 4)."""
    if x == y: return x
    if x == TOP or y == TOP or x == UNDEF or y == UNDEF: return TOP
    if back:
        if isinstance(x, tuple) and x and x[0] == 'phi': PHIU.setdefault(x[1], set()).add(subst(y, x[1], x) if y != x[1] else x); return x
        PHIU.setdefault(x, set()).add(subst(y, x, ('phi', x)) if y != x else ('phi', x)); return mkphi(x)
    xs = x[1] if isinstance(x, tuple) and x and x[0] == 'sel' else frozenset([x])
    ys = y[1] if isinstance(y, tuple) and y and y[0] == 'sel' else frozenset([y])
    return mksel(xs | ys)
def merge(a, b, blk=None, back=False):
    if a is None: return b.copy(), True
    n = State(); ch = False
    for k in set(a.r) | set(b.r):
        x = a.r.get(k, UNDEF); y = b.r.get(k, UNDEF)
        n.r[k] = _join(k, x, y, back)
        if n.r[k] == TOP and x != TOP: TOPWHY.setdefault(k, set()).add(blk)
        if n.r[k] != x: ch = True
    for k in set(a.mem) | set(b.mem):
        x = a.mem.get(k, UNDEF); y = b.mem.get(k, UNDEF)
        n.mem[k] = _join(('m', k), x, y, back)
        if n.mem[k] == TOP and x != TOP: TOPWHY.setdefault('m%d' % k, set()).add(blk)
        if n.mem[k] != x: ch = True
    n.fresh = a.fresh | b.fresh
    if n.fresh != a.fresh: ch = True
    return n, ch

class Site:
    nparams = 0
    def __init__(self, addr, callee, tail): self.addr = addr; self.callee = callee; self.tail = tail; self.regs = {}; self.fresh = set(); self.sig = None

class Analyzer:
    def __init__(self, img, resolver):
        self.img = img; self.res = resolver
    def run(self, lo, hi, init_from=None):
        img = self.img
        ins = decode(img, lo, hi); self.dec = DECSTAT[0]
        if not ins: raise RuntimeError('decode')
        self.skip, self.jt = find_tables(ins, lo, hi, img)
        self.ins = ins; self.lo = lo; self.hi = hi
        addrs = [a for a in sorted(ins) if a not in self.skip]
        leaders = {lo}
        for a in addrs:
            i = ins[a]; m = i.m
            if m.startswith('b') and m not in ('blr', 'bctr', 'bctrl', 'blrl'):
                t = self.btarget(i)
                is_pic = m in ('bdnzl', 'bcl') or (m == 'bl' and t == a + 4)
                if t is not None and lo <= t < hi and not is_pic: leaders.add(t)
                if not (m in ('bl', 'bla') or is_pic or m in ('b', 'ba') and False): leaders.add(a + 4) if m not in ('bl', 'bla') else None
                if m in ('b', 'ba'): leaders.add(a + 4)
            if m in ('blr', 'bctr'): leaders.add(a + 4)
        for tg in self.jt.values(): leaders |= set(tg)
        leaders = sorted(x for x in leaders if x in ins and x not in self.skip)
        self.blocks = {}
        for k, l in enumerate(leaders):
            end = leaders[k + 1] if k + 1 < len(leaders) else hi
            self.blocks[l] = [a for a in addrs if l <= a < end]
        init = State()
        for i in range(0, 32): init.r['r%d' % i] = ('init', 'r%d' % i)
        for k, r in enumerate(ARGR): init.r[r] = ('arg', k)
        for i in range(0, 32): init.r['f%d' % i] = ('init', 'f%d' % i)
        for k, r in enumerate(ARGF): init.r[r] = ('farg', k)
        init.r['r1'] = ('sp', 0); init.r['lr'] = ('lr0',); init.r['ctr'] = UNDEF
        self.sites = {}; self.unres = set(); self.indcalls = 0; TOPWHY.clear(); PHIU.clear(); self.stores = {}; self.inlined = False; self.last_site = None; self.brc = {}
        self.nparams = self.scan_params(ins, addrs)
        if init_from is not None:
            for r_ in ARGR + ARGF + ['r%d' % i for i in range(0, 32) if i != 1] + ['f%d' % i for i in range(0, 32)]:
                if r_ in init_from.r: init.r[r_] = init_from.r[r_]
            init.fresh = set(init_from.fresh)
            if getattr(self, 'keep_sp', False): init.r['r1'] = init_from.r['r1']; init.mem = dict(init_from.mem)
        entry = {lo: init}; work = [lo]; visits = collections.Counter(); gedges = {}
        while work:
            b = work.pop(0); visits[b] += 1
            if visits[b] > 12: continue
            st = entry[b].copy(); succ = self.exec_block(b, st)
            for s_, sst in succ:
                if s_ not in self.blocks: continue
                gedges.setdefault(b, set()).add(s_)
                nst, ch = merge(entry.get(s_), sst, s_, (s_ <= b) if s_ not in entry else reaches(gedges, s_, b))      # rev 10: a back edge = the target already has an entry state and can reach the source over the observed edges (rotated loops laid out forward)
                if s_ not in entry or ch: entry[s_] = nst; work.append(s_) if s_ not in work else None
        self.entry = entry; self.gedges = gedges
        self.phiu = {k: frozenset(v) for k, v in PHIU.items()}
        self.topwhy = {k: sorted(v) for k, v in TOPWHY.items()}
        for si in self.sites.values(): si.topwhy = self.topwhy
        return list(self.sites.values())
    def scan_params(self, ins, addrs):
        W = set(); P = set(); PF = set(); SPL = set()
        for a in addrs:
            i = ins[a]; m = i.m; o = i.ops
            srcs = []; dest = None
            for k, x in enumerate(o):
                mo = memop(x)
                if mo: srcs.append(mo[1]); continue
                if re.match(r'^[rf]\d+$', x):
                    if k == 0 and not m.startswith(('st', 'cmp', 'fcmp', 'mt', 'b', 'tw', 'dcb')): dest = x
                    else: srcs.append(x)
            if m == 'stw' and len(o) == 2 and memop(o[1]) and memop(o[1])[1] == 'r1' and o[0] in ARGR and o[0] not in W:
                SPL.add(ARGR.index(o[0])); continue
            for r in srcs:
                if r in ARGR and r not in W: P.add(ARGR.index(r))
                if r in ARGF and r not in W: PF.add(ARGF.index(r))
            if dest: W.add(dest)
            if m in ('bl', 'bla', 'bctrl'): W |= set(VOLG) | set(VOLF)
        if {2, 3, 4, 5, 6, 7} <= SPL: self.varargs = True   # r5..r10 all spilled = va_start register save area
        else: P |= SPL
        self.nparams_f = (max(PF) + 1) if PF else 0
        self.pset = ({ARGR[i] for i in P} | {ARGF[i] for i in PF}); self.leafy = not any(ins[a].m in ('bl', 'bla', 'bctrl', 'blrl') for a in addrs)
        return (max(P) + 1) if P else 0
    def is_millicode(self, t):
        """register save/restore millicode: only stfd/lfd of f14..f31 (and lwz r0 / mtlr) ending in blr within 12 instructions"""
        if t is None: return False
        if not hasattr(self, '_mil'): self._mil = {}
        if t in self._mil: return self._mil[t]
        raw = self.img.read(t, 160); r = False
        if raw:
            seen_fp = False; ok = True
            for i in md.disasm(raw, t):
                m_ = i.mnemonic
                if m_ in ('stfd', 'lfd') and re.match(r'^f(1[4-9]|2\d|3[01]),', i.op_str): seen_fp = True; continue
                if m_ in ('lwz', 'stw') and i.op_str.startswith('r0,') or m_ in ('mtlr', 'nop', 'mflr'): continue
                if m_ == 'blr': r = ok and seen_fp; break
                ok = False; break
        self._mil[t] = r; return r
    def small_leaf(self, t):
        """target is a small call-free straight-line function ending in blr (<=40 insns): returns its instruction list"""
        if t is None: return None
        if not hasattr(self, '_leaf'): self._leaf = {}
        if t in self._leaf: return self._leaf[t]
        raw = self.img.read(t, 160); out = None
        if raw:
            lst = []
            for i in md.disasm(raw, t):
                x = Ins(); x.a = i.address; x.m = i.mnemonic; x.ops = parse_ops(i.op_str); x.raw = 0
                if i.mnemonic == 'blr': out = lst; break
                if i.mnemonic.startswith('b') or i.mnemonic in ('mflr', 'mtlr', 'mtctr', 'sc', 'tw', 'twi') : break
                lst.append(x)
                if len(lst) > 40: break
        self._leaf[t] = out
        return out
    def store_val(self, v, kind):
        v = self.canon_form(v)
        while isinstance(v, tuple) and v and v[0] in ('s', 'f32bits') and kind in ('fs', 'i'): v = v[1]
        if kind == 'fs':
            if isinstance(v, tuple) and v and v[0] == 'ld' and len(v) == 5 and v[4] == 'fp' and v[3] == 4: return v[:4]   # lfs/stfs copy == lwz/stw copy
            if isinstance(v, tuple) and v and v[0] == 'bits2f': return v[1]
        return v if kind != 'fd' else ('f64', v)
    def thunk(self, t):
        """follow single-instruction `b X` thunks (depth<=3)"""
        for _ in range(3):
            if t is None or not self.img.in_text(t): break
            raw = self.img.read(t, 4); i_ = next(md.disasm(raw, t), None) if raw else None
            if i_ is None or i_.mnemonic != 'b': break
            nt = num(i_.op_str)
            if nt is None: break
            t = nt
        return t
    def leaf_effects(self, t, st):
        """callee is a small in-image function: analyse it on a copy of the caller state; record its stores and its own sites on the last site"""
        site = self.last_site
        if site is None or site.callee[0] != 'fn' or getattr(self, 'depth', 0) >= 2 or t is None or not self.img.in_text(t): return
        ext = self.img.fn_extent(t, 0x100)
        if not (0 < ext - t <= 256): return
        sub = Analyzer(self.img, self.res); sub.depth = getattr(self, 'depth', 0) + 1
        saved_tw = dict(TOPWHY); saved_pu = {k: set(v) for k, v in PHIU.items()}
        try: subsites = sub.run(t, ext, init_from=st)
        except Exception: subsites = None
        TOPWHY.clear(); TOPWHY.update(saved_tw); PHIU.clear(); PHIU.update(saved_pu)      # rev13: the leaf's own run cleared the caller's loop-phi update table (PHIU is global)
        if subsites is None: return
        site.leaf = (list(sub.stores.values()), subsites)
    def btarget(self, i):
        if not i.ops: return None
        t = num(i.ops[-1])
        return t
    # ----- register helpers
    def g(self, st, r):
        if r == 'r0' and False: return C(0)
        return st.r.get(r, UNDEF)
    def setr(self, st, r, v, fresh=True):
        st.r[r] = v
        if fresh: st.fresh.add(r)
    def gp0(self, st, r):   # (rA|0) operand
        return C(0) if r == 'r0' else self.g(st, r)
    def ea(self, st, off, ra):
        return add_f(self.gp0(st, ra), C(off))
    def load_form(self, st, addr, size, kind):
        img = self.img
        if addr[0] == 'sp':
            d = addr[1]; cell = st.mem.get(d)
            if cell is not None:
                if size == 4 and cell[0] in ('w',): return cell[1]
                if size in (1, 2) and cell[0] == 'h' and cell[1] == size: return cell[2]
                if size == 4 and cell[0] in ('f32bits', 'hi', 'lo'): return cell
                if cell == TOP: return TOP
            if size in (1, 2):
                for k in range(0, 4):
                    c_ = st.mem.get(d - k)
                    if c_ is not None and c_[0] == 'w' and k + size <= 4 and c_[1] not in (TOP, UNDEF):
                        sh_ = 8 * (4 - size - k); v_ = c_[1]
                        if isc(v_): return C((v_[1] >> sh_) & ((1 << 8 * size) - 1))
                        if sh_: v_ = mkop('lshr', v_, C(sh_))
                        return mkop('and', v_, C((1 << 8 * size) - 1))
            return ('fldunk', size)
        if isc(addr):
            a = addr[1]
            sec = self.sec_of(a)
            if img.in_text(a) or sec in ('__const', '__literal4', '__literal8', '__const_coal'):
                raw = img.read(a, size)
                if raw is not None:
                    if kind == 'f': return ('fc', struct.unpack('>d', raw)[0].hex() if size == 8 else float(struct.unpack('>f', raw)[0]).hex())
                    return C(int.from_bytes(raw, 'big'))
            slot = img.imp_slot.get(a)
            if slot and sec == '__la_symbol_ptr': return ('imp', canon(slot))
            if sec in ('__nl_symbol_ptr', '__pointers', '__const', '__got') and size == 4:
                w = img.word(a)
                if slot: return ('imp', canon(slot))
                if w: return C(w)
            if slot: return ('imp', canon(slot))
            return ('gld', size)
        if self.is_gl(addr) or addr[0] == 'imp': return ('gld', size)
        return ('ld', addr, 0, size)
    def sec_of(self, a):
        for sec in self.img.m.secs:
            if sec['addr'] <= a < sec['addr'] + sec['size']: return sec['name']
        return None
    def is_gl(self, v):
        while isinstance(v, tuple) and v and v[0] == 'ld': v = v[1]
        return isinstance(v, tuple) and v and v[0] in ('gaddr', 'gld')
    def store_frame(self, st, addr, val, size, kind):
        if addr[0] != 'sp': return
        d = addr[1]
        if kind == 'fd':
            st.mem[d] = ('hi', val); st.mem[d + 4] = ('lo', val)
        elif kind == 'fs':
            st.mem[d] = ('f32bits', ('s', val) if val[0] != 's' else val)
        elif size == 4: st.mem[d] = ('w', val); st.mem.pop(d + 1, None)
        else: st.mem[d] = ('h', size, mkop('rlw', val, C(0), C(32 - 8 * size), C(31)) if val not in (TOP, UNDEF) else val)
    def eval_fp_load_frame(self, st, addr, kind):
        d = addr[1]; c0 = st.mem.get(d); c1 = st.mem.get(d + 4)
        if kind == 'd':
            if c0 and c1 and c0[0] == 'hi' and c1[0] == 'lo' and c0[1] == c1[1]: return c0[1]
            if c0 and c1 and c0[0] == 'w' and c1[0] == 'w':
                if isc(c0[1]) and isc(c1[1]): return ('fc', struct.unpack('>d', struct.pack('>II', c0[1][1], c1[1][1]))[0].hex())
                return ('dblw', c0[1], c1[1])
            return ('ld', 'frame', d, 8) if not (c0 == TOP or c1 == TOP) else TOP
        if c0 and c0[0] == 'f32bits': return c0[1][1] if c0[1][0] == 's' else c0[1]
        if c0 and c0[0] == 'w':
            w_ = c0[1]
            if w_[0] == 'ld' and len(w_) == 4 and w_[3] == 4: return ('ld', w_[1], w_[2], 4, 'fp')
            if isc(w_): return ('fc', float(struct.unpack('>f', struct.pack('>I', w_[1]))[0]).hex())
            return ('bits2f', w_)
        return ('ld', 'frame', d, 4) if c0 != TOP else TOP
    def callee_of(self, kind, target, st):
        if kind == 'direct':
            return self.res(target)
        f = st.r.get('ctr', UNDEF)
        if f[0] == 'imp': return ('fn', f[1])
        if f == TOP: return ('indirect', 'TOP')
        return ('indirect', f)
    # ----- block execution
    def exec_block(self, b, st):
        ins = self.ins; img = self.img; out = []; last = None
        for a in self.blocks[b]:
            i = ins[a]; m = i.m; o = i.ops; last = i
            try:
                r = self.step(a, i, m, o, st, out)
            except IndexError:
                r = None
            if r == 'end': return out
        # fallthrough
        nxt = self.blocks[b][-1] + 4 if self.blocks[b] else None
        if last is not None and last.m not in ('b', 'ba', 'blr', 'bctr') and nxt in self.blocks: out.append((nxt, st))
        return out
    def step(self, a, i, m, o, st, out):
        g = self.g; setr = self.setr
        if m in ('nop',): return
        if m == 'mflr': setr(st, o[0], g(st, 'lr')); return
        if m == 'mtlr': st.r['lr'] = g(st, o[0]); return
        if m == 'mtctr': st.r['ctr'] = g(st, o[0]); return
        if m == 'mfctr': setr(st, o[0], g(st, 'ctr')); return
        if m == 'li': setr(st, o[0], C(num(o[1]))); return
        if m == 'lis': setr(st, o[0], C(num(o[1]) << 16)); return
        if m in ('mr',): setr(st, o[0], g(st, o[1])); return
        if m in ('addi', 'addic', 'addic.'):
            if o[1] == 'r0': setr(st, o[0], C(num(o[2])))
            else: setr(st, o[0], add_f(g(st, o[1]), C(num(o[2]))))
            return
        if m == 'addis':
            if o[1] == 'r0': setr(st, o[0], C(num(o[2]) << 16))
            else: setr(st, o[0], add_f(g(st, o[1]), C(num(o[2]) << 16)))
            return
        if m == 'subi': setr(st, o[0], add_f(g(st, o[1]), C(-num(o[2])))); return
        if m in ('add', 'add.'): setr(st, o[0], add_f(g(st, o[1]), g(st, o[2]))); return
        if m in ('subf', 'sub', 'subf.'):
            x, y = g(st, o[1]), g(st, o[2])   # subf rD,rA,rB = rB - rA ; capstone 'sub rD,rA,rB' alias = rA - rB
            if m == 'subf': x, y = y, x
            if x[0] == 'sp' and isc(y): setr(st, o[0], ('sp', x[1] - s32(y[1])))
            else: setr(st, o[0], lin_combine(x, y, -1))
            return
        if m in ('ori', 'oris', 'xori', 'xoris', 'andi.', 'andis.', 'andi', 'andis'):
            sh = 16 if m.endswith('is') or m.endswith('is.') else 0; v = num(o[2]) << sh; x = g(st, o[1])
            base = m.rstrip('.').rstrip('is').rstrip('i') if False else None
            nm = 'or' if m.startswith('or') else 'xor' if m.startswith('xor') else 'and'
            if nm == 'xor' and v == 0x80000000 and not isc(x): setr(st, o[0], add_f(x, C(v)))
            elif isc(x): setr(st, o[0], C({'or': x[1] | v, 'xor': x[1] ^ v, 'and': x[1] & v}[nm]))
            elif nm in ('or', 'xor') and v == 0: setr(st, o[0], x)
            else: setr(st, o[0], mkop(nm, x, C(v)))
            return
        if m in ('or', 'and', 'xor', 'andc', 'nor', 'orc', 'nand', 'eqv', 'or.', 'and.', 'xor.', 'andc.'):
            nm = m.rstrip('.'); x, y = g(st, o[1]), g(st, o[2])
            if nm == 'or' and x == y: setr(st, o[0], x); return
            if isc(x) and isc(y) and nm in ('or', 'and', 'xor', 'andc'): setr(st, o[0], C({'or': x[1] | y[1], 'and': x[1] & y[1], 'xor': x[1] ^ y[1], 'andc': x[1] & ~y[1]}[nm])); return
            setr(st, o[0], mkop(nm, x, y)); return
        if m in ('mullw', 'mullw.', 'mulli'):
            x = g(st, o[1]); y = g(st, o[2]) if m != 'mulli' else C(num(o[2]))
            if isc(y): setr(st, o[0], lin_scale(x, y[1]))
            elif isc(x): setr(st, o[0], lin_scale(y, x[1]))
            else: setr(st, o[0], mkop('mullw', x, y))
            return
        if m in ('mulhw', 'mulhwu', 'divw', 'divwu', 'slw', 'srw', 'sraw', 'mullw.', 'subfc', 'subfe', 'addc', 'adde', 'addze', 'subfze', 'subfic'):
            srcs = [g(st, x) if x.startswith('r') else C(num(x)) for x in o[1:]]
            setr(st, o[0], mkop(m.rstrip('.'), *srcs)); return
        if m == 'neg': setr(st, o[0], lin_scale(g(st, o[1]), M32)); return
        if m in ('extsb', 'extsh', 'cntlzw', 'extsb.', 'extsh.'): setr(st, o[0], mkop(m.rstrip('.'), g(st, o[1]))); return
        if m in ('srawi', 'srawi.'): setr(st, o[0], mkop('srawi', g(st, o[1]), C(num(o[2])))); return
        # rotate family (aliases included)
        if m in ('rlwinm', 'rlwinm.', 'slwi', 'srwi', 'clrlwi', 'clrrwi', 'rotlwi', 'extlwi', 'extrwi', 'clrlslwi', 'slwi.', 'srwi.', 'clrlwi.', 'rotlw'):
            x = g(st, o[1]); n = num(o[2]) if len(o) > 2 else 0
            if m in ('rlwinm', 'rlwinm.'): sh, mb, me = n, num(o[3]), num(o[4])
            elif m.startswith('slwi'): sh, mb, me = n, 0, 31 - n
            elif m.startswith('srwi'): sh, mb, me = 32 - n, n, 31
            elif m.startswith('clrlwi'): sh, mb, me = 0, n, 31
            elif m == 'clrrwi': sh, mb, me = 0, 0, 31 - n
            elif m == 'rotlwi': sh, mb, me = n, 0, 31
            elif m == 'extlwi': sh, mb, me = num(o[3]), 0, n - 1
            elif m == 'extrwi': sh, mb, me = num(o[3]) + n, 32 - n, 31
            elif m == 'clrlslwi': sh, mb, me = num(o[3]), num(o[2]) - num(o[3]), 31 - num(o[3])
            else: setr(st, o[0], mkop('rotlw', x, g(st, o[2]))); return
            if isc(x):
                v = x[1]; rot = ((v << sh) | (v >> (32 - sh))) & M32 if sh else v
                mask = 0
                for bit in range(32):
                    if (mb <= me and mb <= bit <= me) or (mb > me and (bit >= mb or bit <= me)): mask |= 1 << (31 - bit)
                setr(st, o[0], C(rot & mask))
            elif x in (TOP, UNDEF): setr(st, o[0], x)
            else: setr(st, o[0], rlw_norm(x, sh, _mask_of(mb, me)))
            return
        if m in ('rlwimi', 'rlwimi.', 'insrwi', 'inslwi'):
            setr(st, o[0], mkop('rlwimi', g(st, o[0]), g(st, o[1]), *[C(num(x)) for x in o[2:]])); return
        # compares: no flow
        if m.startswith(('cmp', 'fcmp', 'cr', 'mcrf', 'mtcrf', 'mfcr', 'mtfsf', 'mtfsb', 'mffs', 'mtfsfi', 'sync', 'isync', 'eieio', 'dcb', 'icb', 'tw', 'lwsync', 'mtmsr')):
            if m in ('mfcr',): setr(st, o[0], UNDEF)
            if m in ('cmpw', 'cmplw', 'cmpwi', 'cmplwi', 'fcmpu', 'fcmpo') and len(o) >= 2:
                try:
                    cr2_ = o[0] if len(o) == 3 else 'cr0'; l_, r_ = o[-2], o[-1]
                    st.cmpf = (m, cr2_, g(st, l_), g(st, r_) if re.match(r'^[rf]\d+$', r_) else C(num(r_)))
                except Exception: st.cmpf = None
            if m in ('cmpwi', 'cmplwi') and len(o) >= 2:
                cr_ = o[0] if len(o) == 3 else 'cr0'; rr_, im_ = o[-2], o[-1]
                try: st.cmp = (cr_, rr_, num(im_) & M32, st.r.get(rr_))
                except Exception: st.cmp = None
            elif m.startswith(('cmp', 'cr', 'mcrf', 'mtcrf')): st.cmp = None
            return
        # ----- loads
        if m in ('lwz', 'lbz', 'lhz', 'lha', 'lwzu', 'lbzu', 'lhzu', 'lhau', 'lfs', 'lfd', 'lfsu', 'lfdu'):
            mo = memop(o[1]); off, ra = mo
            size = 4 if m.startswith(('lwz', 'lfs')) else 2 if m.startswith('lh') else 8 if m.startswith('lfd') else 1
            addr = self.ea(st, off, ra)
            if m.startswith('lf'):
                if addr[0] == 'sp':
                    v = self.eval_fp_load_frame(st, addr, 'd' if size == 8 else 's')
                else:
                    v = self.load_form(st, addr, size, 'f')
                    if v[0] == 'ld': v = ('ld', v[1], v[2], size, 'fp')
                setr(st, o[0], v)
            else:
                v = self.load_form(st, addr, size, 'i')
                if size == 2 and m.startswith('lha'): v = mkop('exts16', v) if v[0] != 'c' else v
                setr(st, o[0], v)
            if m.endswith('u') and ra != 'r0': setr(st, ra, addr)
            return
        if m in ('lwzx', 'lbzx', 'lhzx', 'lhax', 'lfsx', 'lfdx', 'lwarx', 'lwbrx', 'lhbrx', 'lwzux'):
            ra = g(st, o[1]) if o[1] != 'r0' else C(0); addr = add_f(ra, g(st, o[2]))
            size = 4 if m.startswith(('lwz', 'lfs', 'lwa', 'lwb')) else 8 if m.startswith('lfd') else 2 if m.startswith('lh') else 1
            if m.startswith('lf'): setr(st, o[0], ('ld', addr, 0, size, 'fpx'))
            else: setr(st, o[0], self.load_form(st, addr, size, 'i') if isc(addr) else ('ld', addr, 0, size))
            return
        if m in ('lmw',):
            off, ra = memop(o[1]); base = self.ea(st, off, ra); r0 = int(o[0][1:])
            for k in range(r0, 32): setr(st, 'r%d' % k, self.load_form(st, add_f(base, C(4 * (k - r0))), 4, 'i'), fresh=False)
            return
        # ----- stores
        if m in ('stw', 'stb', 'sth', 'stwu', 'stbu', 'sthu', 'stfs', 'stfd', 'stfsu', 'stfdu', 'stmw', 'stwx', 'stbx', 'sthx', 'stfsx', 'stfdx', 'stwux', 'stwcx.', 'stwbrx', 'sthbrx'):
            if m == 'stmw':
                off, ra = memop(o[1]); base = self.ea(st, off, ra); r0 = int(o[0][1:])
                for k in range(r0, 32):
                    if base[0] == 'sp': st.mem[base[1] + 4 * (k - r0)] = ('w', g(st, 'r%d' % k))
                return
            if len(o) > 2:   # indexed
                return
            mo = memop(o[1]); off, ra = mo; addr = self.ea(st, off, ra)
            v = g(st, o[0]); size = 4 if m.startswith(('stw', 'stfs')) else 8 if m.startswith('stfd') else 2 if m.startswith('sth') else 1
            kind = 'fs' if m.startswith('stfs') else 'fd' if m.startswith('stfd') else 'i'
            if m == 'stwu' and ra == 'r1':
                st.r['r1'] = addr; return
            self.store_frame(st, addr, v, size, kind)
            if addr[0] != 'sp' and v not in (TOP, UNDEF) and not contains_top(addr) and not contains_top(v): self.stores[a] = (self.canon_form(addr), size, self.store_val(v, kind))
            if m.endswith('u') and ra != 'r0': st.r[ra] = addr
            if addr[0] == 'sp': st.fresh.add(('mem', addr[1]))
            return
        # ----- floating point
        if m in ('fmr',): setr(st, o[0], g(st, o[1])); return
        if m in ('frsp',):
            v = g(st, o[1]); setr(st, o[0], v if v[0] == 's' else ('s', v) if v not in (TOP, UNDEF) else v); return
        if m in ('fadd', 'fadds', 'fsub', 'fsubs', 'fmul', 'fmuls', 'fdiv', 'fdivs'):
            nm = m.rstrip('s') if m not in ('fsub', 'fsubs') else 'fsub'
            nm = {'fadd': 'fadd', 'fadds': 'fadd', 'fsub': 'fsub', 'fsubs': 'fsub', 'fmul': 'fmul', 'fmuls': 'fmul', 'fdiv': 'fdiv', 'fdivs': 'fdiv'}[m]
            x, y = g(st, o[1]), g(st, o[2])
            if nm == 'fsub' and x[0] == 'dblw' and isc(x[1]) and x[1][1] == 0x43300000 and (y[0] == 'fc' and y[1] == float.hex(4503601774854144.0) or y[0] == 'gld' and y[1] == 8 or y[0] == 'ld' and len(y) > 4 and y[4] in ('fp', 'fpx')):
                lo_ = x[2]
                if lo_[0] == 'lin' and lo_[1] == 0x80000000 and len(lo_[2]) == 1 and lo_[2][0][1] == 1: setr(st, o[0], ('i2f', lo_[2][0][0])); return
                if lo_[0] == 'op' and lo_[1] in ('xor', 'add') and C(0x80000000) in lo_[2:] and len(lo_) == 4: setr(st, o[0], ('i2f', [t for t in lo_[2:] if t != C(0x80000000)][0])); return
                if isc(lo_): setr(st, o[0], ('fc', float(s32(lo_[1] ^ 0x80000000)).hex())); return
            single = m.endswith('s')
            r = mkop(nm, x, y)
            setr(st, o[0], ('s', r) if single and r not in (TOP, UNDEF) else r); return
        if m in ('fmadd', 'fmadds', 'fmsub', 'fmsubs', 'fnmadd', 'fnmadds', 'fnmsub', 'fnmsubs'):
            ops_ = [g(st, x) for x in o[1:]]
            if len(ops_) == 3 and repr(ops_[0]) > repr(ops_[1]): ops_[0], ops_[1] = ops_[1], ops_[0]
            r = mkop(m.rstrip('s'), *ops_)
            setr(st, o[0], ('s', r) if m.endswith('s') and r not in (TOP, UNDEF) else r); return
        if m in ('fneg', 'fabs', 'fnabs', 'fsqrt', 'fsqrts', 'fres', 'frsqrte', 'fsel'):
            setr(st, o[0], mkop(m, *[g(st, x) for x in o[1:]])); return
        if m in ('fctiwz', 'fctiw'): setr(st, o[0], mkop(m, g(st, o[1]))); return
        # ----- branches
        if m in ('blr', 'blr+', 'blr-'):
            if not self.is_ret_cond(i): pass
            return 'end'
        if m in ('b', 'ba'):
            t = self.btarget(i)
            if t is not None and self.lo <= t < self.hi: out.append((t, st)); return 'end'
            if self.is_millicode(t): return 'end'
            self.add_site(a, 'direct', t, st, tail=True); self.leaf_effects(t, st); return 'end'
        if m in ('bctr',):
            if a in self.jt:
                for t in self.jt[a]: out.append((t, st.copy()))
                return 'end'
            self.add_site(a, 'ctr', None, st, tail=True); return 'end'
        if m in ('bl', 'bla', 'bdnzl', 'bcl'):
            t = self.btarget(i)
            if m in ('bdnzl', 'bcl') or t == a + 4:
                st.r['lr'] = C(a + 4); return
            if self.is_millicode(t): st.r['lr'] = C(a + 4); return
            self.add_site(a, 'direct', t, st, tail=False); self.leaf_effects(t, st)
            c_ = self.last_site.callee if self.last_site else None
            if c_ and c_[0] == 'fn' and re.sub(r'^_+', '', c_[1]) in NORETURN: return 'end'
            self.after_call(st, a); return
        if m in ('bctrl', 'bctrl+', 'bctrl-'):
            self.add_site(a, 'ctr', None, st, tail=False); self.after_call(st, a); return
        if m == 'blrl': self.add_site(a, 'lr', None, st, tail=False); self.after_call(st, a); return
        if m.startswith('b'):   # conditional
            t = self.btarget(i)
            try: self.brc[a] = (m, o, st.cmpf, st.r.get('ctr'), t, a + 4)
            except Exception: pass
            if m.endswith('lr') or m in ('bnelr', 'beqlr', 'bltlr', 'bgtlr', 'blelr', 'bgelr') or 'lr' in m: return
            if m.endswith('ctr') or 'ctr' in m: return
            cm_ = getattr(st, 'cmp', None)
            if m in ('beq', 'bne', 'beq+', 'bne+', 'beq-', 'bne-') and cm_ and len(o) <= 2 and (o[0] if len(o) == 2 else 'cr0') == cm_[0]:
                eq_ = m.startswith('beq')
                def refine(s2):
                    if s2.r.get(cm_[1]) == cm_[3] and cm_[3] not in (TOP, UNDEF) and not isc(cm_[3]): s2.r[cm_[1]] = C(cm_[2])
                if t is not None and self.lo <= t < self.hi:
                    s2 = st.copy()
                    if eq_: refine(s2)
                    out.append((t, s2))
                if not eq_: refine(st)
                return
            if t is not None and self.lo <= t < self.hi: out.append((t, st.copy()))
            elif t is not None: pass
            return
        # unknown mnemonic: dest = first operand if register
        if o and re.match(r'^[rf]\d+$', o[0]) and not m.startswith(('st',)):
            srcs = []
            for x in o[1:]:
                if re.match(r'^[rf]\d+$', x): srcs.append(g(st, x))
                else:
                    n_ = num(x); srcs.append(C(n_) if n_ is not None else ('t', x))
            setr(st, o[0], mkop(m, *srcs))
    def is_ret_cond(self, i): return False
    def after_call(self, st, a):
        st.r['lr'] = C(a + 4)
        sg = self.sites[a].sig
        for r in VOLG: st.r[r] = UNDEF
        for r in VOLF: st.r[r] = UNDEF
        st.r['r3'] = ('res', self.sites[a].callee, sg, 0); st.r['r4'] = ('res', self.sites[a].callee, sg, 1)
        st.r['f1'] = ('fres', self.sites[a].callee, sg)
        for k_, r_ in enumerate(ARGR):
            v_ = self.sites[a].regs.get(r_)
            if isinstance(v_, tuple) and v_ and v_[0] == 'sp' and r_ in self.sites[a].fresh | set(['r3']):
                cn_ = self.sites[a].callee
                st.mem[v_[1]] = ('w', ('out', cn_[1] if cn_[0] == 'fn' else 'ind', k_, 0)); st.mem[v_[1] + 4] = ('w', ('out', cn_[1] if cn_[0] == 'fn' else 'ind', k_, 4))
        st.r['ctr'] = UNDEF
        st.fresh = set(); st.fresh.add('r3')
        st.mem = {k: v for k, v in st.mem.items()}   # frame cells survive (callee-owned outgoing area is dead; harmless)
    def canon_form(self, v):
        if not isinstance(v, tuple) or not v: return v
        if v[0] == 'c':
            a = v[1]; img = self.img
            if a >= 0x1000 and a != 0:
                for sec in img.m.secs:
                    if sec['addr'] <= a < sec['addr'] + sec['size']:
                        if a < 0x10000 and not (sec['name'] == '__cstring' or sec['name'].startswith('__literal')): continue
                        if sec['name'] in ('__cstring', '__text'):
                            if sec['name'] == '__text':
                                if a not in img.addr2name: return v   # only exact function entries count as function addresses; other values are numbers
                                return ('fnaddr', canon(img.addr2name.get(a, 'text')))
                            raw = img.read(a, 80)
                            if raw: return ('str', raw.split(b'\0')[0])
                        if sec['name'].startswith('__literal'):
                            raw = img.read(a, 8 if sec['name'].endswith('8') else 4)
                            if raw: return ('lit', raw.hex())
                        if sec['name'] in ('__const', '__data', '__bss', '__common', '__nl_symbol_ptr', '__la_symbol_ptr', '__const_coal', '__data_coal'): return ('gaddr', a)
            if a >= 0x10000000 and any(g_['name'] == '__TEXT' and g_['vmaddr'] == a for g_ in img.m.segs): return ('gaddr', a)   # the image's own mach header
            return v
        return tuple(self.canon_form(x) if isinstance(x, tuple) else x for x in v)
    def add_site(self, a, kind, t, st, tail):
        callee = self.callee_of('direct' if kind == 'direct' else 'ctr', t, st) if kind != 'lr' else ('indirect', 'lr')
        sp = st.r.get('r1', UNDEF)
        site = Site(a, callee, tail); site.leaf = None; self.last_site = site
        site.names = {fmt(callee)}
        if kind == 'direct' and t is not None:
            tt = self.thunk(t)
            if tt != t: site.names.add(fmt(self.res(tt)))
        for r in ARGR + ARGF: site.regs[r] = self.canon_form(st.r.get(r, UNDEF))
        sd = sp[1] if sp[0] == 'sp' else None
        for off in STACK_ARGS:
            if sd is not None: site.regs['s%02x' % off] = self.canon_form(st.mem.get(sd + off, UNDEF))
        site.fresh = set(st.fresh); site.nparams = self.nparams
        if sd is not None:
            for off in STACK_ARGS:
                if ('mem', sd + off) in st.fresh: site.fresh.add('s%02x' % off)
        # hash of live args (fresh or own parameter pass-through)
        live = []
        for r in ARGR + ARGF:
            v = site.regs[r]
            if r in site.fresh or v in (('arg', ARGR.index(r)) if r in ARGR else ('farg', ARGF.index(r)),):
                if v not in (UNDEF, TOP): live.append((r, v))
        site.sig = hash(repr(live)) & 0xfffffff
        # only replace on re-visit (loops): keep the last visit
        self.sites[a] = site

# --------------------------------------------------------------------------------------------- equality / printing
def fmt(v):
    if isinstance(v, tuple):
        if v == UNDEF: return 'undef'
        if v == TOP: return 'TOP'
        if v[0] == 'c': return '%#x' % v[1] if v[1] > 9 else str(v[1])
        return '(' + ' '.join(fmt(x) for x in v) + ')'
    return str(v)
def weak_global(v): return isinstance(v, tuple) and v and v[0] in ('gaddr',)
def contains_top(v):
    if v == TOP: return True
    return isinstance(v, tuple) and any(contains_top(x) for x in v if isinstance(x, tuple))
def strip_ext(v):
    while isinstance(v, tuple) and v:
        if v[0] == 'op' and v[1] in ('extsb', 'extsh'): v = v[2]; continue
        if v[0] == 'op' and v[1] == 'rlw' and len(v) == 6 and v[3] == ('c', 0) and v[5] == ('c', 31) and v[4][1] >= 16: v = v[2]; continue
        if v[0] == 'op' and v[1] == 'and' and len(v) == 4 and (isc(v[3]) and v[3][1] in (0xff, 0xffff) or isc(v[2]) and v[2][1] in (0xff, 0xffff)): v = v[2] if isc(v[3]) else v[3]; continue
        break
    return v
def veq(a, b):
    if a == b: return True
    if isinstance(a, tuple) and isinstance(b, tuple) and a and b:
        if a[0] in ('imp', 'gld', 'gaddr') and b[0] in ('imp', 'gld', 'gaddr'): return True
        if a[0] == 'lin' and b[0] == 'lin' and a[1] == b[1] and len(a[2]) == len(b[2]):
            return all(x[1] == y[1] and veq(x[0], y[0]) for x, y in zip(a[2], b[2]))
        sa, sb = strip_ext(a), strip_ext(b)
        if (sa is not a or sb is not b) and veq(sa, sb): return True
    if isinstance(a, tuple) and isinstance(b, tuple) and a and b and a[0] == b[0] == 'phi': return veq(a[1], b[1])
    if isinstance(a, tuple) and isinstance(b, tuple) and a and b and a[0] == b[0] == 'sel' and len(a[1]) == len(b[1]):
        left = list(b[1])
        for x in a[1]:
            for j, y in enumerate(left):
                if veq(x, y): left.pop(j); break
            else: return False
        return True
    if isinstance(a, tuple) and isinstance(b, tuple) and a and b and a[0] == b[0] == 'sp': return True
    if isinstance(a, tuple) and isinstance(b, tuple) and a and b and a[0] == b[0] == 'gld': return True
    if isinstance(a, tuple) and isinstance(b, tuple):
        if weak_global(a) and weak_global(b): return True
        # unnamed global address in one image vs named symbol in the other
        if len(a) == len(b) and a and b and a[0] == b[0]:
            if a[0] == 'fres': return veq(a[1], b[1])
            if a[0] == 'out': return a[1:] == b[1:]
            if a[0] == 'fldunk': return True
            if a[0] == 'res': return veq(a[1], b[1]) and a[3:] == b[3:] and True   # args-hash deliberately ignored here (compared at the site that produced it)
            if a[0] in ('ld', 'op', 'i2f', 's', 'dblw', 'hi', 'lo', 'f32bits', 'w', 'bits2f', 'h'): return all(veq(x, y) for x, y in zip(a, b))
            if a[0] == 'imp': return a[1] == b[1]
    return False
ROWHOOK = None
ROWSET = None
PHIUSED = (set(), set())
PHIWEAK = []
def phis_in(v, acc):
    if isinstance(v, tuple) and v:
        if v[0] == 'phi': acc.add(v[1])
        for x in v:
            if isinstance(x, tuple): phis_in(x, acc)
        for x in (v[1] if v[0] == 'sel' else ()): phis_in(x, acc)
        if v[0] == 'lin':
            for t in v[2]: phis_in(t[0], acc)
def phi_update_check(Sa, Ha, ps, ph):
    """rev 9: for every loop phi used in a compared argument form of either image, the (init-matched) update forms must match as sets under veq.  Returns (n_phi, list of mismatches)."""
    used_s, used_h = PHIUSED
    bad = []; n = 0; weak = PHIWEAK; del weak[:]
    for side, used, mine, other in (('stock', used_s, ps, ph), ('head', used_h, ph, ps)):
        for init in used:
            n += 1; mine_u = frozenset().union(*[u for i2, u in mine.items() if veq(init, i2)]); cand = [frozenset().union(*[u for i2, u in other.items() if veq(init, i2)])]
            ok = False
            for u in cand:
                left = list(u); fine = True
                for x in mine_u:
                    for j, y in enumerate(left):
                        if veq(x, y): left.pop(j); break
                    else: fine = False; break
                if fine and not left: ok = True; break
            if not ok and (not mine_u or not cand[0]): weak.append((side, fmt(init))); continue      # one side never recorded a back-edge update for this phi (the head peeled/rotated the loop): init matches, updates NOT verified
            if not ok: bad.append((side, fmt(init), '{' + ' ; '.join(sorted(fmt(x) for x in mine_u)) + '}'))
    return n, bad
def tops(*vs): return any(contains_top(v) for v in vs)
def approx(v):
    if isinstance(v, tuple) and v:
        if v[0] in ('phi', 'sel'): return True
        return any(approx(x) for x in v if isinstance(x, tuple))
    return False

def compare_sites(S, Hs):
    """returns list of (kind, reg, stock_form, head_form)"""
    diffs = []
    def live(Sx, r):
        v = Sx.regs.get(r, UNDEF)
        return r in Sx.fresh or (r in ARGR and ARGR.index(r) < Sx.nparams and v == ('arg', ARGR.index(r))) or (r in ARGF and v == ('farg', ARGF.index(r)) and False)
    def chain(Sx, names):
        out = set()
        for r in names:
            if live(Sx, r) or Sx.regs.get(r, UNDEF) == TOP and r in Sx.fresh: out.add(r)
            else: break
        return out
    ar = callee_arity(S.callee) or callee_arity(Hs.callee)
    if ar is not None:
        regs = set(ARGR[:min(ar[0], 8)]) | set(ARGF[:min(ar[1], 13)]) | set(ar[2] if len(ar) > 2 else [])
        if len(ar) > 3 and ar[3] is not None: regs = set(ar[3])
        if ar[0] > 8: regs |= set('s%02x' % o for o in STACK_ARGS)
    elif S.callee[0] == 'fn' and Hs.callee[0] == 'fn' and (S.callee[1] in VARARGS or Hs.callee[1] in VARARGS or re.match(r'^_*ZN\d.*(?:PKc|S\d_|[ilcdfj])z$', S.callee[1])):
        regs = set(); fi = None
        for k_, r_ in enumerate(ARGR[:6]):
            for Sx in (S, Hs):
                v_ = Sx.regs.get(r_)
                if isinstance(v_, tuple) and v_ and v_[0] == 'str': fi = k_
            if fi is not None: break
        if fi is None: regs = set(ARGR[:6])
        else:
            fs_ = [Sx.regs[ARGR[fi]][1] for Sx in (S, Hs) if isinstance(Sx.regs.get(ARGR[fi]), tuple) and Sx.regs[ARGR[fi]][0] == 'str']
            nconv = max(len(re.findall(rb'%(?!%)[-+ #0-9.*lhqLzjt]*[diouxXeEfFgGcspn]', f_)) for f_ in fs_)
            regs = set(ARGR[:min(fi + 1 + nconv, 8)])
    elif S.callee[0] == 'indirect' or Hs.callee[0] == 'indirect':
        regs = set()   # dispatch pointer: the contiguous run from r3 / f1 written for the call on BOTH sides (an isolated r10/f11 write is shadow/scratch)
        for names in (ARGR, ARGF):
            for r in names:
                if r in S.fresh and r in Hs.fresh: regs.add(r)
                else: break
    else:
        regs = chain(S, ARGR) | chain(Hs, ARGR) | chain(S, ARGF) | chain(Hs, ARGF)
        if S.callee[0] == 'fn' and S.callee[1] not in ARITY and Hs.callee[0] == 'fn': regs = {r for r in regs if r not in ARGR[6:]}   # unknown import: r3..r8 only
    for r in ARGR + ARGF + ['s%02x' % o for o in STACK_ARGS]:
        if r not in regs: continue
        sa, sb = S.regs.get(r, UNDEF), Hs.regs.get(r, UNDEF)
        if tops(sa, sb): diffs.append(('UNRESOLVED', r, sa, sb)); continue
        if sa == UNDEF and sb == UNDEF: continue
        phis_in(sa, PHIUSED[0]); phis_in(sb, PHIUSED[1])
        if veq(sa, sb): continue
        if (sa == UNDEF and (sb == ('arg', ARGR.index(r)) if r in ARGR else sb == ('farg', ARGF.index(r)) if r in ARGF else False)) or (sb == UNDEF and (sa == ('arg', ARGR.index(r)) if r in ARGR else sa == ('farg', ARGF.index(r)) if r in ARGF else False)): continue
        if sa == UNDEF or sb == UNDEF: diffs.append(('EXTRA', r, sa, sb)); continue
        if approx(sa) or approx(sb): diffs.append(('UNRESOLVED', r, sa, sb)); continue      # rev 9: a merge-derived (phi/sel) form that does not match is not a proven difference
        cls = 'FPCLASS' if (r.startswith('f') or fp_flavour(sa) != fp_flavour(sb)) else 'VALUE'
        diffs.append((cls, r, sa, sb))
    return diffs
def fp_flavour(v):
    if isinstance(v, tuple) and v:
        if v[0] in ('f32bits',): return 'f32bits'
        if v[0] in ('hi', 'lo'): return 'f64word'
    return 'x'

ARITY = {}
VARARGS = set()
LIBC = {'malloc': 1, 'free': 1, 'calloc': 2, 'realloc': 2, 'memcpy': 3, 'memmove': 3, 'memset': 3, 'memcmp': 3, 'strlen': 1, 'strcpy': 2, 'strncpy': 3, 'strcmp': 2, 'strncmp': 3,
        'strcat': 2, 'strchr': 2, 'strstr': 2, 'strdup': 1, 'bzero': 2, 'bcopy': 3, 'abort': 0, 'exit': 1, 'atoi': 1, 'fflush': 1, 'fclose': 1, 'fopen': 2, 'fputs': 2, 'puts': 1,
        'floor': 0, 'ceil': 0, 'pow': 0, 'sqrt': 0, 'getenv': 1, 'atexit': 1, 'strtol': 3, 'strtod': 2, 'qsort': 4, 'free_internal': 1}
for _n in ('sqrt', 'log2', 'exp2', 'log', 'exp', 'sin', 'cos', 'tan', 'atan', 'asin', 'acos', 'fabs', 'floor', 'ceil', 'fmod', 'log10', 'sqrtf', 'sinf', 'cosf', 'exp2f', 'log2f'): LIBC[_n] = 0
for _n in ('pow', 'atan2', 'fmod'): LIBC[_n] = 0
LIBM1 = ('sqrt', 'log2', 'exp2', 'log', 'exp', 'sin', 'cos', 'tan', 'atan', 'asin', 'acos', 'fabs', 'floor', 'ceil', 'round', 'rint', 'trunc', 'log10', 'log1p', 'expm1', 'sinh', 'cosh', 'tanh', 'cbrt', 'nearbyint', 'lround', 'sqrtf', 'sinf', 'cosf', 'exp2f', 'log2f', 'floorf', 'ceilf', 'fabsf', 'powf')
LIBM2 = ('pow', 'atan2', 'fmod', 'hypot', 'copysign', 'fmin', 'fmax', 'remainder')
LIBM_PTR = {'frexp': (['r5'], 1), 'modf': (['r5'], 1), 'ldexp': (['r5'], 1), 'scalbn': (['r5'], 1), 'remquo': (['r7'], 2)}
IMPORT_ARITY = {'io_connect_method_scalarI_scalarO': 6, 'io_connect_method_scalarI_structureO': 6, 'io_connect_method_scalarI_structureI': 6, 'io_connect_method_structureI_structureO': 6,
    'IOConnectMapMemory': 6, 'IOConnectUnmapMemory': 4, 'IOConnectCallMethod': 8, 'IOConnectMethodScalarIScalarO': 6, 'IOConnectMethodScalarIStructureO': 6, 'IOConnectMethodScalarIStructureI': 6,
    'IOConnectMethodStructureIStructureO': 7, 'IOServiceOpen': 4, 'IOServiceClose': 1, 'IOObjectRelease': 1, 'IOServiceGetMatchingService': 2, 'IOServiceMatching': 1, 'IOServiceGetMatchingServices': 3,
    'IORegistryEntryCreateCFProperties': 4, 'IORegistryEntryGetParentEntry': 3, 'IOConnectSetCFProperties': 2, 'IOConnectAddClient': 2, 'IOMasterPort': 2, 'IORegistryEntryGetName': 2,
    'strlcpy': 3, 'strlcat': 3, 'memmove': 3, 'memcpy': 3, 'memset': 3, 'memcmp': 3, 'bcopy': 3, 'bzero': 2, 'mach_task_self': 0, 'mach_absolute_time': 0, 'vm_allocate': 4, 'vm_deallocate': 3,
    'vm_protect': 5, 'mach_port_deallocate': 2, 'mach_error_string': 1, 'getpid': 0, 'usleep': 1, 'sleep': 1, 'gettimeofday': 2, 'time': 1, 'getenv': 1, 'setenv': 3, 'strtol': 3, 'strtoul': 3,
    'sprintf': 2, 'snprintf': 3, 'printf': 1, 'fprintf': 2, 'vsnprintf': 4, 'sscanf': 2, 'open': 2, 'close': 1, 'read': 3, 'write': 3, 'ioctl': 3, 'mmap': 6, 'munmap': 2, 'dlopen': 2, 'dlsym': 2,
    'pthread_mutex_lock': 1, 'pthread_mutex_unlock': 1, 'pthread_mutex_init': 2, 'pthread_self': 0, 'OSAtomicAdd32': 2, 'OSAtomicCompareAndSwap32': 3, 'OSSpinLockLock': 1, 'OSSpinLockUnlock': 1,
    'strncmp': 3, 'strncpy': 3, 'strncat': 3, 'strcmp': 2, 'strcpy': 2, 'strlen': 1, 'strcat': 2, 'strchr': 2, 'strrchr': 2, 'strstr': 2, 'atoi': 1, 'atof': 1, 'qsort': 4, 'bsearch': 5}
def callee_arity(c):
    if c[0] != 'fn': return None
    n = c[1]
    if n in LIBM_PTR: return (0, LIBM_PTR[n][1], LIBM_PTR[n][0])
    if n in LIBM1: return (0, 1, [])
    if n in LIBM2: return (0, 2, [])
    if n in ARITY: return ARITY[n]
    if n in IMPORT_ARITY: return (IMPORT_ARITY[n], 0)
    if n in LIBC: return (LIBC[n], 2 if n in ('pow', 'atan2', 'fmod') else 1 if n in ('sqrt', 'log2', 'exp2', 'log', 'exp', 'sin', 'cos', 'tan', 'atan', 'asin', 'acos', 'fabs', 'floor', 'ceil', 'log10', 'sqrtf', 'sinf', 'cosf', 'exp2f', 'log2f') else 0)
    return None
def callee_key(c):
    return fmt(c) if c[0] != 'indirect' else 'indirect'

def why(site, r, v):
    if not contains_top(v): return ''
    bl = site.topwhy.get(r) if hasattr(site, 'topwhy') else None
    return ' [TOP at join %s]' % ','.join('%x' % b for b in (bl or [])[:3]) if bl else ' [TOP: joined values differ]'
def nn_n(n): return re.sub(r'([CD])[124](E|I)', r'\1X\2', re.sub(r'_(?:[0-9a-f]{8}|[0-9a-f]{5,6})\)?$', '', n))
NORETURN = {'abort', 'exit', '_exit', 'ZSt9terminatev', 'terminate', 'ZSt17__throw_bad_allocv', 'cxa_pure_virtual', 'assert_rtn', 'assert', 'cxa_throw', 'Unwind_Resume', 'Unwind_RaiseException'}
ABSORBED = []
ABSDONE = set()
SKIPIDS = set()
LEAFLOG = []
def leaf_absorbed(site, other_stores, other_sites):
    """unmatched call to a small in-image function whose store effects and own calls all appear on the other side (inlined there)"""
    lf = getattr(site, 'leaf', None)
    if other_stores is None or lf is None: return False
    stores, subs = lf
    pool = list(other_stores.values())
    for x in stores:
        for k_, y in enumerate(pool):
            if x[1] == y[1] and veq(x[0], y[0]) and veq(x[2], y[2]): pool.pop(k_); break
        else: return False
    for sb in subs:
        ok = False
        for o in other_sites:
            if callee_key(o.callee) == callee_key(sb.callee) and not any(d[0] in ('VALUE', 'FPCLASS') for d in compare_sites(sb, o)): ok = True; SKIPIDS.add(id(o)); break
        if not ok: return False
    ABSORBED.append((fmt(site.callee), len(stores), len(subs)))
    return True
def pair_function(Sa, Ha, Sst=None, Hst=None):
    del ABSORBED[:]; SKIPIDS.clear(); ABSDONE.clear(); PHIUSED[0].clear(); PHIUSED[1].clear()
    """Sa/Ha: list of Site. returns verdict, detail list"""
    det = []
    bycal_s = collections.defaultdict(list); bycal_h = collections.defaultdict(list)
    for s in Sa: bycal_s[callee_key(s.callee)].append(s)
    for s in Ha: bycal_h[callee_key(s.callee)].append(s)
    unres = False; verdict = 'SAME-FLOW'
    for s_ in Sa:
        if getattr(s_, 'leaf', None) is not None and callee_key(s_.callee) not in bycal_h and leaf_absorbed(s_, Hst, Ha): ABSDONE.add(id(s_))
    for h_ in Ha:
        if getattr(h_, 'leaf', None) is not None and callee_key(h_.callee) not in bycal_s and leaf_absorbed(h_, Sst, Sa): ABSDONE.add(id(h_))
    for k in sorted(set(bycal_s) | set(bycal_h)):
        a = sorted(bycal_s.get(k, []), key=lambda s: s.addr); b = sorted(bycal_h.get(k, []), key=lambda s: s.addr)
        if k.startswith('(unk') or k == 'indirect' or k.startswith('(indirect'):
            # unknown callee identity: pair by order, compare args anyway but never DIFFERENT on count
            pass
        # greedy pairing by fewest diffs
        used = set(); pairs = []
        for s in a:
            best = None
            for j, h in enumerate(b):
                if j in used: continue
                d = compare_sites(s, h); sc = (sum(1 for x in d if x[0] in ('VALUE', 'FPCLASS')), len(d))
                if best is None or sc < best[0]: best = (sc, j, d)
            if best is not None: used.add(best[1]); pairs.append((s, b[best[1]], best[2]))
            elif id(s) in ABSDONE: pass
            else: det.append(('COUNT', '%x' % s.addr, k, 'stock-only site', '')); verdict = 'DIFFERENT'
        for j, h in enumerate(b):
            if j in used or id(h) in SKIPIDS or id(h) in ABSDONE: continue
            det.append(('COUNT', '%x' % h.addr, k, '', 'head-only site')); verdict = 'DIFFERENT'
        for s, h, d in pairs:
            for kind, r, x, y in d:
                if kind == 'UNRESOLVED': unres = True; det.append((kind, '%x/%x %s' % (s.addr, h.addr, k), kind + ':' + r, fmt(x), fmt(y)))
                elif kind == 'EXTRA': det.append((kind, '%x/%x %s' % (s.addr, h.addr, k), kind + ':' + r, fmt(x), fmt(y)))
                else: verdict = 'DIFFERENT'; det.append((kind, '%x/%x %s' % (s.addr, h.addr, k), kind + ':' + r, fmt(x), fmt(y)))
    if False and Sst is not None and Hst is not None and not any(d[0] == 'COUNT' for d in det):
        a_ = list(Sst.values()); b_ = list(Hst.values()); left = list(b_); miss = []
        for x in a_:
            for k_, y in enumerate(left):
                if x[1] == y[1] and veq(x[0], y[0]) and veq(x[2], y[2]): left.pop(k_); break
            else: miss.append(x)
        if miss or left:
            verdict = 'DIFFERENT'
            for x in miss[:3]: det.append(('STORE', 'stock-store', 'STORE', fmt(x), ''))
            for y in left[:3]: det.append(('STORE', 'head-store', 'STORE', '', fmt(y)))
    if verdict == 'SAME-FLOW' and any(d[0] == 'EXTRA' for d in det): verdict = 'DIFFERENT-EXTRA'
    if verdict == 'SAME-FLOW' and unres: verdict = 'UNRESOLVED'
    return verdict, det

# --------------------------------------------------------------------------------------------- driver
TRUEEXT_LOG = []; DECBAD = []; DECDATA = []

HEADSTART_LOG = []
def head_start(H, ha):
    """rev14: a head symbol (sbs / pairing address) can sit INSIDE the prologue (after `mflr`/`stmw`/`mr rN,r3`/`bcl 20,31,.+4`), so the analysis started with the argument registers already clobbered.
    Walk back to the previous function boundary (blr / b / bctr, then nop padding); accept only when the region before the symbol looks like a prologue (mflr, stmw, stwu r1, mfcr, bcl) and is at most 0x40 bytes."""
    TERM = (0x4e800020, 0x4e800420)
    def is_term(w): return w in TERM or (w >> 26) == 18 and not (w & 1)      # blr, bctr, b/ba (no link)
    a = ha - 4; lim = ha - 0x44
    while a >= lim:
        w = H.read(a, 4)
        if not w: return ha
        w = int.from_bytes(w, 'big')
        if is_term(w):
            st = a + 4
            while st < ha and int.from_bytes(H.read(st, 4), 'big') == 0x60000000: st += 4
            if st >= ha: return ha
            reg = [int.from_bytes(H.read(x, 4), 'big') for x in range(st, ha, 4)]
            if any(x == 0x7c0802a6 or x == 0x7c000026 or (x >> 26) == 47 or (x >> 16) == 0x9421 or x == 0x429f0005 for x in reg): return st      # mflr / mfcr / stmw / stwu r1 / bcl 20,31,.+4
            return ha
        a -= 4
    return ha
class DecodeCount(Exception): pass
def main():
    a = sys.argv[1:]
    head_override = a[a.index('--head-glprog') + 1] if '--head-glprog' in a else None
    only = a[a.index('--only') + 1] if '--only' in a else None
    one = a[a.index('--name') + 1] if '--name' in a else None
    outp = a[a.index('--out') + 1] if '--out' in a else None
    verbose = '--verbose' in a
    allrows = '--all' in a
    TRUEEXT = {}                      # --true-extent extent_all.tsv: TRUNCATED/OVERLAP rows are analysed over the code actually reachable from the entry (branches + jump-table arms), not the ledger size
    if '--true-extent' in a:
        sys.path.insert(0, os.path.expanduser('~/g5logs/proof_ledger/wt/Tools/userspace'))
        import proof_cov
        _sw0 = proof_cov.switch_targets      # extent walk: also follow constant-index PIC jumps (one live arm)
        def _sw1(w, st, pc):
            r = _sw0(w, st, pc)
            if r is not None: return r
            t = const_switch(w, st, pc)
            return [t] if t is not None else None
        proof_cov.switch_targets = _sw1
        for l_ in open(a[a.index('--true-extent') + 1]):
            q_ = l_.rstrip('\n').split('\t')
            if len(q_) >= 6 and not q_[0].startswith('#') and q_[5] in ('TRUNCATED', 'OVERLAP'):
                try: TRUEEXT[(q_[0], int(q_[1], 16))] = (q_[5], int(q_[3]), int(q_[4]))
                except ValueError: pass
    pairmap = {}
    if '--pairmap' in a:
        for l_ in open(a[a.index('--pairmap') + 1]):
            q_ = l_.rstrip('\n').split('\t')
            if len(q_) >= 4 and q_[2] in ('alias', 'sig'): pairmap[(q_[0], q_[1])] = q_[3]
    rows = [l.rstrip('\n').split('\t') for l in open(LEDGER)][1:]
    aliases = load_aliases()
    out = []; tally = collections.Counter()
    for corp, (sf, hf) in CORP.items():
        if only and corp != only: continue
        if corp == 'libGLProgrammability' and head_override: hf = head_override
        # ledger names for the stock image: every ledger row of the corpus (any state) maps stock addr -> name
        lnames = {}
        for r in rows:
            if r[0] == corp:
                try: lnames[int(r[2], 16)] = canon(r[1])
                except Exception: pass
        S = Img(IMG + sf, True, lnames); H = Img(IMG + hf, False)
        hidx = build_head_index(H)
        ARITY.clear()
        for nm_, ha_ in hidx.items():
            try:
                end_ = H.fn_extent(ha_, 0x400); an_ = Analyzer(H, lambda t: ('fn', 'x'))
                ins_ = decode(H, ha_, min(end_, ha_ + 0x2000)); 
                if not ins_: continue
                sk_, jt_ = find_tables(ins_, ha_, end_, H)
                ad_ = [x for x in sorted(ins_) if x not in sk_]
                an_.varargs = False; ng_ = an_.scan_params(ins_, ad_)
                if not an_.varargs:
                    leaf_ = an_.leafy and not any(ins_[a].m in ('b', 'ba', 'bctr') and not (ha_ <= (an_.btarget(ins_[a]) or 0) < end_) for a in ad_ if ins_[a].m in ('b', 'ba', 'bctr'))
                    ARITY[nm_] = (ng_, an_.nparams_f, [], an_.pset if leaf_ else None)
                else: VARARGS.add(nm_)
            except Exception: pass
        def sres(t, S=S):
            if t is None: return ('unknown', 'none')
            if t in S.imp_stub: return ('fn', canon(S.imp_stub[t]))
            n = S.addr2name.get(t)
            if n: return ('fn', canon(n))
            return ('unk', 'stock@%x' % t)
        def hres(t, H=H):
            if t is None: return ('unknown', 'none')
            if t in H.imp_stub: return ('fn', canon(H.imp_stub[t]))
            n = H.addr2name.get(t)
            if n: return ('fn', canon(n))
            return ('unk', 'head@%x' % t)
        def alias_fn(n): return canon(aliases.get(n, n))
        for r in rows:
            if r[0] != corp or (r[5] not in CLOSED and not one and not allrows): continue
            if one and r[1] != one: continue
            if ROWSET is not None and (r[0], r[1]) not in ROWSET: continue
            name = r[1]
            try: sa = int(r[2], 16); size = int(r[3])
            except Exception: tally[(corp, 'ERROR')] += 1; out.append((corp, name, 'ERROR', 'bad ledger address', '', '', '', r[5])); continue
            ha = None
            for n in (name, '_' + name, '__' + name, aliases.get(name, '')):
                if n and canon(n) in hidx: ha = hidx[canon(n)]; break
            if ha is None and (corp, name) in pairmap and pairmap[(corp, name)] in H.fsyms: ha = H.fsyms[pairmap[(corp, name)]]
            if ha is not None:
                ha0_ = ha; ha = head_start(H, ha)
                if ha != ha0_: HEADSTART_LOG.append((corp, name, '%x' % ha0_, '%x' % ha))
            if ha is None:
                tally[(corp, 'UNPAIRED')] += 1; out.append((corp, name, 'UNPAIRED', '', '', '', '', r[5])); continue
            try:
                tsize = size
                if (corp, sa) in TRUEEXT:
                    cls_, lsz_, gap_ = TRUEEXT[(corp, sa)]; win_ = max(lsz_, gap_, 0x400) // 4 * 4      # rev14: the gap to the next ledger row is not the end of the function (TParseContext::error is 496 B, gap 128)
                    raw_ = S.read(sa, win_)
                    if raw_:
                        words_ = list(struct.unpack('>%dI' % (len(raw_) // 4), raw_[:len(raw_) // 4 * 4]))
                        seen_ = proof_cov.cfg(words_, sa, want_seen=True)[2]
                        if seen_: tsize = max(seen_) + 4 - sa if cls_ == 'OVERLAP' else max(size, max(seen_) + 4 - sa)
                        if tsize != size: TRUEEXT_LOG.append((corp, name, cls_, size, tsize))
                if os.environ.get('CF_DEBUG') == name: sys.stderr.write('DEBUG %s sa=%x tsize=%x ha=%x\n' % (name, sa, tsize, ha))
                AS_ = Analyzer(S, sres); Sa = AS_.run(sa, sa + tsize)
                hend = H.fn_extent(ha, tsize * 3);
                hhi_ = min(hend, ha + max(tsize * 6, 0x200))
                AH_ = Analyzer(H, hres); Ha = AH_.run(ha, hhi_)
                for tag_, an_x, win_ in (('stock', AS_, tsize), ('head', AH_, hhi_ - ha)):
                    ni_, ns_, nw_ = an_x.dec
                    if ni_ + ns_ != win_ // 4:
                        DECBAD.append((corp, name, tag_, ni_, ns_, win_ // 4))
                        raise DecodeCount('%s decoded %d ins + %d data words != %d words' % (tag_, ni_, ns_, win_ // 4))
                    DECDATA.append((corp, name, tag_, ni_, ns_, win_ // 4))
            except DecodeCount as e:
                tally[(corp, 'REFUSED:decode-count')] += 1; out.append((corp, name, 'REFUSED:decode-count', str(e)[:80], '', '', '', r[5])); continue
            except Exception as e:
                tally[(corp, 'ERROR')] += 1; out.append((corp, name, 'ERROR', repr(e)[:80], '', '', '', r[5])); continue
            # canonical callee names: map aliases both ways
            for site in Sa + Ha:
                c = site.callee
                if c[0] == 'fn': site.callee = ('fn', re.sub(r'_(?:[0-9a-f]{8}|[0-9a-f]{5,6})$', '', c[1]).replace('$LDBLStub', ''))
            for h_ in Ha:
                if h_.callee[0] != 'fn': continue
                for s_ in Sa:
                    if s_.callee[0] == 'fn' and s_.callee != h_.callee and {nn_n(x) for x in s_.names} & {nn_n(x) for x in h_.names}: h_.callee = s_.callee; break
            if ROWHOOK is not None: ROWHOOK(corp, name, S, H, AS_, AH_, Sa, Ha, sres, hres)
            if os.environ.get('CF_DEBUG') == name:
                for x_ in Sa + Ha: sys.stderr.write('SITE %x %s r4=%s\n' % (x_.addr, x_.callee, x_.regs.get('r4')))
            v, det = pair_function(Sa, Ha, AS_.stores, AH_.stores)
            nphi, badphi = phi_update_check(Sa, Ha, AS_.phiu, AH_.phiu) if v in ('SAME-FLOW',) else (0, [])
            if badphi: v = 'UNRESOLVED'; det = det + [('UNRESOLVED', 'phi', 'UNRESOLVED:phi-update', 'loop %s %s %s' % x, '') for x in badphi[:3]]
            elif PHIWEAK: v = 'SAME-LOOP-INIT'; det = det + [('NOTE', 'phi', 'LOOP-UPDATE-UNVERIFIED', 'loop %s %s' % x, '') for x in PHIWEAK[:3]]
            elif nphi: v = 'SAME-LOOP'
            for ab in ABSORBED: LEAFLOG.append((corp, name, v) + ab)
            tally[(corp, v)] += 1
            if not det: out.append((corp, name, v, '', '', '', '', r[5]))
            for d in det: out.append((corp, name, v, d[1], d[2], d[3], d[4], r[5]))
            if verbose: print(corp, name, v, len(Sa), len(Ha))
    txt = 'corpus\trow\tverdict\tsite\treg\tstock_form\thead_form\tstate\n' + '\n'.join('\t'.join(map(str, x)) for x in out) + '\n'
    if outp:
        open(outp, 'w').write(txt)
        open(outp.replace('callflow_', 'leaf_absorbed_'), 'w').write('corpus\trow\tverdict\tcallee\tstores_matched\tsubcalls_matched\n' + ''.join('\t'.join(map(str, x)) + '\n' for x in LEAFLOG))
    if outp and HEADSTART_LOG: open(outp.replace('callflow_', 'headstart_'), 'w').write('corpus\trow\thead_symbol\thead_start\n' + ''.join('\t'.join(x) + '\n' for x in HEADSTART_LOG))
    if outp and TRUEEXT_LOG: open(outp.replace('callflow_', 'trueextent_'), 'w').write('corpus\trow\tclass\tledger_size\ttrue_size\n' + ''.join('\t'.join(map(str, x)) + '\n' for x in TRUEEXT_LOG))
    if outp: open(outp.replace('callflow_', 'deccount_'), 'w').write('corpus\trow\tside\tins\tdata_words\twindow_words\n' + ''.join('\t'.join(map(str, x)) + '\n' for x in DECDATA))
    print('decode-count refused rows: %d; rows with data words (jump tables): %d' % (len(DECBAD), sum(1 for x in DECDATA if x[4])))
    for k, v in sorted(tally.items()): print('%-22s %-18s %d' % (k[0], k[1], v))
    if one:
        for x in out: print('\t'.join(map(str, x)))
if __name__ == '__main__':
    if os.environ.get('PYTHONHASHSEED') is None:      # verdicts depend on frozenset iteration order: pin the hash seed so runs are reproducible
        os.environ['PYTHONHASHSEED'] = '0'; os.execv(sys.executable, [sys.executable] + sys.argv)
    main()
