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
import argparse, os, sys, time, collections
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
        self.bound = False

    def clone(self):
        s = CState.__new__(CState)
        s.r, s.cr, s.ca, s.M = list(self.r), list(self.cr), self.ca, self.M
        s.loads, s.stores, s.cond = list(self.loads), list(self.stores), list(self.cond)
        s.lr, s.ctr, s.events, s.visits, s.bound = self.lr, self.ctr, list(self.events), dict(self.visits), self.bound
        return s


SP0 = z3.BitVec('r1', 32)
ARGS0 = {'_abort': 0, 'abort': 0, '___cxa_get_globals_fast': 0, '___cxa_get_globals': 0, '__Unwind_Resume': 1, '_free': 1, '_malloc': 1, '_memcpy': 3, '_memmove': 3, '_memset': 3, '_memcmp': 3, '_strlen': 1, '_strcmp': 2, '_pthread_mutex_lock': 1, '_pthread_mutex_unlock': 1}


def dead(name):
    if name in ARGS0: return set(range(3 + ARGS0[name], 11))
    return S.dead_for(name)


def scratch(a):
    # below the initial r1 (own frame, callee frames) plus the 24-byte linkage area at the initial r1 (back chain, CR, LR save slot: written only so this function can save LR)
    return z3.And(z3.ULT(a, SP0 + bv(24)), z3.UGE(a, SP0 - bv(0x100000)))


_load0, _store0 = S.load, S.store


def _guard(s, addr, n):
    # ABI assumption (recorded in the doc): a memory access through a pointer that is NOT a constant offset from the initial r1 never touches this function's own frame/below
    d = z3.simplify(addr - SP0)
    if not z3.is_bv_value(d): s.cond.append(z3.Not(z3.Or(scratch(addr), scratch(addr + bv(n - 1)))))


def load_g(s, addr, n, signed=False):
    _guard(s, addr, n); return _load0(s, addr, n, signed)


def store_g(s, addr, n, v):
    _guard(s, addr, n); return _store0(s, addr, n, v)


S.load, S.store = load_g, store_g


def post_event(s, k):
    """havoc everything a callee may change; results are shared per event index k (valid because the event inputs are proved equal)"""
    for i in (0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12):
        s.r[i] = z3.BitVec('ev%d_r%d' % (k, i), 32)
    for f in (0, 1, 5, 6, 7):
        for j in range(3):
            s.cr[4 * f + j] = z3.Bool('ev%d_cr%d' % (k, 4 * f + j))
    s.ca = z3.Bool('ev%d_ca' % k)
    s.lr = z3.BitVec('ev%d_lr' % k, 32)
    Mp = z3.Array('ev%d_M' % k, z3.BitVecSort(32), z3.BitVecSort(8))
    x = z3.BitVec('x_ev%d' % k, 32)
    s.M = z3.Lambda([x], z3.If(scratch(x), z3.Select(s.M, x), z3.Select(Mp, x)))


def step_c(s, w, pc, nxt_idx):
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
            raise U('mtcrf')
        if xo == 19:    # mfcr
            raise U('mfcr')
    S.step(s, w, pc, nxt_idx)


def runc(words, start, img, S0, K):
    n = len(words); end = start + 4 * n
    out, work = [], [(S0.clone(), 0, 0)]
    npaths = 0
    while work:
        s, i, steps = work.pop()
        if steps > 1500: raise U('too long')
        if len(out) + len(work) > 80: raise U('path explosion')
        if i >= n: raise U('falls off the end')
        pc = start + 4 * i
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
                k = len(s.events)
                s.events.append((nm, [s.r[j] for j in range(3, 11)], s.M, 'call'))
                post_event(s, k); work.append((s, i + 1, steps + 1)); continue
            if start <= tgt < end: goto(s, tgt)
            else:
                r = img.resolve(tgt)
                if r is None: raise U('unresolved tail target')
                nm = r[0][5:] if r[0].startswith('stub:') else r[0]
                if r[1] != 0: raise U('tail into the middle of %s' % nm)
                k = len(s.events)
                s.events.append((nm, [s.r[j] for j in range(3, 11)], s.M, 'tail'))
                post_event(s, k); out.append((s, ('ret',)))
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
                if r is None or r[1] != 0: raise U('conditional tail target unresolved')
                nm = r[0][5:] if r[0].startswith('stub:') else r[0]
                t = s.clone()
                if c is not None: t.cond.append(c)
                k = len(t.events); t.events.append((nm, [t.r[j] for j in range(3, 11)], t.M, 'tail')); post_event(t, k); out.append((t, ('ret',)))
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
            if xo == 16 and not (w & 1):
                c = S.bo_cond(s, w)
                if c is None: out.append((s, ('ret',)))
                else:
                    t = s.clone(); t.cond.append(c); out.append((t, ('ret',)))
                    f = s; f.cond.append(z3.Not(c)); work.append((f, i + 1, steps + 1))
                continue
            if xo == 528 and (w & 1) and ((w >> 21) & 31) == 20:      # bctrl: indirect call; target value is compared as an event input
                k = len(s.events)
                s.events.append(('<indirect>', [s.ctr] + [s.r[j] for j in range(3, 11)], s.M, 'call'))
                post_event(s, k); work.append((s, i + 1, steps + 1)); continue
            raise U('op19 xo %d' % xo)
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


def check_pair_c(a, b, oa, ob, T=8000):
    # 1. same event structure
    ea, eb = a.events, b.events
    joint = [*a.cond, *b.cond]
    def sat(extra):
        sl = z3.Solver(); sl.set('timeout', T); sl.add(*joint, *extra); return sl.check(), sl
    if oa[0] != ob[0] or len(ea) != len(eb) or any(x[0] != y[0] for x, y in zip(ea, eb)) or (oa[0] == 'tail' and oa[1] != ob[1]):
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
    # 3. final state (shared results make the post-call states comparable); reuse the leaf checker's observation set
    return S.check_pair(a, b, oa if oa[0] != 'bound' else ('ret',), ob if ob[0] != 'bound' else ('ret',), T)


def equiv_c(sw, sa, simg, hw, ha, himg, K):
    R0 = [z3.BitVec('r%d' % i, 32) for i in range(32)]
    CR0 = [z3.Bool('cr%d' % i) for i in range(32)]
    for f in range(8): CR0[4 * f + 3] = z3.BoolVal(False)
    M0 = z3.Array('M0', z3.BitVecSort(32), z3.BitVecSort(8))
    mk = lambda: CState('s', R0, CR0, M0, z3.Bool('ca'))
    s0 = mk(); s0.lr = z3.BitVec('lr0', 32); s0.ctr = z3.BitVec('ctr0', 32)
    base = [z3.UGE(SP0, bv(0x200000)), z3.ULE(SP0, bv(0xffff0000)), (SP0 & bv(15)) == bv(0)]
    s0.cond.extend(base)
    h0 = mk(); h0.lr = s0.lr; h0.ctr = s0.ctr
    A = runc(sw, sa, simg, s0, K); B = runc(hw, ha, himg, h0, K)
    for x, _ in A + B:
        es = stack_escape(x)
        if es: return 'UNKNOWN', 'stack address escapes to a callee: ' + es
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
            if r[0] == 'DIFF': return 'DIFFERENT', r[1]
            unk = r[1]
    if unk: return 'UNKNOWN', unk
    if bounded:
        return 'EQUIVALENT-BOUNDED(%d)' % K, 'loop bound reached on some paths; remaining paths compared'
    return {'EQ': 'EQUIVALENT', 'EQ-R3R4': 'EQUIVALENT-EXCEPT-R3R4', 'EQ-LOADS': 'EQUIVALENT-MODULO-LOADS', 'EQ-TAILARGS': 'EQUIVALENT-EXCEPT-TAILARGS-R6-R10'}[verdict], ''


def callees(words, start, img):
    out = []
    for i, w in enumerate(words):
        pc = start + 4 * i
        if (w >> 26) == 18 and (w & 1):
            _, t, _ = ps.decode_branch(w, pc)
            if t != pc + 4:
                r = img.resolve(t)
                out.append((r[0][5:] if r and r[0].startswith('stub:') else (r[0] if r else '%x' % t), bool(r and r[0].startswith('stub:'))))
        elif (w >> 26) == 19 and ((w >> 1) & 0x3ff) == 528 and (w & 1): out.append(('<indirect>', False))
    return out


def main():
    ap = argparse.ArgumentParser()
    for x in ('corpus', 'ledger', 'stock', 'head', 'nm'): ap.add_argument('--' + x, required=True)
    ap.add_argument('--only', nargs='*'); ap.add_argument('--list'); ap.add_argument('--k', type=int, default=3)
    ap.add_argument('--mutate', action='store_true'); ap.add_argument('--out'); ap.add_argument('--states')
    a = ap.parse_args()
    rows = {}; order = []; states = {}
    for ln in open(a.ledger):
        p = ln.rstrip('\n').split('\t')
        if len(p) >= 6 and not ln.startswith('#') and p[0] == a.corpus:
            rows[p[1]] = (int(p[2], 16), int(p[3])); order.append(p[1]); states[(p[0], p[1])] = p[5]
    stock, head = ps.Img(a.stock), ps.Img(a.head)
    nm = ps.load_nm(a.nm)
    ht = head.text[0]; hlo, hhi = ht['addr'], ht['addr'] + ht['size']
    addrs = sorted({x[0] for x in nm if hlo <= x[0] < hhi})
    nxt = {addrs[i]: (addrs[i + 1] if i + 1 < len(addrs) else hhi) for i in range(len(addrs))}
    hfun = {}
    for ad, ty, name in nm:
        if ty in ('t', 'T') and hlo <= ad < hhi: hfun.setdefault(name, ad)
    head.set_funcs([(ad, nxt[ad], name) for name, ad in hfun.items()])
    stock.set_funcs([(ad, ad + sz, name) for name, (ad, sz) in rows.items()])
    import proof_arity as pa
    S.ARITY = (pa.Arity(stock, None), pa.Arity(head, None), pa)
    want = a.only or ([l.split()[0] for l in open(a.list)] if a.list else order)
    out = open(a.out, 'w') if a.out else sys.stdout
    out.write('#corpus\tfunction\tverdict\tseconds\tcallees\tcallee_condition\tdetail\n')
    cnt = collections.Counter()
    for name in want:
        if name not in rows or name not in hfun: continue
        sa, ssz = rows[name]; ha = hfun[name]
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
        try: v, why = equiv_c(sw, sa, stock, hw, ha, head, a.k)
        except U as e: v, why = 'UNKNOWN', 'unsupported: %s' % e
        except Exception as e: v, why = 'UNKNOWN', 'tool error: %r' % (e,)
        cl = callees(sw, sa, stock)
        conds = []
        for c, isimp in cl:
            if c == '<indirect>': conds.append('indirect call target compared by value'); continue
            conds.append(('import %s: identical stub semantics' % c) if isimp else '%s=%s' % (c, states.get((a.corpus, c), '?')))
        if ps.refs_data(sw) and v.startswith('EQUIVALENT'): v += '-DATAREF'
        if ps.refs_data(sw) and v == 'DIFFERENT': v, why = 'UNKNOWN', 'data-address dependent (lis/PIC): ' + why
        cnt[v.split(':')[0]] += 1
        out.write('%s\t%s\t%s\t%.2f\t%s\t%s\t%s\n' % (a.corpus, name, v, time.time() - t0, ','.join(sorted({c for c, _ in cl})), '; '.join(sorted(set(conds))), why[:260].replace('\n', ' ')))
        out.flush()
    sys.stderr.write('%s: %s\n' % (a.corpus, dict(cnt)))


if __name__ == '__main__':
    main()
