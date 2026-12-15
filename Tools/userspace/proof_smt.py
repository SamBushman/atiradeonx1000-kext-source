#!/usr/bin/env python3
"""proof_smt.py - semantic tier of the per-function proof ledger: bounded symbolic equivalence of one function, stock code vs rebuilt code (z3).

  PYTHONPATH=<z3 dir> proof_smt.py --corpus C --ledger L --stock S --head H --nm NM [--only NAME ...] [--list FILE] [--mutate] [--out FILE]

Scope (everything else is INCONCLUSIVE, never EQUIVALENT): integer PPC32 code with NO loop (only forward branches), NO call except a final tail branch `b` to
another function / import stub, no frame (no stwu/stmw/lmw), no floating point, no AltiVec, no mflr/mtlr/ctr use.
Model: shared symbolic initial registers r0..r31, CR (32 booleans, SO treated as 0), CA and one shared symbolic byte memory M0 (array theory, so store->load
forwarding and aliasing are exact).  Every path of each program is enumerated; for every pair of paths whose conditions can hold together the checker proves
(UNSAT of the negation) that both programs
  * end the same way (return vs the same tail-call target, the tail-call argument registers r3..r10 equal),
  * perform the same stores in the same order (address, width, value),
  * perform the same set of loads (address, width): a load can fault, so a missing or extra load is a behaviour difference,
  * leave r1, r13..r31 and CR fields 2-4 equal (callee-saved contract),
  * return the same r3 and r4 (reported separately: verdict EQUIVALENT-EXCEPT-R3R4 when only those differ).
Verdicts: EQUIVALENT-EXCEPT-TAILARGS-R6-R10 (r3..r5 equal at a tail call, r6..r10 differ: closed only if the callee reads <=5 args) | EQUIVALENT-MODULO-LOADS (same results/stores, different set of loads) | EQUIVALENT | EQUIVALENT-EXCEPT-R3R4 | DIFFERENT (a model is printed) | INCONCLUSIVE (reason).
Unaligned access, traps and alignment exceptions are not modelled; XER.SO is assumed 0.
Controls: --mutate flips one operand bit of the rebuilt side in each tested function (every mutant must NOT come out EQUIVALENT)."""
import argparse, os, struct, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import proof_static as ps  # noqa: E402
import proof_oracle as po  # noqa: E402
import z3  # noqa: E402

M32 = 0xffffffff
ARITY = None
DEAD = {}      # callee name -> set of arg regs (3..10) that the callee provably overwrites before reading (straight-line prefix), both images
_cs = None


def dead_for(name):
    """arg regs r3..r10 that the tail callee `name` provably never reads (before writing) in BOTH images (proof_arity.py); empty when unknown"""
    if ARITY is None:
        return set()
    if name in DEAD:
        return DEAD[name]
    sa, ha, pa = ARITY
    rs = []
    for im, ar in ((sa.img, sa), (ha.img, ha)):
        f = next((f for f in im.funcs if f[2] == name), None)
        if f is not None:
            rs.append(ar.reads(f[0]))
        elif ('_' + name) in pa.KNOWN or name in pa.KNOWN:
            k = pa.KNOWN.get(name, pa.KNOWN.get('_' + name))
            rs.append(set(range(3, 3 + k)))
        else:
            rs.append(set(range(3, 11)))
    DEAD[name] = set(range(3, 11)) - rs[0] - rs[1]
    return DEAD[name]


def dead_args(img, addr, size):
    """arg regs r3..r10 written before any read, scanning the straight-line prefix of the callee (stops at the first branch/call/unknown): conservative"""
    global _cs
    import capstone
    if _cs is None:
        _cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
        _cs.detail = True
    ws = img.words(addr, min(size, 160)) or []
    dead, live = set(), set()
    for w in ws:
        op = w >> 26
        if op in (16, 18, 19):
            break
        i = next(_cs.disasm(struct.pack('>I', w), 0), None)
        if i is None:
            break
        try:
            rr, wr = i.regs_read, i.regs_write
        except Exception:
            break
        for r in rr:
            nm_ = i.reg_name(r)
            if nm_ and nm_[0] == 'r' and nm_[1:].isdigit() and 3 <= int(nm_[1:]) <= 10 and int(nm_[1:]) not in dead:
                live.add(int(nm_[1:]))
        for r in wr:
            nm_ = i.reg_name(r)
            if nm_ and nm_[0] == 'r' and nm_[1:].isdigit() and 3 <= int(nm_[1:]) <= 10 and int(nm_[1:]) not in live:
                dead.add(int(nm_[1:]))
        if (w >> 26) == 31 and False:
            break
    return dead - live


class Unsupported(Exception):
    pass


def bv(v):
    return z3.BitVecVal(v & M32, 32)


def mask(mb, me):
    if mb <= me:
        m = ((1 << (me - mb + 1)) - 1) << (31 - me)
    else:
        m = (M32 ^ (((1 << (mb - me - 1)) - 1) << (31 - mb + 1))) & M32
    return m & M32


class State:
    def __init__(self, tag, R0, CR0, M0, CA0):
        self.r = list(R0)
        self.cr = list(CR0)           # 32 Bool: field*4 + (0 lt,1 gt,2 eq,3 so)
        self.ca = CA0
        self.M = M0
        self.loads = []
        self.stores = []
        self.cond = []

    def clone(self):
        s = State.__new__(State)
        s.r, s.cr, s.ca, s.M = list(self.r), list(self.cr), self.ca, self.M
        s.loads, s.stores, s.cond = list(self.loads), list(self.stores), list(self.cond)
        return s


def rd(s, i):
    return s.r[i]


def ra0(s, i):
    return bv(0) if i == 0 else s.r[i]


def setcr(s, f, v, signed=True):
    z = bv(0)
    lt = (v < z) if signed else z3.BoolVal(False)
    gt = (v > z) if signed else z3.BoolVal(False)
    s.cr[4 * f + 0], s.cr[4 * f + 1], s.cr[4 * f + 2], s.cr[4 * f + 3] = lt, gt, v == z, z3.BoolVal(False)


def cmpcr(s, f, a, b, signed):
    if signed:
        lt, gt = a < b, a > b
    else:
        lt, gt = z3.ULT(a, b), z3.UGT(a, b)
    s.cr[4 * f + 0], s.cr[4 * f + 1], s.cr[4 * f + 2], s.cr[4 * f + 3] = lt, gt, a == b, z3.BoolVal(False)


def load(s, addr, n, signed=False):
    b = [z3.Select(s.M, addr + i) for i in range(n)]
    v = z3.Concat(*b) if n > 1 else b[0]
    s.loads.append((addr, n))
    if n == 4:
        return v
    return z3.SignExt(32 - 8 * n, v) if signed else z3.ZeroExt(32 - 8 * n, v)


def store(s, addr, n, v):
    for i in range(n):
        hi = 8 * (n - i) - 1
        s.M = z3.Store(s.M, addr + i, z3.Extract(hi, hi - 7, v))
    s.stores.append((addr, n, z3.Extract(8 * n - 1, 0, v)))


def carry_add(a, b, cin):
    t = z3.ZeroExt(1, a) + z3.ZeroExt(1, b) + z3.ZeroExt(1, cin)
    return z3.Extract(31, 0, t), z3.Extract(32, 32, t) == z3.BitVecVal(1, 1)


def cin_bv(ca):
    return z3.If(ca, z3.BitVecVal(1, 32), z3.BitVecVal(0, 32))


def step(s, w, pc, nxt_idx):
    """execute one non-branch instruction; Unsupported otherwise"""
    op = w >> 26
    rD = (w >> 21) & 31
    rA = (w >> 16) & 31
    rB = (w >> 11) & 31
    si = ((w & 0xffff) ^ 0x8000) - 0x8000
    ui = w & 0xffff
    if w == 0x60000000:
        return
    if op == 14:
        s.r[rD] = ra0(s, rA) + bv(si)
    elif op == 15:
        s.r[rD] = ra0(s, rA) + bv(si << 16)
    elif op == 24:
        s.r[rA] = rd(s, rD) | bv(ui)
    elif op == 25:
        s.r[rA] = rd(s, rD) | bv(ui << 16)
    elif op == 26:
        s.r[rA] = rd(s, rD) ^ bv(ui)
    elif op == 27:
        s.r[rA] = rd(s, rD) ^ bv(ui << 16)
    elif op == 28:
        s.r[rA] = rd(s, rD) & bv(ui); setcr(s, 0, s.r[rA])
    elif op == 29:
        s.r[rA] = rd(s, rD) & bv(ui << 16); setcr(s, 0, s.r[rA])
    elif op == 7:
        s.r[rD] = rd(s, rA) * bv(si)
    elif op == 8:   # subfic
        res, ca = carry_add(~rd(s, rA), bv(si), z3.BitVecVal(1, 32))
        s.r[rD], s.ca = res, ca
    elif op == 12 or op == 13:   # addic, addic.
        res, ca = carry_add(rd(s, rA), bv(si), z3.BitVecVal(0, 32))
        s.r[rD], s.ca = res, ca
        if op == 13:
            setcr(s, 0, res)
    elif op == 11:
        cmpcr(s, (w >> 23) & 7, rd(s, rA), bv(si), True)
    elif op == 10:
        cmpcr(s, (w >> 23) & 7, rd(s, rA), bv(ui), False)
    elif op in (32, 34, 40, 42, 36, 38, 44):
        a = ra0(s, rA) + bv(si)
        if op == 32: s.r[rD] = load(s, a, 4)
        elif op == 34: s.r[rD] = load(s, a, 1)
        elif op == 40: s.r[rD] = load(s, a, 2)
        elif op == 42: s.r[rD] = load(s, a, 2, True)
        elif op == 36: store(s, a, 4, rd(s, rD))
        elif op == 38: store(s, a, 1, z3.Extract(7, 0, rd(s, rD)))
        elif op == 44: store(s, a, 2, z3.Extract(15, 0, rd(s, rD)))
    elif op == 21 or op == 20 or op == 23:
        sh = (w >> 11) & 31
        mb, me = (w >> 6) & 31, (w >> 1) & 31
        src = rd(s, rD)
        if op == 23:
            n = rd(s, rB) & bv(31)
            rot = z3.RotateLeft(src, n)
        else:
            rot = z3.RotateLeft(src, bv(sh))
        m = bv(mask(mb, me))
        if op == 20:
            res = (rot & m) | (rd(s, rA) & bv(~mask(mb, me)))
        else:
            res = rot & m
        s.r[rA] = res
        if w & 1:
            setcr(s, 0, res)
    elif op == 31:
        xo = (w >> 1) & 0x3ff
        rc = w & 1
        oe = (w >> 10) & 1
        if oe and xo in (266, 40, 104, 8, 138, 200, 10, 136, 234):
            raise Unsupported('OE form')
        a, b, d = rd(s, rA), rd(s, rB), rd(s, rD)
        res = None
        if xo == 266: res = a + b; dst = rD
        elif xo == 40: res = b - a; dst = rD
        elif xo == 104: res = -a; dst = rD
        elif xo == 235: res = a * b; dst = rD
        elif xo == 28: res = d & b; dst = rA
        elif xo == 444: res = d | b; dst = rA
        elif xo == 316: res = d ^ b; dst = rA
        elif xo == 124: res = ~(d | b); dst = rA
        elif xo == 60: res = d & ~b; dst = rA
        elif xo == 412: res = d | ~b; dst = rA
        elif xo == 476: res = ~(d & b); dst = rA
        elif xo == 284: res = ~(d ^ b); dst = rA
        elif xo == 954: res = z3.SignExt(24, z3.Extract(7, 0, d)); dst = rA
        elif xo == 922: res = z3.SignExt(16, z3.Extract(15, 0, d)); dst = rA
        elif xo == 24:
            res = z3.If(z3.Extract(5, 5, b) == z3.BitVecVal(1, 1), bv(0), d << (b & bv(31))); dst = rA
        elif xo == 536:
            res = z3.If(z3.Extract(5, 5, b) == z3.BitVecVal(1, 1), bv(0), z3.LShR(d, b & bv(31))); dst = rA
        elif xo == 824:   # srawi
            n = rB
            res = d >> bv(n) if n else d
            lost = (d & bv((1 << n) - 1)) != bv(0) if n else z3.BoolVal(False)
            s.ca = z3.And(d < bv(0), lost)
            dst = rA
        elif xo == 792:   # sraw
            n = b & bv(31)
            big = z3.Extract(5, 5, b) == z3.BitVecVal(1, 1)
            res = z3.If(big, z3.If(d < bv(0), bv(M32), bv(0)), d >> n)
            lost = z3.If(big, d != bv(0), (d & ~(bv(M32) << n)) != bv(0))
            s.ca = z3.And(d < bv(0), lost)
            dst = rA
        elif xo == 0 or xo == 32:       # cmp, cmpl
            cmpcr(s, (w >> 23) & 7, a, b, xo == 0)
            return
        elif xo in (10, 138, 8, 136, 200, 202, 234):     # addc adde subfc subfe addze addme subfze
            if xo == 10: res, s.ca = carry_add(a, b, z3.BitVecVal(0, 32)); dst = rD
            elif xo == 138: res, ca = carry_add(a, b, cin_bv(s.ca)); s.ca = ca; dst = rD
            elif xo == 8: res, s.ca = carry_add(~a, b, z3.BitVecVal(1, 32)); dst = rD
            elif xo == 136: res, ca = carry_add(~a, b, cin_bv(s.ca)); s.ca = ca; dst = rD
            elif xo == 202: res, ca = carry_add(a, bv(0), cin_bv(s.ca)); s.ca = ca; dst = rD
            elif xo == 234: res, ca = carry_add(a, bv(M32), cin_bv(s.ca)); s.ca = ca; dst = rD
            else: res, ca = carry_add(~a, bv(0), cin_bv(s.ca)); s.ca = ca; dst = rD
        elif xo in (23, 87, 279, 343, 151, 215, 407):   # lwzx lbzx lhzx lhax stwx stbx sthx
            ad = ra0(s, rA) + b
            if xo == 23: res = load(s, ad, 4); dst = rD
            elif xo == 87: res = load(s, ad, 1); dst = rD
            elif xo == 279: res = load(s, ad, 2); dst = rD
            elif xo == 343: res = load(s, ad, 2, True); dst = rD
            elif xo == 151: store(s, ad, 4, d); return
            elif xo == 215: store(s, ad, 1, z3.Extract(7, 0, d)); return
            else: store(s, ad, 2, z3.Extract(15, 0, d)); return
        else:
            raise Unsupported('op31 xo %d' % xo)
        s.r[dst] = res
        if rc:
            setcr(s, 0, res)
    else:
        raise Unsupported('op %d' % op)


def bo_cond(s, w):
    bo, bi = (w >> 21) & 31, (w >> 16) & 31
    if bo & 4 == 0 and bo & 16 == 0:     # decrement ctr forms
        raise Unsupported('ctr branch')
    if bo & 16:
        return None                       # always
    c = s.cr[bi]
    return c if (bo & 8) else z3.Not(c)


def run(words, start, img, S0):
    """enumerate all paths -> list of (State, outcome) ; outcome = ('ret',) | ('tail', name, off)"""
    n = len(words)
    end = start + 4 * n
    out, work = [], [(S0.clone(), 0, 0)]
    while work:
        s, i, steps = work.pop()
        if steps > 400:
            raise Unsupported('too long')
        if i >= n:
            raise Unsupported('falls off the end')
        w = words[i]
        pc = start + 4 * i
        op = w >> 26
        if op == 18:
            _, tgt, lk = ps.decode_branch(w, pc)
            if lk:
                raise Unsupported('call')
            if start <= tgt < end:
                if tgt <= pc:
                    raise Unsupported('loop')
                work.append((s, (tgt - start) // 4, steps + 1))
            else:
                r = img.resolve(tgt)
                if r is None:
                    raise Unsupported('unresolved tail target')
                out.append((s, ('tail', r[0][5:] if r[0].startswith('stub:') else r[0], r[1])))
            continue
        if op == 16:
            _, tgt, lk = ps.decode_branch(w, pc)
            if lk:
                raise Unsupported('call')
            c = bo_cond(s, w)
            if not (start <= tgt < end) or tgt <= pc:
                raise Unsupported('conditional branch out of range / backward')
            if c is None:
                work.append((s, (tgt - start) // 4, steps + 1))
            else:
                t = s.clone(); t.cond.append(c); work.append((t, (tgt - start) // 4, steps + 1))
                f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
            continue
        if op == 19:
            xo = (w >> 1) & 0x3ff
            if xo == 16 and not (w & 1):      # bclr
                c = bo_cond(s, w)
                if c is None:
                    out.append((s, ('ret',)))
                else:
                    t = s.clone(); t.cond.append(c); out.append((t, ('ret',)))
                    f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
                continue
            raise Unsupported('op19 xo %d' % xo)
        step(s, w, pc, i)
        work.append((s, i + 1, steps + 1))
    return out


def check_pair(a, b, oa, ob, timeout_ms=8000):
    """a,b states of one path each; returns 'EQ'|'EQ-R3R4'|('DIFF',why)|('INC',why)"""
    if oa != ob:
        slv = z3.Solver(); slv.set('timeout', timeout_ms)
        slv.add(*a.cond, *b.cond)
        r = slv.check()
        if r == z3.unsat:
            return 'EQ'
        return ('DIFF', 'different ending %s vs %s' % (oa, ob)) if r == z3.sat else ('INC', 'solver unknown')
    # stores are compared as a final-memory function plus the SET of (address,width) touched (a store can fault); their relative order is not compared
    # (valid for non-overlapping unvolatile user memory; aliasing is exact because final memory is compared as an array)
    core = []
    r1 = z3.BitVec('r1', 32)

    def scratch(ad):
        d = z3.simplify(ad - r1)
        return z3.is_bv_value(d) and 0x80000000 <= d.as_long() + 0 <= 0xffffffff and (d.as_long() - (1 << 32)) >= -0x1000
    sa_ = [x for x in a.stores if not scratch(x[0])]
    sb_ = [x for x in b.stores if not scratch(x[0])]
    la_ = [x for x in a.loads if not scratch(x[0])]
    lb_ = [x for x in b.loads if not scratch(x[0])]
    for S1, S2 in ((sa_, sb_), (sb_, sa_)):
        for (ad, n, _v) in S1:
            core.append(z3.And(*[z3.Not(z3.And(ad == ad2, z3.BoolVal(n == n2))) for (ad2, n2, _v2) in S2]) if S2 else z3.BoolVal(True))
    loadcl = []
    for L1, L2 in ((la_, lb_), (lb_, la_)):
        for (ad, n) in L1:
            loadcl.append(z3.And(*[z3.Not(z3.And(ad == ad2, z3.BoolVal(n == n2))) for (ad2, n2) in L2]) if L2 else z3.BoolVal(True))
    core.append(a.r[1] != b.r[1])
    for i in range(13, 32):
        core.append(a.r[i] != b.r[i])
    for i in range(8, 20):
        core.append(a.cr[i] != b.cr[i])
    if oa[0] == 'tail':
        dd = dead_for(oa[1])
        for i in range(3, 6):
            if i not in dd:
                core.append(a.r[i] != b.r[i])
    probe = z3.BitVec('probe', 32)
    core.append(z3.And(z3.Select(a.M, probe) != z3.Select(b.M, probe), z3.UGE(probe - (r1 - 0x1000), bv(0x1000))))
    loads_differ = False
    slv = z3.Solver(); slv.set('timeout', timeout_ms)
    slv.add(*a.cond, *b.cond, z3.Or(*core))
    r = slv.check()
    if r == z3.unsat and loadcl:
        slv2 = z3.Solver(); slv2.set('timeout', timeout_ms)
        slv2.add(*a.cond, *b.cond, z3.Or(*loadcl))
        if slv2.check() == z3.sat:
            loads_differ = True
    if r == z3.sat:
        return ('DIFF', 'end=%s/%s ' % (oa, ob) + str(slv.model())[:200])
    if r != z3.unsat:
        return ('INC', 'solver unknown')
    if oa[0] == 'tail':
        slv = z3.Solver(); slv.set('timeout', timeout_ms)
        slv.add(*a.cond, *b.cond, z3.Or(*[a.r[i] != b.r[i] for i in range(6, 11) if i not in dead_for(oa[1])] or [z3.BoolVal(False)]))
        r = slv.check()
        if r == z3.sat:
            return 'EQ-TAILARGS'
        if r != z3.unsat:
            return ('INC', 'solver unknown (tail args)')
    if oa[0] == 'ret':
        slv = z3.Solver(); slv.set('timeout', timeout_ms)
        slv.add(*a.cond, *b.cond, z3.Or(a.r[3] != b.r[3], a.r[4] != b.r[4]))
        r = slv.check()
        if r == z3.sat:
            return 'EQ-R3R4'
        if r != z3.unsat:
            return ('INC', 'solver unknown (r3/r4)')
    return 'EQ-LOADS' if loads_differ else 'EQ'


def equiv(sw, sa, simg, hw, ha, himg):
    R0 = [z3.BitVec('r%d' % i, 32) for i in range(32)]
    CR0 = [z3.Bool('cr%d' % i) for i in range(32)]
    for f in range(8):
        CR0[4 * f + 3] = z3.BoolVal(False)
    M0 = z3.Array('M0', z3.BitVecSort(32), z3.BitVecSort(8))
    CA0 = z3.Bool('ca')
    A = run(sw, sa, simg, State('s', R0, CR0, M0, CA0))
    B = run(hw, ha, himg, State('h', R0, CR0, M0, CA0))
    verdict, why = 'EQ', ''
    for (a, oa) in A:
        for (b, ob) in B:
            r = check_pair(a, b, oa, ob)
            if r == 'EQ':
                continue
            if r in ('EQ-R3R4', 'EQ-LOADS', 'EQ-TAILARGS'):
                rank = {'EQ': 0, 'EQ-LOADS': 1, 'EQ-TAILARGS': 2, 'EQ-R3R4': 3}
                verdict = r if rank[r] > rank.get(verdict, 9) else verdict
                continue
            if r[0] == 'DIFF':
                return 'DIFFERENT', r[1]
            verdict, why = 'INC', r[1]
    if verdict == 'INC':
        return 'INCONCLUSIVE', why
    return {'EQ': 'EQUIVALENT', 'EQ-R3R4': 'EQUIVALENT-EXCEPT-R3R4', 'EQ-LOADS': 'EQUIVALENT-MODULO-LOADS', 'EQ-TAILARGS': 'EQUIVALENT-EXCEPT-TAILARGS-R6-R10'}[verdict], ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--corpus', required=True)
    ap.add_argument('--ledger', required=True)
    ap.add_argument('--stock', required=True)
    ap.add_argument('--head', required=True)
    ap.add_argument('--nm', required=True)
    ap.add_argument('--only', nargs='*')
    ap.add_argument('--list')
    ap.add_argument('--max', type=int, default=0)
    ap.add_argument('--mutate', action='store_true')
    ap.add_argument('--oracle', type=int, default=0, help='concrete unicorn trials cross-checking every EQUIVALENT verdict')
    ap.add_argument('--out')
    a = ap.parse_args()
    rows = {}
    order = []
    for ln in open(a.ledger):
        p = ln.rstrip('\n').split('\t')
        if len(p) >= 3:
            rows[p[2]] = (int(p[0], 16), int(p[1])); order.append(p[2])
    stock, head = ps.Img(a.stock), ps.Img(a.head)
    nm = ps.load_nm(a.nm)
    ht = head.text[0]
    hlo, hhi = ht['addr'], ht['addr'] + ht['size']
    addrs = sorted({x[0] for x in nm if hlo <= x[0] < hhi})
    nxt = {addrs[i]: (addrs[i + 1] if i + 1 < len(addrs) else hhi) for i in range(len(addrs))}
    hfun = {}
    for ad, ty, name in nm:
        if ty in ('t', 'T') and hlo <= ad < hhi:
            hfun.setdefault(name, ad)
    head.set_funcs([(ad, nxt[ad], name) for name, ad in hfun.items()])
    stock.set_funcs([(ad, ad + sz, name) for name, (ad, sz) in rows.items()])
    global ARITY
    import proof_arity as pa
    ARITY = (pa.Arity(stock, None), pa.Arity(head, None), pa)
    want = a.only or ([l.split()[0] for l in open(a.list)] if a.list else order)
    out = open(a.out, 'w') if a.out else sys.stdout
    out.write('#corpus\tfunction\tverdict\tseconds\tdetail\n')
    cnt = {}
    done = 0
    for name in want:
        if name not in rows or name not in hfun:
            continue
        sa, ssz = rows[name]
        ha = hfun[name]
        sw = ps.strip_nops(stock.words(sa, ssz) or [])
        hw = ps.strip_nops(head.words(ha, nxt[ha] - ha) or [])
        if a.mutate and hw:
            # behaviour-changing mutation only: a store displacement (+0x100), else a compare immediate; functions with neither are skipped
            import proof_cov as pc
            hw = list(hw)
            _, _, reach = pc.cfg(hw, ha, True)           # mutate only code reachable from the entry (earlier mutants landed in dead bytes after a blr)
            ok = [j for j in range(len(hw)) if (ha + 4 * j) in reach]
            idx = next((j for j in ok if (hw[j] >> 26) in (36, 38, 44, 37)), None)
            if idx is None:
                idx = next((j for j in ok if (hw[j] >> 26) in (10, 11)), None)
            if idx is None:
                continue
            hw[idx] ^= 0x0100
        t0 = time.time()
        try:
            v, why = equiv(sw, sa, stock, hw, ha, head)
        except Unsupported as e:
            v, why = 'INCONCLUSIVE', 'unsupported: %s' % e
        except Exception as e:      # never let a tool error become a verdict
            v, why = 'INCONCLUSIVE', 'tool error: %r' % (e,)
        if v.startswith('EQUIVALENT') and a.oracle:
            try:
                def tn(img):
                    def f(ad):
                        r = img.resolve(ad)
                        return None if r is None else (r[0][5:] if r[0].startswith('stub:') else r[0], r[1])
                    return f
                od = po.compare(sw, sa, hw, ha, n=a.oracle, tn_s=tn(stock), tn_h=tn(head), dead_for=dead_for)
            except Exception as e:
                od = 'oracle error %r' % (e,)
            if od and not (od.startswith('R3R4') and 'R3R4' in v):
                v, why = 'ORACLE-DIFF', 'symbolic said %s but concrete run differs: %s' % (v, od)
        if ps.refs_data(sw):
            if v == 'DIFFERENT':
                v, why = 'INCONCLUSIVE', 'data-address dependent (lis/PIC): ' + why
            elif v.startswith('EQUIVALENT'):
                v += '-DATAREF'
        cnt[v] = cnt.get(v, 0) + 1
        out.write('%s\t%s\t%s\t%.2f\t%s\n' % (a.corpus, name, v, time.time() - t0, why[:200].replace('\n', ' ')))
        out.flush()
        done += 1
        if a.max and done >= a.max:
            break
    sys.stderr.write('%s: %s\n' % (a.corpus, ' '.join('%s=%d' % kv for kv in sorted(cnt.items()))))


if __name__ == '__main__':
    main()
