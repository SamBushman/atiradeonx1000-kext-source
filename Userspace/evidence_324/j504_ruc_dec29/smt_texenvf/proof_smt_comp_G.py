#!/usr/bin/env python3
"""proof_smt_comp.py - COMPOSITIONAL semantic equivalence (z3): stock function vs rebuilt (head) function over calls, stack frames, bounded loops.

  PYTHONPATH=<z3 dir> proof_smt_comp.py --corpus C --ledger L --stock S --head H --nm NM [--only N ..| --list F] [--k 3] [--mutate] [--out F]

Design (extends proof_smt.py, whose integer/store/load model and path-pair checker are reused):
 1. Lift: both functions are symbolically executed from the same symbolic r0..r31 / CR / CA / LR / CTR and one shared symbolic byte memory; every path is enumerated.
 2. Calls: `bl`/`bctrl` (and tail `b` out of the function) are UNINTERPRETED: event k = (callee name from the image symbol/stub map, r3..r10, non-stack memory).
    Both paths must make the SAME event sequence (same callee in the same order); the checker proves, for every path pair that can hold together, that the inputs
    of each event are equal (args the callee provably does not read are skipped, proof_arity.py; non-stack memory equal) - else a z3 model is the counterexample.
    After event k the results are SHARED fresh symbols (r3,r4,r0,r2,r5..r12, volatile CR fields, CA, LR and all non-stack memory), sound because the inputs were proved equal.
 3. Frames: r1-relative scratch (below the initial r1) is never compared; stwu/stmw/lmw/mflr/mtlr/mtctr modelled so prologue/epilogue differences cancel.
    A stack address passed to a callee (arg-SP0 constant) cannot be compared across different frame layouts: verdict UNKNOWN(stack-address escapes).
 4. Loops: backward branches are unrolled up to K visits of the same pc per path; a path that reaches the bound is dropped from the comparison and the verdict can only
    be EQUIVALENT-BOUNDED(K) (never strict).  (Loop-invariant induction is NOT implemented yet: reported as UNKNOWN-LOOP/BOUNDED, honestly.)
 5. Verdicts: EQUIVALENT (all paths compared, no loop bound hit; every callee recorded in the callee column - PROVEN-SEMANTIC only if each callee is closed or an import with identical stub
    semantics) | EQUIVALENT-BOUNDED(K) | DIFFERENT (+counterexample) | UNKNOWN(reason: FP/AltiVec op, indirect branch, unresolved callee, stack escape, path explosion, solver timeout).
 6. Bottom-up: the callee-condition column lists each callee with its current ledger state; the ledger ingest closes a row only when all are closed/imports.
Not modelled (as proof_smt.py): SO, traps, alignment, volatile memory, store ORDER between calls (final memory + the address set are compared)."""
import re, argparse, os, sys, time, collections, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import proof_smt as S
import proof_static as ps
import z3

U = S.Unsupported
bv = S.bv


class CState(S.State):
    def __init__(self, *a):
        super().__init__(*a)
        self.lr = None; self.ctr = None; self.events = []; self.visits = {}
        self.bound = False; self.canon = None; self.cmpval = {}; self.guards = []; self.foff = set(); self.fr = [z3.BitVec('f%d' % i, 64) for i in range(32)]; self.fp_used = False; self.fw = set()

    def clone(self):
        s = CState.__new__(CState)
        s.r, s.cr, s.ca, s.M = list(self.r), list(self.cr), self.ca, self.M
        s.loads, s.stores, s.cond = list(self.loads), list(self.stores), list(self.cond)
        s.lr, s.ctr, s.events, s.visits, s.bound, s.canon = self.lr, self.ctr, list(self.events), dict(self.visits), self.bound, self.canon
        s.guards = list(self.guards); s.foff = set(self.foff); s.cmpval = dict(self.cmpval); s.fr = list(self.fr); s.fp_used = self.fp_used; s.fw = set(self.fw)
        return s


SP0 = z3.BitVec('r1', 32)
ARGS0 = {'_abort': 0, 'abort': 0, '___cxa_get_globals_fast': 0, '___cxa_get_globals': 0, '__Unwind_Resume': 1, '_free': 1, '_malloc': 1, '_memcpy': 3, '_memmove': 3, '_memset': 3, '_memcmp': 3, '_strlen': 1, '_strcmp': 2, '_pthread_mutex_lock': 1, '_pthread_mutex_unlock': 1}


def dead(name):
    if name in ARGS0: return set(range(3 + ARGS0[name], 11))
    return S.dead_for(name)


def scratch(a):
    # below the initial r1 (own frame, callee frames) plus the 56-byte linkage + register-argument home area at the initial r1 (back chain, CR, LR save slot, 8 param home words: scratch for the callee side of the ABI)
    return z3.And(z3.ULT(a, SP0 + bv(56)), z3.UGE(a, SP0 - bv(0x100000)))



class Canon:
    """symbol identity for image addresses: the same global / string / literal / import slot gets the same token in the stock and the head image, so absolute (lis/addi)
    and PIC (bl .+4; mflr; addis/addi) forms of one object compare equal.  Applied to the concrete address operands of loads/stores, call arguments and returned registers."""
    TOK = {}
    def __init__(self, path, img):
        import machoutil, bisect
        self.m = machoutil.load(path); self.img = img; self.secs = []; self.bisect = bisect
        for sc in self.m.secs:
            if sc['name'] in ('__text', '__picsymbol_stub', '__picsymbolstub1', '__eh_frame', '__textcoal_nt', '__gcc_except_tab', '__dyld') or sc['size'] == 0: continue
            self.secs.append((sc['addr'], sc['addr'] + sc['size'], sc))
        self.secs.sort(key=lambda x: x[0])
        self.starts = [x[0] for x in self.secs]
        syms = sorted((y['value'], y['name']) for y in self.m.syms if y['sect'] and y['name'])
        self.symv = [x[0] for x in syms]; self.symn = [x[1] for x in syms]
        self.cache = {}; self.used = False

    def tok(self, key):
        if key not in Canon.TOK: Canon.TOK[key] = 0x40000000 + len(Canon.TOK) * 0x10000
        return Canon.TOK[key]

    def addr(self, a):
        """concrete address -> canonical token value, or None when a is not a data address"""
        if a in self.cache: return self.cache[a]
        r = None
        i = self.bisect.bisect_right(self.starts, a) - 1
        if i >= 0 and self.secs[i][0] <= a < self.secs[i][1]:
            sc = self.secs[i][2]; ty = sc['flags'] & 0xff
            if ty == 2:                                          # cstring: identity by content
                raw = self.m.read(a, 256) or b''
                raw = raw.split(b'\0')[0]; r = self.tok(('str', raw))
            elif ty in (3, 4):                                    # literal4/8: identity by value
                r = self.tok(('lit', ty, self.m.read(a, 4 if ty == 3 else 8)))
            elif ty in (6, 7):                                    # symbol pointer slots: identity by import name
                try: r = self.tok(('imp', self.m.syms[self.m.indirect[sc['r1'] + (a - sc['addr']) // 4]]['name']))
                except Exception: r = None
            else:
                j = self.bisect.bisect_right(self.symv, a) - 1
                if j >= 0 and self.symv[j] >= sc['addr']: r = self.tok(('sym', self.symn[j].lstrip('_'))) + (a - self.symv[j])
                else: r = None
        if r is None and i >= 0 and self.secs[i][0] <= a < self.secs[i][1]: self.used = True      # a data address with no identity: treat like a used canonicalization for the DIFF guard
        self.cache[a] = r
        return r

    def slot_value(self, a):
        """value of a non-lazy/lazy symbol-pointer slot as a canonical token (import address, or the identity of the local object/function it points to), or None"""
        i = self.bisect.bisect_right(self.starts, a) - 1
        if i < 0 or not (self.secs[i][0] <= a < self.secs[i][1]): return None
        sc = self.secs[i][2]
        if (sc['flags'] & 0xff) not in (6, 7) or a & 3: return None
        try: ix = self.m.indirect[sc['r1'] + (a - sc['addr']) // 4]
        except Exception: return None
        if ix & 0x40000000 or ix == 0x80000000 or ix == 0xc0000000:      # INDIRECT_SYMBOL_LOCAL / ABS: the slot holds a pointer to a local object
            raw = self.m.read(a, 4)
            if not raw or len(raw) < 4: return None
            t = struct.unpack('>I', raw)[0]
            d = self.addr(t)
            if d is not None: return d
            r = self.img.resolve(t)
            return self.tok(('fn', r[0].lstrip('_'))) + r[1] if r else None
        try: return self.tok(('impaddr', self.m.syms[ix]['name'].lstrip('_')))
        except Exception: return None

    def __call__(self, e):
        e = z3.simplify(e)
        if z3.is_bv_value(e):
            t = self.addr(e.as_long())
            if t is not None: self.used = True
            return bv(t) if t is not None else e
        if z3.is_app(e) and e.decl().kind() == z3.Z3_OP_BADD and e.num_args() == 2:
            for k in (0, 1):
                c = e.arg(k)
                if z3.is_bv_value(c):
                    t = self.addr(c.as_long())
                    if t is not None:
                        self.used = True; return z3.simplify(bv(t) + e.arg(1 - k))
        return e


_load0, _store0 = S.load, S.store


def mentions_sp(e):
    """True when the address is (initial r1 + something): a top-level addend of the sum is the r1 symbol itself (not r1 buried inside a loaded value)"""
    e = z3.simplify(e); st = [e]; n = 0
    while st and n < 64:
        x = st.pop(); n += 1
        if z3.is_const(x) and not z3.is_bv_value(x) and x.decl().name() == 'r1': return True
        if z3.is_app(x) and x.decl().kind() == z3.Z3_OP_BADD: st.extend(x.children())
    return False


def _guard(s, addr, n):
    # ABI assumption (recorded in the doc): a memory access through a pointer that is NOT a constant offset from the initial r1 never touches this function's own frame/below
    d = z3.simplify(addr - SP0)
    if z3.is_bv_value(d):
        o = d.as_long(); o = o - (1 << 32) if o >= 0x80000000 else o
        for q in range(n): s.foff.add(o + q)
    elif mentions_sp(addr): raise U('indexed access into the own frame (offset from r1 not constant): the ABI non-aliasing assumption does not apply')
    elif not z3.is_bv_value(z3.simplify(addr)): s.guards.append(z3.Not(z3.Or(scratch(addr), scratch(addr + bv(n - 1)))))


def load_g(s, addr, n, signed=False):
    if s.canon is not None and n == 4:
        ea = z3.simplify(addr)
        if z3.is_bv_value(ea):
            sv = s.canon.slot_value(ea.as_long())
            if sv is not None: s.canon.used = True; s.loads.append((bv(sv), 4)); return bv(sv)
    if s.canon is not None: addr = s.canon(addr)
    _guard(s, addr, n); return _load0(s, addr, n, signed)


def _fw(s, addr, n):
    d = z3.simplify(addr - SP0)
    if z3.is_bv_value(d):
        o = d.as_long(); o = o - (1 << 32) if o >= 0x80000000 else o
        for q in range(n): s.fw.add(o + q)


def store_g(s, addr, n, v):
    if s.canon is not None: addr = s.canon(addr)
    _guard(s, addr, n); _fw(s, addr, n); return _store0(s, addr, n, v)


S.load, S.store = load_g, store_g


def cv(s, e):
    return s.canon(e) if s.canon is not None else e


LW = 64      # bytes of a local object handed to a callee that are compared / havocked (stated bound)


def mk_event(s, nm, args, kind):
    ind = nm == '<indirect>'
    dd = set() if ind else dead(nm)
    vals, esc = [], {}
    for j, v in enumerate(args):
        reg = 3 + j - (1 if ind else 0)
        d = z3.simplify(v - SP0)
        if z3.is_bv_value(d) and 0xfffff000 <= d.as_long() <= 0xffffffff and not (reg in dd and not (ind and j == 0)):
            esc[j] = d.as_long() - (1 << 32); vals.append(bv(0x3ffe0000 + j * 0x100))
        else: vals.append(cv(s, v))
    return (nm, vals, s.M, kind, esc, list(s.fr[1:9]))


EVP = ['']      # namespace of post-call symbols (the induction step uses its own so they cannot collide with the base case's)


def post_event(s, k, esc=None):
    P = EVP[0]
    """havoc everything a callee may change; results are shared per event index k (valid because the event inputs are proved equal)"""
    for i in (0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12):
        s.r[i] = z3.BitVec(P + 'ev%d_r%d' % (k, i), 32)
    for f in (0, 1, 5, 6, 7):
        for j in range(3):
            s.cr[4 * f + j] = z3.Bool(P + 'ev%d_cr%d' % (k, 4 * f + j))
    s.ca = z3.Bool(P + 'ev%d_ca' % k)
    s.lr = z3.BitVec(P + 'ev%d_lr' % k, 32)
    for i in range(14): s.fr[i] = z3.BitVec(P + 'ev%d_f%d' % (k, i), 64)
    Mp = z3.Array(P + 'ev%d_M' % k, z3.BitVecSort(32), z3.BitVecSort(8))
    Mold = s.M; Mn = Mp
    for o in sorted(s.foff):          # this function's own frame bytes (constant offsets from the initial r1) survive the call; everything else is havocked
        Mn = z3.Store(Mn, SP0 + bv(o), z3.Select(Mold, SP0 + bv(o)))
    s.M = Mn
    for j, off in (esc or {}).items():          # the callee may rewrite the local objects it was handed: fresh shared bytes at each side's own address
        for i in range(LW):
            s.M = z3.Store(s.M, SP0 + bv(off + i), z3.BitVec(P + 'ev%d_loc%d_%d' % (k, j, i), 8))



# ---- floating point: operations are UNINTERPRETED functions of their operand bits (same operation on same inputs gives the same result); data moves are exact.
# Sound for EQUIVALENT (identical FP dataflow); a DIFFERENT in a function that uses FP is reported UNKNOWN (the two forms may be FP-equal but not syntactically equal).
_UF = {}


def uf(name, nargs, res=64, arg=64):
    key = (name, nargs, res, arg)
    if key not in _UF:
        _UF[key] = z3.Function('fp_' + name, *([z3.BitVecSort(arg)] * nargs), z3.BitVecSort(res))
    return _UF[key]


def fload(s, addr, n):
    if s.canon is not None: addr = s.canon(addr)
    _guard(s, addr, n)
    s.loads.append((addr, n))
    b = [z3.Select(s.M, addr + i) for i in range(n)]
    return z3.Concat(*b)


def fstore(s, addr, n, v):
    if s.canon is not None: addr = s.canon(addr)
    _guard(s, addr, n); _fw(s, addr, n)
    for i in range(n):
        hi = 8 * (n - i) - 1
        s.M = z3.Store(s.M, addr + i, z3.Extract(hi, hi - 7, v))
    s.stores.append((addr, n, z3.Extract(8 * n - 1, 0, v)))


A_FORM63 = {18, 20, 21, 22, 23, 25, 26, 28, 29, 30, 31}


def step_fp(s, w, pc):
    """returns True when w was an FP instruction handled here"""
    op = w >> 26
    rD, rA, rB = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    si = ((w & 0xffff) ^ 0x8000) - 0x8000
    if op in (48, 49, 50, 51, 52, 53, 54, 55):
        s.fp_used = True
        ea = S.ra0(s, rA) + bv(si) if op in (48, 50, 52, 54) else s.r[rA] + bv(si)
        if op in (48, 49): s.fr[rD] = uf('lfs', 1, 64, 32)(fload(s, ea, 4))
        elif op in (50, 51): s.fr[rD] = fload(s, ea, 8)
        elif op in (52, 53): fstore(s, ea, 4, uf('stfs', 1, 32, 64)(s.fr[rD]))
        else: fstore(s, ea, 8, s.fr[rD])
        if op in (49, 51, 53, 55): s.r[rA] = ea
        return True
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (535, 567, 599, 631, 663, 695, 727, 759, 983):
            s.fp_used = True
            ea = (S.ra0(s, rA) if xo in (535, 599, 663, 727, 983) else s.r[rA]) + s.r[rB]
            if xo in (535, 567): s.fr[rD] = uf('lfs', 1, 64, 32)(fload(s, ea, 4))
            elif xo in (599, 631): s.fr[rD] = fload(s, ea, 8)
            elif xo in (663, 695): fstore(s, ea, 4, uf('stfs', 1, 32, 64)(s.fr[rD]))
            elif xo in (727, 759): fstore(s, ea, 8, s.fr[rD])
            else: fstore(s, ea, 4, z3.Extract(31, 0, s.fr[rD]))          # stfiwx
            if xo in (567, 631, 695, 759): s.r[rA] = ea
            return True
        return False
    if op in (59, 63):
        s.fp_used = True
        if w & 1: raise U('FP record form (CR1)')
        fA, fB, fC = s.fr[rA], s.fr[rB], s.fr[(w >> 6) & 31]
        x5 = (w >> 1) & 31
        if op == 59 or x5 in A_FORM63:
            s.fr[rD] = uf('%d_%d' % (op, x5), 3)(fA, fB, fC)
            return True
        x10 = (w >> 1) & 0x3ff
        if x10 in (0, 32):                                   # fcmpu / fcmpo
            f = (w >> 23) & 7
            for j in range(4): s.cr[4 * f + j] = uf('fcmp%d_%d' % (x10, j), 2, 1)(fA, fB) == z3.BitVecVal(1, 1)
            s.guards.append(z3.PbEq([(s.cr[4 * f + j], 1) for j in range(4)], 1))   # G Dec 29: fcmpu/fcmpo set exactly one of LT/GT/EQ/UN (hardware axiom; the four bits were independent uninterpreted functions)
            return True
        if x10 == 72: s.fr[rD] = fB; return True              # fmr
        if x10 in (12, 14, 15, 40, 136, 264): s.fr[rD] = uf('x%d' % x10, 1)(fB); return True
        if x10 == 583: s.fr[rD] = z3.BitVec('fpscr_mffs', 64); return True
        raise U('FP op63 xo %d' % x10)
    return False


ATOM = [False]


def step_c(s, w, pc, nxt_idx):
    if (w >> 26) in (48, 49, 50, 51, 52, 53, 54, 55, 59, 63) or ((w >> 26) == 31 and ((w >> 1) & 0x3ff) in (535, 567, 599, 631, 663, 695, 727, 759, 983)):
        if step_fp(s, w, pc): return
    op = w >> 26
    rD, rA, rB = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    si = ((w & 0xffff) ^ 0x8000) - 0x8000
    if op == 37:        # stwu
        a = s.r[rA] + bv(si); S.store(s, a, 4, s.r[rD]); s.r[rA] = a; return
    if op == 33:        # lwzu
        a = s.r[rA] + bv(si); s.r[rD] = S.load(s, a, 4); s.r[rA] = a; return
    if op == 35:
        a = s.r[rA] + bv(si); s.r[rD] = S.load(s, a, 1); s.r[rA] = a; return
    if op == 39:        # stbu
        a = s.r[rA] + bv(si); S.store(s, a, 1, z3.Extract(7, 0, s.r[rD])); s.r[rA] = a; return
    if op == 47:        # stmw
        a = S.ra0(s, rA) + bv(si)
        for i in range(rD, 32): S.store(s, a + bv(4 * (i - rD)), 4, s.r[i])
        return
    if op == 46:        # lmw
        a = S.ra0(s, rA) + bv(si)
        for i in range(rD, 32): s.r[i] = S.load(s, a + bv(4 * (i - rD)), 4)
        return
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo == 339:   # mfspr
            spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
            if spr == 8: s.r[rD] = s.lr; return
            if spr == 9: s.r[rD] = s.ctr; return
            raise U('mfspr %d' % spr)
        if xo == 467:   # mtspr
            spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
            if spr == 8: s.lr = s.r[rD]; return
            if spr == 9: s.ctr = s.r[rD]; return
            raise U('mtspr %d' % spr)
        if xo == 144:   # mtcrf
            crm = (w >> 12) & 0xff
            for f in range(8):
                if crm & (0x80 >> f):
                    for j in range(3):
                        s.cr[4 * f + j] = z3.Extract(31 - 4 * f - j, 31 - 4 * f - j, s.r[rD]) == z3.BitVecVal(1, 1)
            return
        if xo == 20:    # lwarx: a plain word load (single-thread semantics)
            a = S.ra0(s, rA) + s.r[rB]; s.r[rD] = S.load(s, a, 4); ATOM[0] = True; return
        if xo == 150:   # stwcx.: a plain word store; ASSUMED to succeed (no contention): CR0 = EQ (the retry path is not explored)
            a = S.ra0(s, rA) + s.r[rB]; S.store(s, a, 4, s.r[rD])
            s.cr[0] = z3.BoolVal(False); s.cr[1] = z3.BoolVal(False); s.cr[2] = z3.BoolVal(True); ATOM[0] = True; return
        if xo in (459, 491):   # divwu / divw: fixed z3 semantics (hardware leaves x/0 undefined): flagged so a DIFFERENT in such a function is reported UNKNOWN
            if w & 1: raise U('divide with Rc')
            s.r[rD] = z3.UDiv(s.r[rA], s.r[rB]) if xo == 459 else s.r[rA] / s.r[rB]; s.fp_used = True; return
        if xo == 19:    # mfcr
            bits = [z3.If(s.cr[i], z3.BitVecVal(1, 1), z3.BitVecVal(0, 1)) for i in range(32)]
            s.r[rD] = z3.Concat(*bits); return
    S.step(s, w, pc, nxt_idx)


def runc(words, start, img, S0, K, hdr=None, stop_first=False, i0=0):
    n = len(words); end = start + 4 * n
    out, work = [], [(S0.clone(), i0, 0)]
    npaths = 0
    while work:
        s, i, steps = work.pop()
        if steps > 1500: raise U('too long')
        if len(out) + len(work) > 400: raise U('path explosion')
        if i >= n: raise U('falls off the end')
        pc = start + 4 * i
        if hdr is not None and i == hdr and (steps > 0 or stop_first): out.append((s, ('hdr',))); continue
        v = s.visits.get(i, 0) + 1
        if v > K:
            s.bound = True; out.append((s, ('bound',))); continue
        s.visits[i] = v
        w = words[i]; op = w >> 26

        def goto(st, t): work.append((st, (t - start) // 4, steps + 1))

        if op == 18:
            _, tgt, lk = ps.decode_branch(w, pc)
            if lk:
                if tgt == pc + 4:                       # PIC base: bl .+4
                    s.lr = bv(pc + 4); work.append((s, i + 1, steps + 1)); continue
                r = img.resolve(tgt)
                if r is None or r[1] != 0: raise U('unresolved callee %x' % tgt)
                nm = r[0][5:] if r[0].startswith('stub:') else r[0]
                k = len(s.events); e = mk_event(s, nm, [s.r[j] for j in range(3, 11)], 'call'); s.events.append(e)
                post_event(s, k, e[4]); work.append((s, i + 1, steps + 1)); continue
            if start <= tgt < end: goto(s, tgt)
            else:
                r = img.resolve(tgt)
                if r is None: raise U('unresolved tail target')
                nm = r[0][5:] if r[0].startswith('stub:') else r[0]
                if r[1] != 0: raise U('tail into the middle of %s' % nm)
                k = len(s.events); e = mk_event(s, nm, [s.r[j] for j in range(3, 11)], 'tail'); s.events.append(e)
                post_event(s, k, e[4]); out.append((s, ('ret',)))
            continue
        if op == 16:
            _, tgt, lk = ps.decode_branch(w, pc)
            if lk:
                if tgt == pc + 4 and (((w >> 21) & 31) & 20) in (20, 4 | 0) and True:     # bcl/bdnzl .+4 : PIC base
                    s.lr = bv(pc + 4); work.append((s, i + 1, steps + 1)); continue
                raise U('conditional call')
            c = S.bo_cond(s, w)
            if not (start <= tgt < end):
                r = img.resolve(tgt)
                if r is None or r[1] != 0: raise U('conditional tail target unresolved %x (%s)' % (tgt, r))
                nm = r[0][5:] if r[0].startswith('stub:') else r[0]
                t = s.clone()
                if c is not None: t.cond.append(c)
                k = len(t.events); e = mk_event(t, nm, [t.r[j] for j in range(3, 11)], 'tail'); t.events.append(e); post_event(t, k, e[4]); out.append((t, ('ret',)))
                if c is not None:
                    f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
                continue
            if c is None: goto(s, tgt)
            else:
                t = s.clone(); t.cond.append(c); goto(t, tgt)
                f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
            continue
        if op == 19:
            xo = (w >> 1) & 0x3ff
            if xo in (449, 257, 193, 129, 225, 33, 289, 417) and not (w & 1):      # G Dec 29: CR bit logic cror/crand/crxor/crandc/crnand/crnor/creqv/crorc (bits are z3 Bools)
                bt_, ba_, bb_ = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31; A_, B_ = s.cr[ba_], s.cr[bb_]
                s.cr[bt_] = {449: lambda: z3.Or(A_, B_), 257: lambda: z3.And(A_, B_), 193: lambda: z3.Xor(A_, B_), 129: lambda: z3.And(A_, z3.Not(B_)),
                             225: lambda: z3.Not(z3.And(A_, B_)), 33: lambda: z3.Not(z3.Or(A_, B_)), 289: lambda: A_ == B_, 417: lambda: z3.Or(A_, z3.Not(B_))}[xo]()
                work.append((s, i + 1, steps + 1)); continue
            if xo == 16 and not (w & 1):
                c = S.bo_cond(s, w)
                if c is None: out.append((s, ('ret',)))
                else:
                    t = s.clone(); t.cond.append(c); out.append((t, ('ret',)))
                    f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
                continue
            if xo == 528 and not (w & 1):                     # bctr: PIC jump table (switch); enumerate the table targets, one path per case
                import proof_cov as pc_
                sw = sw_targets(words, start, pc)
                if not sw: raise U('bctr: not a recognised jump table')
                idx = None
                for q in range(i - 1, max(i - 40, -1), -1):
                    if (words[q] >> 26) == 10 and q in s.cmpval: idx = s.cmpval[q]; break
                if idx is None: raise U('bctr: no index compare found')
                for kk, t in enumerate(sw):
                    st = s.clone(); st.cond.append(idx == bv(kk)); goto(st, t)
                continue
            if xo == 528 and (w & 1) and ((w >> 21) & 31) == 20:      # bctrl: indirect call; target value is compared as an event input
                k = len(s.events); e = mk_event(s, '<indirect>', [s.ctr] + [s.r[j] for j in range(3, 11)], 'call'); s.events.append(e)
                post_event(s, k, e[4]); work.append((s, i + 1, steps + 1)); continue
            raise U('op19 xo %d' % xo)
        if op == 10: s.cmpval[i] = s.r[(w >> 16) & 31]
        step_c(s, w, pc, i)
        work.append((s, i + 1, steps + 1))
    return out


def stack_escape(a):
    for e in a.events:
        dd = set() if e[0] == '<indirect>' else dead(e[0])
        for j, v in enumerate(e[1]):
            if e[0] != '<indirect>' and (3 + j) in dd: continue
            d = z3.simplify(v - SP0)
            if z3.is_bv_value(d) and 0xfffff000 <= d.as_long() <= 0xffffffff: return '%s arg%d = r1%+d' % (e[0], j, d.as_long() - (1 << 32))
    return False


FEAS = [0, 0]      # [feasible path pairs (branch conditions + assumptions satisfiable), pairs compared]


def check_pair_c(a, b, oa, ob, T=8000, hdrR=None):
    sl0 = z3.Solver(); sl0.set('timeout', T); sl0.add(*a.cond, *b.cond); r0 = sl0.check()
    sl1 = z3.Solver(); sl1.set('timeout', T); sl1.add(*a.cond, *b.cond, *a.guards, *b.guards); r1_ = sl1.check()
    if r0 == z3.sat and r1_ == z3.unsat: return ('UNK', 'the ABI non-aliasing assumption makes a feasible path impossible (vacuous): not trusted')
    FEAS[1] += 1
    if r0 == z3.unsat: return 'EQ'            # the branch conditions alone exclude this pair (genuinely infeasible)
    if r1_ == z3.sat: FEAS[0] += 1
    a = a.clone(); b = b.clone(); a.cond = a.cond + a.guards; b.cond = b.cond + b.guards
    # 1. same event structure
    ea, eb = a.events, b.events
    joint = [*a.cond, *b.cond]
    def sat(extra):
        sl = z3.Solver(); sl.set('timeout', T); sl.add(*joint, *extra); return sl.check(), sl
    if oa[0] != ob[0] or len(ea) != len(eb) or any(x[0] != y[0] or sorted(x[4]) != sorted(y[4]) for x, y in zip(ea, eb)) or (oa[0] == 'tail' and oa[1] != ob[1]):
        r, sl = sat([])
        if r == z3.unsat: return 'EQ'
        if r == z3.sat: return ('DIFF', 'different call sequence: %s%s vs %s%s' % ([e[0] for e in ea], oa, [e[0] for e in eb], ob))
        return ('UNK', 'solver unknown (structure)')
    # 2. event inputs equal, each under the assumption that earlier ones were equal
    probe = z3.BitVec('probe', 32)
    for k, (x, y) in enumerate(zip(ea, eb)):
        ind = x[0] == '<indirect>'
        dd = set() if ind else dead(x[0])
        ne = []
        for j, (xv, yv) in enumerate(zip(x[1], y[1])):
            regno = 3 + j - (1 if ind else 0)
            if (ind and j == 0) or regno not in dd:
                ne.append(xv != yv)
        ne.append(z3.And(z3.Not(scratch(probe)), z3.Select(x[2], probe) != z3.Select(y[2], probe)))
        r, sl = sat([z3.Or(*ne)])
        if r == z3.sat: return ('DIFF', 'call %d (%s) inputs can differ: %s' % (k, x[0], str(sl.model())[:240]))
        if r != z3.unsat: return ('UNK', 'solver unknown (call %d inputs)' % k)
        if x[5] and any(not z3.eq(p_, q_) for p_, q_ in zip(x[5], y[5])):
            r, sl = sat([z3.Or(*[p_ != q_ for p_, q_ in zip(x[5], y[5])])])
            if r == z3.sat: return ('UNK', 'call %d (%s): FP argument registers can differ (FP ops uninterpreted)' % (k, x[0]))
        if x[4]:
            nc = []
            for j, offx in x[4].items():
                offy = y[4][j]
                nc.extend(z3.Select(x[2], SP0 + bv(offx + i)) != z3.Select(y[2], SP0 + bv(offy + i)) for i in range(LW))
            r, sl = sat([z3.Or(*nc)])
            if r == z3.sat: return ('UNK', 'call %d (%s): the local object it is handed can hold different bytes (callee read-set unknown: not a proven DIFF)' % (k, x[0]))
            if r != z3.unsat: return ('UNK', 'solver unknown (call %d local contents)' % k)
    if hdrR is not None:      # induction step: the invariant (equality of the recorded registers/cr/ca/ctr/non-frame memory) must hold again at the next header
        Rr, Rc, Rca, Rctr = hdrR
        ne = [cv(a, a.r[i]) != cv(b, b.r[i]) for i in Rr] + [a.cr[i] != b.cr[i] for i in Rc]
        if Rca: ne.append(a.ca != b.ca)
        if Rctr: ne.append(a.ctr != b.ctr)
        pr = z3.BitVec('probe_h', 32)
        ne.append(z3.And(z3.Not(scratch(pr)), z3.Select(a.M, pr) != z3.Select(b.M, pr)))
        r, sl = sat([z3.Or(*ne)])
        if r == z3.unsat: return 'EQ'
        return ('UNK', 'induction step: invariant not re-established at the next header (counterexample state may be unreachable): ' + str(sl.model())[:150] if r == z3.sat else 'induction step: solver unknown')
    # 3. final state (shared results make the post-call states comparable); reuse the leaf checker's observation set
    def linkage(ad):
        d = z3.simplify(ad - SP0)
        return z3.is_bv_value(d) and (d.as_long() < 56 or d.as_long() >= 0xfff00000)
    for st_ in (a, b):
        st_.r = [cv(st_, v) for v in st_.r]
        st_.stores = [x for x in st_.stores if not linkage(x[0])]
        st_.loads = [x for x in st_.loads if not linkage(x[0])]
        xm = z3.BitVec('xmask', 32)
        st_.M = z3.Lambda([xm], z3.If(scratch(xm), z3.BitVecVal(0, 8), z3.Select(st_.M, xm)))
    res = S.check_pair(a, b, oa if oa[0] != 'bound' else ('ret',), ob if ob[0] != 'bound' else ('ret',), T)
    if (a.fp_used or b.fp_used) and isinstance(res, str) and res.startswith('EQ'):
        r, sl = sat([z3.Or(*[a.fr[i] != b.fr[i] for i in [1] + list(range(14, 32))])])
        if r == z3.sat: return ('UNK', 'FP result / callee-saved FP registers can differ (FP ops uninterpreted)')
        if r != z3.unsat: return ('UNK', 'solver unknown (FP registers)')
    return res



def sw_targets(words, start, pc):
    """G Dec 29: pc_.switch_targets, plus the ABSOLUTE-base variant (`lis rT,hi; addi rT,rT,lo` = table address, inline after the bctr; offsets relative to the table)."""
    import proof_cov as pc_
    r = pc_.switch_targets(words, start, pc)
    if r: return r
    end = start + 4 * len(words); i = (pc - start) // 4
    W = lambda a: words[(a - start) // 4]
    if i < 3 or (W(pc - 4) >> 26) != 31 or ((W(pc - 4) >> 1) & 0x3ff) != 467: return None
    add_ = W(pc - 8)
    if (add_ >> 26) != 31 or ((add_ >> 1) & 0x1ff) != 266: return None
    rT = (add_ >> 11) & 31; lo = hi = N = None
    for k in range(3, 40):
        if i - k < 0: break
        w = W(pc - 4 * k); op = w >> 26
        if op == 14 and ((w >> 21) & 31) == rT and ((w >> 16) & 31) == rT and lo is None: lo = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 15 and ((w >> 21) & 31) == rT and ((w >> 16) & 31) == 0 and lo is not None and hi is None: hi = (w & 0xffff)
        elif op == 10 and N is None and hi is not None: N = w & 0xffff
        if hi is not None and N is not None: break
    if lo is None or hi is None or N is None or N > 512: return None
    tbl = hi * 65536 + lo
    out = []
    for k in range(N + 1):
        a = tbl + 4 * k
        if not (start <= a < end): return None
        off = W(a); off = off - (1 << 32) if off & 0x80000000 else off
        t = tbl + off
        if not (start <= t < end): return None
        out.append(t)
    return out

def loop_headers(words, start):
    """G Dec 29 variant: a backward branch only makes a loop header when the branch source is reachable from its target (a real CFG cycle).
    The original counted every syntactic backward branch, so a compiler layout that jumps back to a shared tail was reported as a loop.
    Successors: fallthrough, direct b/bc targets inside the function, bctr jump-table targets (proof_cov.switch_targets); blr/bclr end the path."""
    import proof_cov as pc_
    n = len(words); succ = [[] for _ in range(n)]
    for i, w in enumerate(words):
        pc = start + 4 * i; op = w >> 26; fall = (i + 1 < n)
        if op in (18, 16):
            _, t, lk = ps.decode_branch(w, pc)
            if not lk and start <= t < start + 4 * n: succ[i].append((t - start) // 4)
            if lk or (op == 16 and (((w >> 21) & 31) not in (20,))): 
                if fall: succ[i].append(i + 1)
            elif op == 16 and fall and ((w >> 21) & 31) != 20: succ[i].append(i + 1)
            if op == 18 and not lk: continue
        elif op == 19:
            xo = (w >> 1) & 0x3ff
            if xo == 528 and not (w & 1):
                for t in (sw_targets(words, start, pc) or []):
                    if start <= t < start + 4 * n: succ[i].append((t - start) // 4)
                continue
            if xo == 16 and not (w & 1):
                if ((w >> 21) & 31) != 20 and fall: succ[i].append(i + 1)      # conditional blr falls through
                continue
            if fall: succ[i].append(i + 1)
        else:
            if fall: succ[i].append(i + 1)
    hs = set()
    for i, w in enumerate(words):
        if (w >> 26) in (18, 16) and not (w & 1):
            _, t, _ = ps.decode_branch(w, start + 4 * i)
            if start <= t < start + 4 * n and (t - start) // 4 <= i:
                t_ = (t - start) // 4; seen = {t_}; st = [t_]
                while st:
                    x = st.pop()
                    for y in succ[x]:
                        if y not in seen: seen.add(y); st.append(y)
                if i in seen: hs.add(t_)
    return hs


def _eqs(conds, e):
    sl = z3.Solver(); sl.set('timeout', 6000); sl.add(*conds, e); return sl.check()


def equiv_loop(sw, sa, simg, hw, ha, himg, K, cs, ch, hs_, hh_):
    """induction over ONE loop per side: base case (entry -> first header arrival) establishes the invariant R = equality of the registers/cr/ca/ctr/non-frame memory that are provably
    equal at every base header pair; step: from an ARBITRARY state satisfying R (everything else free, own-frame bytes written before the header kept except those the loop writes) one
    iteration (to the next header or an exit) must re-establish R or exit equivalently. A step failure is UNKNOWN (the counterexample header state may be unreachable), never DIFFERENT;
    only base-case differences are DIFFERENT. Returns (verdict, detail) or None to fall back to bounded unrolling."""
    R0 = [z3.BitVec('r%d' % i, 32) for i in range(32)]
    CR0 = [z3.Bool('cr%d' % i) for i in range(32)]
    for f in range(8): CR0[4 * f + 3] = z3.BoolVal(False)
    M0 = z3.Array('M0', z3.BitVecSort(32), z3.BitVecSort(8))
    mk = lambda: CState('s', R0, CR0, M0, z3.Bool('ca'))
    s0 = mk(); s0.lr = z3.BitVec('lr0', 32); s0.ctr = z3.BitVec('ctr0', 32)
    base = [z3.UGE(SP0, bv(0x200000)), z3.ULE(SP0, bv(0xffff0000)), (SP0 & bv(15)) == bv(0)]
    s0.cond.extend(base)
    h0 = mk(); h0.lr = s0.lr; h0.ctr = s0.ctr; h0.fr = list(s0.fr)
    s0.canon, h0.canon = cs, ch
    if cs: cs.used = False
    if ch: ch.used = False
    EVP[0] = ''
    A = runc(sw, sa, simg, s0, K, hdr=hs_, stop_first=True); B = runc(hw, ha, himg, h0, K, hdr=hh_, stop_first=True)
    pairs = []; exits_ok = True; FEAS[0] = FEAS[1] = 0
    for (a, oa) in A:
        for (b, ob) in B:
            if oa[0] == 'bound' or ob[0] == 'bound': return 'UNKNOWN', 'induction: loop bound reached before the header'
            if oa[0] == 'hdr' and ob[0] == 'hdr': pairs.append((a, b)); continue
            if oa[0] == 'hdr' or ob[0] == 'hdr':
                if _eqs([*a.cond, *b.cond, *a.guards, *b.guards], z3.BoolVal(True)) == z3.unsat: continue
                return 'UNKNOWN', 'induction: one side enters the loop while the other exits'
            r = check_pair_c(a, b, oa, ob)
            if r == 'EQ': continue
            if isinstance(r, tuple) and r[0] == 'DIFF':
                if re.search(r"_[0-9a-f]{8}'", r[1]) or '_raw_entry' in r[1]: return 'UNKNOWN', 'induction: callee identity unresolved: ' + r[1][:110]
                if ATOM[0]: return 'UNKNOWN', 'induction: base difference in a lwarx/stwcx. function: ' + r[1][:120]
                if a.fp_used or b.fp_used or (cs and cs.used) or (ch and ch.used): return 'UNKNOWN', 'induction: base difference in FP/data-identity function: ' + r[1][:120]
                if any((w >> 26) == 15 and ((w >> 16) & 31) != 1 for w in list(sw) + list(hw)): return 'UNKNOWN', 'induction: base difference in an address-forming function: ' + r[1][:120]
                return 'DIFFERENT', r[1]
            return 'UNKNOWN', 'induction: pre-loop exit not proven equal (%s)' % (r if isinstance(r, str) else r[1])[:120]
    if not pairs: return 'UNKNOWN', 'induction: the loop header is never reached'
    if len(pairs) > 6: return 'UNKNOWN', 'induction: %d base header pairs (cap 6)' % len(pairs)
    if any(a.fp_used or b.fp_used for a, b in pairs): return 'UNKNOWN', 'induction: FP in the loop function'
    pcs = []
    for a, b in pairs:
        pc_ = [*a.cond, *b.cond, *a.guards, *b.guards]
        if _eqs(pc_, z3.BoolVal(True)) != z3.sat: return 'UNKNOWN', 'induction: a base header pair is infeasible or undecided'
        pcs.append(pc_)
    Rr = [i for i in [0] + list(range(2, 32)) if all(_eqs(pc_, cv(a, a.r[i]) != cv(b, b.r[i])) == z3.unsat for (a, b), pc_ in zip(pairs, pcs))]
    Rc = [i for i in range(32) if i % 4 != 3 and all(_eqs(pc_, a.cr[i] != b.cr[i]) == z3.unsat for (a, b), pc_ in zip(pairs, pcs))]
    Rca = all(_eqs(pc_, a.ca != b.ca) == z3.unsat for (a, b), pc_ in zip(pairs, pcs))
    Rctr = all(a.ctr is not None and b.ctr is not None and _eqs(pc_, a.ctr != b.ctr) == z3.unsat for (a, b), pc_ in zip(pairs, pcs))
    pr = z3.BitVec('probe_b', 32)
    if not all(_eqs(pc_, z3.And(z3.Not(scratch(pr)), z3.Select(a.M, pr) != z3.Select(b.M, pr))) == z3.unsat for (a, b), pc_ in zip(pairs, pcs)):
        return 'UNKNOWN', 'induction: non-frame memory not proven equal at the loop entry'
    hdrR = (Rr, Rc, Rca, Rctr)
    sfe = 0
    for pi, (a, b) in enumerate(pairs):
        W = set()
        for _pass in range(3):
            EVP[0] = 'st%d_' % pi
            Mh = z3.Array('Mh%d' % pi, z3.BitVecSort(32), z3.BitVecSort(8))
            def mkstep(bs, tag, canon):
                regs = []
                for i in range(32):
                    if i == 1: regs.append(bs.r[1])
                    elif i in Rr: regs.append(z3.BitVec('hs%d_r%d' % (pi, i), 32))
                    else: regs.append(z3.BitVec('hs%d_%s_r%d' % (pi, tag, i), 32))
                crs = []
                for i in range(32):
                    if i % 4 == 3: crs.append(z3.BoolVal(False))
                    elif i in Rc: crs.append(z3.Bool('hs%d_cr%d' % (pi, i)))
                    else: crs.append(z3.Bool('hs%d_%s_cr%d' % (pi, tag, i)))
                offs = sorted(o for o in bs.foff if o not in W)
                x = z3.BitVec('xov', 32); d = x - SP0
                iv = []; i0_ = 0
                while i0_ < len(offs):
                    j = i0_
                    while j + 1 < len(offs) and offs[j + 1] == offs[j] + 1: j += 1
                    iv.append(z3.And(z3.UGE(d, bv(offs[i0_] & 0xffffffff)), z3.ULE(d, bv(offs[j] & 0xffffffff)))); i0_ = j + 1
                Mst = z3.Lambda([x], z3.If(z3.Or(*iv), z3.Select(bs.M, x), z3.Select(Mh, x))) if iv else Mh
                st = CState('s', regs, crs, Mst, z3.Bool('hs%d_ca' % pi) if Rca else z3.Bool('hs%d_%s_ca' % (pi, tag)))
                st.lr = z3.BitVec('hs%d_%s_lr' % (pi, tag), 32)
                st.ctr = z3.BitVec('hs%d_ctr' % pi, 32) if Rctr else z3.BitVec('hs%d_%s_ctr' % (pi, tag), 32)
                st.cond.extend(base); st.canon = canon; st.foff = set(bs.foff); st.fr = list(bs.fr)
                return st
            ss, hh = mkstep(a, 's', cs), mkstep(b, 'h', ch)
            SA = runc(sw, sa, simg, ss, 2, hdr=hs_, stop_first=False, i0=hs_); SB = runc(hw, ha, himg, hh, 2, hdr=hh_, stop_first=False, i0=hh_)
            W2 = set(W)
            for st_, _o in SA + SB: W2 |= st_.fw
            if W2 == W: break
            W = W2
        else: return 'UNKNOWN', 'induction: written-frame set did not stabilise'
        for (a2, oa), (b2, ob) in ((x, y) for x in SA for y in SB):
            if oa[0] == 'bound' or ob[0] == 'bound': return 'UNKNOWN', 'induction step: inner bound reached'
            if oa[0] == 'hdr' and ob[0] == 'hdr':
                r = check_pair_c(a2, b2, oa, ob, hdrR=hdrR)
            elif oa[0] == 'hdr' or ob[0] == 'hdr':
                r = 'EQ' if _eqs([*a2.cond, *b2.cond, *a2.guards, *b2.guards], z3.BoolVal(True)) == z3.unsat else ('UNK', 'induction step: one side iterates while the other exits')
            else:
                r = check_pair_c(a2, b2, oa, ob)
                if isinstance(r, tuple) and r[0] == 'DIFF': r = ('UNK', 'induction step: exit difference for a header state satisfying the invariant (state may be unreachable): ' + r[1][:120])
            if r != 'EQ':
                if isinstance(r, str) and r.startswith('EQ'): return 'UNKNOWN', 'induction step: exit equal only modulo %s' % r
                return 'UNKNOWN', r[1] if r[1].startswith('induction') else 'induction step: ' + r[1]
            if _eqs([*a2.cond, *b2.cond, *a2.guards, *b2.guards], z3.BoolVal(True)) == z3.sat: sfe += 1
    if sfe == 0: return 'UNKNOWN', 'induction step: vacuous (no feasible step path pair)'
    return 'EQUIVALENT', 'witness: loop induction, %d base header pair(s) feasible, %d step path pair(s) feasible; invariant at header: %d registers, %d cr bits, ca=%s, ctr=%s, non-frame memory equal; frame bytes written by the loop (%d) free' % (len(pairs), sfe, len(Rr), len(Rc), Rca, Rctr, len(W))


def equiv_c(sw, sa, simg, hw, ha, himg, K, cs=None, ch=None):
    ATOM[0] = False
    v, why = _equiv_c(sw, sa, simg, hw, ha, himg, K, cs, ch)
    if v == 'EQUIVALENT' and ATOM[0]: why += '; lwarx/stwcx. modelled as plain load/store with stwcx. assumed to succeed (no contention)'
    return v, why


def _equiv_c(sw, sa, simg, hw, ha, himg, K, cs=None, ch=None):
    hs_, hh_ = loop_headers(sw, sa), loop_headers(hw, ha)
    if hs_ or hh_:
        if len(hs_) != 1 or len(hh_) != 1: return 'UNKNOWN', 'loop structure: not exactly one header on each side (%d/%d)' % (len(hs_), len(hh_))
        v, why = equiv_loop(sw, sa, simg, hw, ha, himg, K, cs, ch, next(iter(hs_)), next(iter(hh_)))
        if v in ('EQUIVALENT', 'DIFFERENT'): return v, why
        v0, why0 = equiv_c0(sw, sa, simg, hw, ha, himg, K, cs, ch)
        return v0, (why0 + ' | induction not established: ' + why[:160] if v0 != 'UNKNOWN' else why)
    return equiv_c0(sw, sa, simg, hw, ha, himg, K, cs, ch)


def equiv_c0(sw, sa, simg, hw, ha, himg, K, cs=None, ch=None):
    R0 = [z3.BitVec('r%d' % i, 32) for i in range(32)]
    CR0 = [z3.Bool('cr%d' % i) for i in range(32)]
    for f in range(8): CR0[4 * f + 3] = z3.BoolVal(False)
    M0 = z3.Array('M0', z3.BitVecSort(32), z3.BitVecSort(8))
    mk = lambda: CState('s', R0, CR0, M0, z3.Bool('ca'))
    s0 = mk(); s0.lr = z3.BitVec('lr0', 32); s0.ctr = z3.BitVec('ctr0', 32)
    base = [z3.UGE(SP0, bv(0x200000)), z3.ULE(SP0, bv(0xffff0000)), (SP0 & bv(15)) == bv(0)]
    s0.cond.extend(base)
    h0 = mk(); h0.lr = s0.lr; h0.ctr = s0.ctr; h0.fr = list(s0.fr)
    s0.canon, h0.canon = cs, ch
    if cs: cs.used = False
    if ch: ch.used = False
    A = runc(sw, sa, simg, s0, K); B = runc(hw, ha, himg, h0, K)
    FEAS[0] = FEAS[1] = 0
    rank = {'EQ': 0, 'EQ-LOADS': 1, 'EQ-TAILARGS': 2, 'EQ-R3R4': 3}
    verdict = 'EQ'; bounded = False; unk = ''
    for (a, oa) in A:
        for (b, ob) in B:
            if oa[0] == 'bound' or ob[0] == 'bound':
                bounded = True
                continue
            r = check_pair_c(a, b, oa, ob)
            if r == 'EQ': continue
            if r in rank:
                if rank[r] > rank[verdict]: verdict = r
                continue
            if r[0] == 'DIFF':
                if re.search(r"_[0-9a-f]{8}'", r[1]) or '_raw_entry' in r[1] or 'sub_' in r[1]: return 'UNKNOWN', 'callee identity unresolved (anonymous / address-suffixed callee name differs between the images): ' + r[1][:130]
                if ATOM[0]: return 'UNKNOWN', 'difference found in a function using lwarx/stwcx. (modelled as plain load/store, stwcx. assumed to succeed): ' + r[1][:150]
                if a.fp_used or b.fp_used: return 'UNKNOWN', 'difference found in a function using FP (ops uninterpreted, may be a form artefact): ' + r[1][:20000]
                if (cs and cs.used) or (ch and ch.used): return 'UNKNOWN', 'difference found in a function using image data via symbol-identity canonicalization (may be a data-identity artefact: relocated pointers/tables): ' + r[1][:150]
                if any((w >> 26) == 15 and ((w >> 16) & 31) != 1 for w in list(sw) + list(hw)): return 'UNKNOWN', 'difference found in a function that forms addresses with lis/addis (relocated data/vtable identity not modelled): ' + r[1][:150]
                if re.search(r'call \d+ \(<indirect>\) inputs can differ', r[1]): return 'UNKNOWN', 'difference only at an INDIRECT call: the callee arity is unknown, so the model compares r3..r10 (over-strict: dead argument registers such as a scratch r9 differ between instruction schedules); model limitation, a real differential decides: ' + r[1][:110]
                return 'DIFFERENT', r[1]
            unk = r[1]
    if unk: return 'UNKNOWN', unk
    if bounded:
        return 'EQUIVALENT-BOUNDED(%d)' % K, 'loop bound reached on some paths; remaining paths compared'
    if FEAS[0] == 0: return 'UNKNOWN', 'vacuous: no path pair is satisfiable (%d pairs, all excluded): no witness' % FEAS[1]
    return {'EQ': 'EQUIVALENT', 'EQ-R3R4': 'EQUIVALENT-EXCEPT-R3R4', 'EQ-LOADS': 'EQUIVALENT-MODULO-LOADS', 'EQ-TAILARGS': 'EQUIVALENT-EXCEPT-TAILARGS-R6-R10'}[verdict], 'witness: %d of %d path pairs satisfiable and compared' % (FEAS[0], FEAS[1])



def mutants(hw, ha):
    """systematic mutant battery of the head code (reachable instructions only): flip a branch, change a constant, drop a store, swap two argument moves"""
    import proof_cov as pc
    _, _, reach = pc.cfg(list(hw), ha, True)
    ok = [j for j in range(len(hw)) if (ha + 4 * j) in reach]
    out = []
    def add(kind, j, nw): out.append((kind, j, nw))
    n = 0
    for j in ok:
        w = hw[j]; op = w >> 26
        if op == 16 and not (w & 1) and ((w >> 21) & 31) & 20 == 4 and n < 3: add('branch', j, w ^ (8 << 21)); n += 1
    n = 0
    for j in ok:
        w = hw[j]; op = w >> 26; rD, rA = (w >> 21) & 31, (w >> 16) & 31
        if op in (14, 11, 10) and rA != 1 and not (op == 14 and rD == 1) and n < 3:
            add('const', j, (w & ~0xffff) | ((w + 1) & 0xffff)); n += 1
    n = 0
    for j in ok:
        w = hw[j]; op = w >> 26; rA = (w >> 16) & 31
        if op in (36, 38, 44, 52, 54) and rA != 1 and n < 3: add('store', j, 0x60000000); n += 1
    mv = [j for j in ok if (hw[j] >> 26) == 31 and ((hw[j] >> 1) & 0x3ff) == 444 and ((hw[j] >> 21) & 31) == ((hw[j] >> 11) & 31) and ((hw[j] >> 16) & 31) in (3, 4)]
    for x in mv:
        y = next((q for q in mv if q > x and q - x <= 8 and ((hw[q] >> 16) & 31) != ((hw[x] >> 16) & 31)), None)
        if y is not None:
            def setdest(w, d): return (w & ~(31 << 16)) | (d << 16)
            add('swap', x, setdest(hw[x], (hw[y] >> 16) & 31)); out.append(('swap2', y, setdest(hw[y], (hw[x] >> 16) & 31))); break
    return out


def run_battery(sw, sa, stock, hw, ha, head, K, cs, ch, timed):
    ms = mutants(hw, ha)
    # swap needs both edits at once
    res = collections.OrderedDict(); fails = []
    skip = set()
    for kind, j, nw in ms:
        if kind == 'swap2': continue
        h2 = list(hw); h2[j] = nw
        if kind == 'swap':
            for k2, j2, nw2 in ms:
                if k2 == 'swap2': h2[j2] = nw2
        v, why = timed(lambda: equiv_c(sw, sa, stock, h2, ha, head, K, cs, ch))
        det = v == 'DIFFERENT' or v.startswith('EQUIVALENT-') or (v == 'UNKNOWN' and (why.startswith('difference found in a function') or why.startswith('induction step: invariant') or why.startswith('induction step: exit difference')))
        res.setdefault(kind, [0, 0]); res[kind][1] += 1; res[kind][0] += 1 if det else 0
        if not det: fails.append('%s@%d:%s' % (kind, j, v))
    summ = ' '.join('%s:%d/%d' % (k, a_, b_) for k, (a_, b_) in res.items()) or 'no applicable mutants'
    return (not fails and bool(res)), summ + ((' SURVIVORS ' + ','.join(fails[:4])) if fails else '')


PAIR_INV = {}


def callees(words, start, img):
    out = []
    for i, w in enumerate(words):
        pc = start + 4 * i
        if (w >> 26) == 18 and (w & 1):
            _, t, _ = ps.decode_branch(w, pc)
            if t != pc + 4:
                r = img.resolve(t)
                nm_ = r[0][5:] if r and r[0].startswith('stub:') else (r[0] if r else '%x' % t)
                out.append((PAIR_INV.get(nm_, nm_), bool(r and r[0].startswith('stub:'))))
        elif (w >> 26) == 19 and ((w >> 1) & 0x3ff) == 528 and (w & 1): out.append(('<indirect>', False))
    return out


def main():
    ap = argparse.ArgumentParser()
    for x in ('corpus', 'ledger', 'stock', 'head', 'nm'): ap.add_argument('--' + x, required=True)
    ap.add_argument('--only', nargs='*'); ap.add_argument('--list'); ap.add_argument('--k', type=int, default=3)
    ap.add_argument('--row-timeout', type=int, default=240); ap.add_argument('--battery', action='store_true'); ap.add_argument('--mutate', action='store_true'); ap.add_argument('--pairing', default=None); ap.add_argument('--out'); ap.add_argument('--states')
    ap.add_argument('--extent', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'Userspace', 'proof_inputs', 'extent_all.tsv'))
    a = ap.parse_args()
    rows = {}; order = []; states = {}
    for ln in open(a.ledger):
        p = ln.rstrip('\n').split('\t')
        if len(p) >= 6 and not ln.startswith('#') and p[0] == a.corpus:
            rows[p[1]] = (int(p[2], 16), int(p[3])); order.append(p[1]); states[(p[0], p[1])] = p[5]
    gaps = {}
    for l in open(a.extent):
        q = l.rstrip('\n').split('\t')
        if not l.startswith('#') and q[0] == a.corpus and q[5] in ('TRUNCATED', 'PAD'): gaps[q[2]] = int(q[4])
    for nme in list(rows):
        if nme in gaps: rows[nme] = (rows[nme][0], max(rows[nme][1], gaps[nme]))      # TRUE extent: out-of-line blocks past the ledger size are part of the function
    stock, head = ps.Img(a.stock), ps.Img(a.head)
    nm = ps.load_nm(a.nm)
    ht = head.text[0]; hlo, hhi = ht['addr'], ht['addr'] + ht['size']
    addrs = sorted({x[0] for x in nm if hlo <= x[0] < hhi})
    nxt = {addrs[i]: (addrs[i + 1] if i + 1 < len(addrs) else hhi) for i in range(len(addrs))}
    hfun = {}
    for ad, ty, name in nm:
        if ty in ('t', 'T') and hlo <= ad < hhi: hfun.setdefault(name, ad)
    head.set_funcs([(ad, nxt[ad], name) for name, ad in hfun.items()])
    PAIR = {}
    _pp = a.pairing or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'Userspace', 'proof_inputs', 'head_pairing.tsv')
    if os.path.exists(_pp):
        for l in open(_pp):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 3 and q[0] == a.corpus and q[1] in rows and q[2] in hfun: PAIR[q[1]] = q[2]
    global PAIR_INV
    PAIR_INV = {v: k for k, v in PAIR.items()}
    stock.set_funcs([(ad, ad + sz, PAIR.get(name, name)) for name, (ad, sz) in rows.items()])      # a paired stock function is known by its head symbol so callee identity matches
    import proof_arity as pa
    CS, CH = Canon(a.stock, stock), Canon(a.head, head)
    S.ARITY = (pa.Arity(stock, None), pa.Arity(head, None), pa)
    want = a.only or ([l.split()[0] for l in open(a.list)] if a.list else order)
    _ex = bool(a.out) and os.path.exists(a.out) and os.path.getsize(a.out) > 0
    out = open(a.out, 'a' if _ex else 'w') if a.out else sys.stdout
    if not _ex: out.write('#corpus\tfunction\tverdict\tseconds\tcallees\tcallee_condition\tdetail\tbattery\n')
    cnt = collections.Counter()
    for name in want:
        hn = PAIR.get(name, name)
        if name not in rows or hn not in hfun: continue
        sa, ssz = rows[name]; ha = hfun[hn]
        sw = ps.strip_nops(stock.words(sa, ssz) or []); hw = ps.strip_nops(head.words(ha, nxt[ha] - ha) or [])
        if a.mutate:
            import proof_cov as pc
            hw = list(hw); _, _, reach = pc.cfg(hw, ha, True)
            ok = [j for j in range(len(hw)) if (ha + 4 * j) in reach]
            idx = next((j for j in ok if (hw[j] >> 26) in (36, 38, 44, 37)), None)
            if idx is None: idx = next((j for j in ok if (hw[j] >> 26) in (10, 11)), None)
            if idx is None: idx = next((j for j in ok if (hw[j] >> 26) == 14), None)
            if idx is None: continue
            hw[idx] ^= 0x0100
        t0 = time.time()
        import signal
        def _to(sig, frm): raise TimeoutError('row timeout %ds' % a.row_timeout)
        signal.signal(signal.SIGALRM, _to)
        def timed(fn):
            signal.alarm(a.row_timeout)
            try: return fn()
            except U as e: return 'UNKNOWN', 'unsupported: %s' % e
            except TimeoutError as e: return 'UNKNOWN', str(e)
            except Exception as e: return 'UNKNOWN', 'tool error: %r' % (e,)
            finally: signal.alarm(0)
        v, why = timed(lambda: equiv_c(sw, sa, stock, hw, ha, head, a.k, CS, CH))
        bat = '-'
        if v == 'EQUIVALENT' and a.battery and not a.mutate:
            okb, bat = run_battery(sw, sa, stock, hw, ha, head, a.k, CS, CH, timed)
            if not okb: v = 'EQUIVALENT-BATTERY-FAIL'
        cl = callees(sw, sa, stock)
        conds = []
        for c, isimp in cl:
            if c == '<indirect>': conds.append('indirect call target compared by value'); continue
            conds.append(('import %s: identical stub semantics' % c) if isimp else '%s=%s' % (c, states.get((a.corpus, c), '?')))
        cnt[v.split(':')[0]] += 1
        out.write('%s\t%s\t%s\t%.2f\t%s\t%s\t%s\t%s\n' % (a.corpus, name, v, time.time() - t0, ','.join(sorted({c for c, _ in cl})), '; '.join(sorted(set(conds))), why[:260].replace('\n', ' '), bat))
        out.flush()
    sys.stderr.write('%s: %s\n' % (a.corpus, dict(cnt)))


if __name__ == '__main__':
    main()
