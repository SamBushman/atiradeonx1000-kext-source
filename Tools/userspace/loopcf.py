#!/usr/bin/env python3
"""loopcf.py (fork F, Dec 19): loop-aware closed-form comparison on top of callflow.
usage: loopcf.py LINES.tsv OUT.tsv   (LINES = closed75_loopphi_for_F_dec19.tsv: corpus,row,site,callee_or_loop,class,undecided_by,evidence)

For every row of LINES, both images are analysed as in callflow.  Then, per natural loop (header h, latches, body), a second Analyzer run starts at h with a unique atom per register
(('lv', h, reg)) and the body only; its phi table gives, per register, the exact back-edge update forms (not merged by init as in callflow).  A register is
  invariant (no update), affine (single update phi + c) -> value at iteration k = init + c*K, or open.
Call-site argument forms inside a loop are rewritten with these closed forms (K = ('k', n), n the id of the paired loop), single-term lin over sel is distributed
(selector->value map), and the stock/head sites are compared with callflow.compare_sites on the rewritten forms, for head alignment shifts delta in -1..1.
Exit predicates (compare + branch, or bdnz count) of the paired loops are compared after the same alignment.
Result per line: a = closed forms equal (and exit predicate equal when both loops have a closed one); u = cannot show equality; D = closed forms on both sides, not equal, no alignment reconciles."""
import sys, re, collections, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import callflow as cf
from callflow import C, TOP, UNDEF, isc, lin_combine, lin_scale, mk_lin, mksel, mkop, fmt, ARGR, ARGF

def block_of(A, a):
    best = None
    for l in A.blocks:
        if l <= a and (best is None or l > best): best = l
    return best

def find_loops(A):
    g = A.gedges; hdr = collections.defaultdict(set)
    for b, ss in g.items():
        for s in ss:
            if s <= b and cf.reaches(g, s, b): hdr[s].add(b)
    loops = []
    for h, lat in hdr.items():
        body = set()
        for n in A.blocks:
            # n in body iff reachable from h and reaches a latch without passing through h
            if not cf.reaches(g, h, n): continue
            seen = {n}; st = [n]; ok = False
            while st and not ok:
                x = st.pop()
                if x in lat: ok = True; break
                for y in g.get(x, ()):
                    if y != h and y not in seen: seen.add(y); st.append(y)
            if ok or n == h: body.add(n)
        loops.append((h, frozenset(lat), frozenset(body)))
    return loops

def unwrap_phi(v):
    return v[1] if isinstance(v, tuple) and v and v[0] == 'phi' else v

def rebuild(v, f):
    """bottom-up rebuild applying f to leaves (tuples with tag lv/phi handled by f) and re-normalising lin/sel."""
    if isinstance(v, frozenset): return frozenset(rebuild(x, f) for x in v)
    if not isinstance(v, tuple) or not v: return v
    r = f(v)
    if r is not None: return r
    if v[0] == 'lin':
        acc = C(v[1])
        for t, k in v[2]:
            acc = lin_combine(acc, lin_scale(rebuild(t, f), k))
        return distribute(acc)
    if v[0] == 'sel':
        return distribute(mksel(frozenset(rebuild(x, f) for x in v[1])))
    if v[0] == 'op':
        args = [rebuild(x, f) if isinstance(x, tuple) else x for x in v[2:]]
        if all(isinstance(x, tuple) for x in args): return mkop(v[1], *args)
        return ('op', v[1]) + tuple(args)
    return tuple(rebuild(x, f) if isinstance(x, (tuple, frozenset)) else x for x in v)

def distribute(v):
    """lin c (sel S * k) -> sel{c + k x}"""
    if isinstance(v, tuple) and v and v[0] == 'lin' and len(v[2]) == 1 and isinstance(v[2][0][0], tuple) and v[2][0][0][0] == 'sel':
        S, k = v[2][0]; c = v[1]
        return mksel(frozenset(distribute(lin_combine(C(c), lin_scale(x, k))) for x in S[1]))
    return v

class LoopInfo:
    pass

def loop_summary(A, img, resolver, h, lat, body, entry_state, K):
    """sub-run from h over the body window; returns (closed dict reg->(init, step|None|'inv'), sub analyzer, atoms)"""
    hi = max(max(A.blocks[b]) for b in body if A.blocks.get(b)) + 4
    sub = cf.Analyzer(img, resolver); sub.keep_sp = True
    st = cf.State()
    atoms = {}
    for r in ARGR + ARGF + ['r%d' % i for i in range(0, 32)] + ['f%d' % i for i in range(0, 32)]:
        if r == 'r1': st.r[r] = entry_state.r.get('r1', ('sp', 0)); continue
        if r in entry_state.r:
            a = ('lv', h, r); st.r[r] = a; atoms[a] = r
    for k, v in entry_state.mem.items():
        a = ('lvm', h, k); st.mem[k] = a; atoms[a] = ('mem', k)
    st.fresh = set(entry_state.fresh)
    saved = (dict(cf.PHIU), dict(cf.TOPWHY))
    try:
        sub.run(h, hi, init_from=st)
    finally:
        pass
    return sub, atoms

def closed_forms(sub, atoms, entry_state, h, K):
    """per atom: closed value at iteration k: invariant -> init; affine (single update phi + c) -> init + c*K; otherwise a recurrence ('iter', K, init, frozenset(update forms with the atom's own phi -> ('x',) and other loop phis -> their closed form or ('xref', init)))"""
    cf_ = {}; inits = {}; upd = {}
    for a, r in atoms.items():
        if isinstance(r, tuple): init = unwrap_phi(entry_state.mem.get(r[1]))
        else: init = unwrap_phi(entry_state.r.get(r))
        inits[a] = init
        if init is None: cf_[a] = None; continue
        U = sub.phiu.get(a)
        if not U: cf_[a] = init; continue
        upd[a] = U
        if len(U) == 1:
            u = next(iter(U)); ph = ('phi', a)
            if u == ph: cf_[a] = init; continue
            if isinstance(u, tuple) and u and u[0] == 'lin' and len(u[2]) == 1 and u[2][0][0] == ph and u[2][0][1] == 1:
                cf_[a] = lin_combine(init, lin_scale(K, cf.s32(u[1])))
    for a, U in upd.items():
        if a in cf_ or inits[a] is None: continue
        ph = ('phi', a); steps = set()
        for u in U:
            if u == ph: steps.add(0)
            elif isinstance(u, tuple) and u and u[0] == 'lin' and len(u[2]) == 1 and u[2][0][0] == ph and u[2][0][1] == 1: steps.add(cf.s32(u[1]))
            else: steps = None; break
        if steps is not None:
            cf_[a] = lin_combine(inits[a], ('cum', K, frozenset(steps)))   # translation-invariant: init + running sum of per-iteration steps chosen along the path
            continue
        def f(x, a=a):
            if x[0] == 'phi' and isinstance(x[1], tuple) and x[1] and x[1][0] in ('lv', 'lvm'):
                if x[1] == a: return ('x',)
                c = cf_.get(x[1])
                return c if c is not None else ('xref', fmt(inits.get(x[1])))
            if x[0] in ('lv', 'lvm'):
                c = cf_.get(x); return c if c is not None else ('xref', fmt(inits.get(x)))
            return None
        try: cf_[a] = ('iter', K, inits[a], frozenset(rebuild(u, f) for u in U))
        except Exception: cf_[a] = None
    return cf_

def subst_closed(v, cmap, tainted, sub=None):
    def f(x):
        if x[0] == 'phi' and isinstance(x[1], tuple) and x[1] and x[1][0] in ('lv', 'lvm'):
            c = cmap.get(x[1], None)
            if c is None: tainted.add(x[1]); return x
            return c
        if x[0] in ('lv', 'lvm'):
            c = cmap.get(x, None)
            if c is None: tainted.add(x); return x
            return c
        if x[0] == 'phi' and sub is not None and x[1] in sub.phiu:
            # phi of a value derived inside the body: the result of an inner loop (or a join of one): compare structurally, init + update set per this loop context
            init = rebuild(x[1], f)
            U = sub.phiu[x[1]]
            def g(y, x=x):
                if y == x: return ('x',)
                return f(y)
            try: return ('iterres', init, frozenset(rebuild(u, g) for u in U))
            except Exception: return None
        return None
    return rebuild(v, f)

def has_open(v, strict=False):
    if isinstance(v, frozenset): return any(has_open(x, strict) for x in v)
    if not isinstance(v, tuple) or not v: return False
    if v[0] in ('phi', 'lv', 'lvm') or v == TOP: return True
    return any(has_open(x, strict) for x in v if isinstance(x, (tuple, frozenset)))

def shift_k(v, K, d):
    if d == 0: return v
    def f(x):
        if x == K: return lin_combine(K, C(d))
        return None
    return rebuild(v, f)

GSYM = {}
def gsym_norm(img, v):
    """data-symbol address constants and loads of a pointer cell holding one -> ('gsym', name) (stock computes &sym directly, the rebuilt image loads it from a pointer slot)"""
    key = id(img)
    if key not in GSYM: GSYM[key] = {a: cf.canon(n) for a, n in img.dsyms}
    tab = GSYM[key]
    def f(x):
        if x[0] == 'res' and len(x) >= 4 and isinstance(x[1], tuple) and x[1] and x[1][0] == 'fn':
            return ('res', ('fn', re.sub(r'_(?:[0-9a-f]{8}|[0-9a-f]{5,6})$', '', x[1][1]).replace('$LDBLStub', '')), 0) + tuple(rebuild(y, f) if isinstance(y, (tuple, frozenset)) else y for y in x[3:])   # call result: args hash ignored (compared at the site that made the call)
        if x[0] == 'op' and x[1] == 'and' and len(x) == 4:
            for m_, y_ in ((x[2], x[3]), (x[3], x[2])):
                if isinstance(m_, tuple) and m_ and m_[0] == 'c' and isinstance(y_, tuple) and y_ and y_[0] == 'ld' and len(y_) >= 4 and y_[3] in (1, 2) and m_[1] == (0xff if y_[3] == 1 else 0xffff):
                    return rebuild(y_, f)      # a zero-extending byte/half load masked to its own width
        if x[0] == 'c' and x[1] in tab: return ('gsym', tab[x[1]])
        if x[0] == 'ld' and len(x) >= 4 and isinstance(x[1], tuple) and x[1][0] == 'c' and x[2] == 0 and x[3] == 4:
            try:
                w = img.read(x[1][1], 4)
                if w:
                    a = int.from_bytes(w, 'big')
                    if a in tab: return ('gsym', tab[a])
            except Exception: pass
        return None
    return rebuild(v, f)

def site_closed(A, img, resolver, loops, site, kid, cache, entries):
    """returns dict reg->form with loop atoms replaced (unclosed ones -> ('open', ..)), the innermost loop, and the set of open atoms"""
    b = block_of(A, site.addr)
    inner = [L for L in loops if b in L[2]]
    def norm(regs):
        return {r: (gsym_norm(img, v) if isinstance(v, (tuple, frozenset)) else v) for r, v in regs.items()}
    if not inner: return norm(site.regs), None, set()
    L = min(inner, key=lambda L: len(L[2]))
    h = L[0]
    if h not in cache:
        K = ('k', kid(h))
        st0 = A.entry[h]
        try:
            sub, atoms = loop_summary(A, img, resolver, h, L[1], L[2], st0, K)
            cm = closed_forms(sub, atoms, st0, h, K)
            cache[h] = (sub, cm, K, atoms)
        except Exception as e:
            cache[h] = None
    if cache[h] is None: return {r: ('open', 'subrun', site.addr, r) for r in site.regs}, L, {'sub-run failed'}
    sub, cm, K, atoms = cache[h]
    ss = sub.sites.get(site.addr)
    if ss is None: return {r: ('open', 'nosite', site.addr, r) for r in site.regs}, L, {'site not in sub-run'}
    allt = set(); regs = {}
    for r, v in ss.regs.items():
        taint = set(); nv = subst_closed(v, cm, taint, sub)
        if taint or has_open(nv, True): regs[r] = ('open', fmt(v)[:60], site.addr, r); allt |= {str(x[0:1]) for x in taint} or {'open'}
        else: regs[r] = gsym_norm(img, nv)
    return regs, L, allt

REL = {'beq': 'eq', 'bne': 'ne', 'blt': 'lt', 'bge': 'ge', 'bgt': 'gt', 'ble': 'le', 'bnl': 'ge', 'bng': 'le'}
SWAP = {'eq': 'eq', 'ne': 'ne', 'lt': 'gt', 'gt': 'lt', 'le': 'ge', 'ge': 'le'}
NEG = {'eq': 'ne', 'ne': 'eq', 'lt': 'ge', 'ge': 'lt', 'gt': 'le', 'le': 'gt'}

def exit_preds(A, cache_entry, body_blocks):
    """exit predicates of the loop from the sub-run: list of (kind, rel, diff-form) for conditional branches that leave the body; None if some exit is unanalysable"""
    sub, cm, K, atoms = cache_entry
    out = []; bad = False
    bodyaddr = set()
    for b in body_blocks:
        bodyaddr |= set(A.blocks.get(b, ()))
    for a, (m, o, cmpf, ctr, t, nxt) in sub.brc.items():
        if a not in bodyaddr: continue
        tin = t in bodyaddr
        nin = nxt in bodyaddr
        if tin and nin: continue            # both stay inside
        mb = re.sub(r'[+-]$', '', m)
        taken_exits = not tin
        if mb.startswith('bdnz'):
            if mb in ('bdnz', 'bdnzf', 'bdnzt'):
                taint = set(); cv = subst_closed(ctr, cm, taint) if ctr is not None else None
                if cv is None or taint: bad = True; continue
                out.append(('ctr', 'bdnz', cv, taken_exits))
            else: bad = True
            continue
        if mb in ('b', 'bl', 'bctr', 'bctrl', 'blr'): continue
        rel = REL.get(mb)
        if rel is None or cmpf is None: bad = True; continue
        cmn, cr, l, r = cmpf
        if len(o) == 2 and o[0] != cr: bad = True; continue
        taint = set(); l2 = subst_closed(l, cm, taint); r2 = subst_closed(r, cm, taint)
        if taint or has_open(l2) or has_open(r2): bad = True; continue
        exit_rel = rel if taken_exits else NEG[rel]
        l2 = gsym_norm(A.img, l2); r2 = gsym_norm(A.img, r2)
        d1 = lin_combine(l2, r2, -1); d2 = lin_combine(r2, l2, -1)
        kind = ('u' if cmn in ('cmplw', 'cmplwi') else 'f' if cmn.startswith('f') else 's')
        out.append((kind, exit_rel, d1, d2))
    return out, bad

def canon_pred(p, K, d):
    if p[0] == 'ctr': return ('ctr', cf.fmt(p[2]), p[3])
    kind, rel, d1, d2 = p
    c1 = (kind, rel, cf.fmt(shift_k(d1, K, d))); c2 = (kind, SWAP[rel], cf.fmt(shift_k(d2, K, d)))
    return min(c1, c2, key=lambda c: c[2])

RESULTS = {}   # (corp,row) -> dict

def mkproxy(site, regs):
    p = cf.Site(site.addr, site.callee, False)
    p.__dict__.update(site.__dict__); p.regs = regs
    return p

def hook(corp, name, S, H, AS_, AH_, Sa, Ha, sres, hres):
    res = {'sites': [], 'loops': {}, 'note': ''}
    RESULTS[(corp, name)] = res
    try:
        LS = find_loops(AS_); LH = find_loops(AH_)
    except Exception as e:
        res['note'] = 'loop find failed %r' % e; return
    res['nloops'] = (len(LS), len(LH))
    # pair sites by callee, greedy on original diffs (same as pair_function)
    bys = collections.defaultdict(list); byh = collections.defaultdict(list)
    for s in Sa: bys[cf.callee_key(s.callee)].append(s)
    for s in Ha: byh[cf.callee_key(s.callee)].append(s)
    pairs = []
    for k in sorted(set(bys) | set(byh)):
        a = sorted(bys.get(k, []), key=lambda x: x.addr); b = sorted(byh.get(k, []), key=lambda x: x.addr); used = set()
        for s in a:
            best = None
            for j, h in enumerate(b):
                if j in used: continue
                d = cf.compare_sites(s, h); sc = (sum(1 for x in d if x[0] in ('VALUE', 'FPCLASS')), len(d))
                if best is None or sc < best[0]: best = (sc, j, d)
            if best is not None: used.add(best[1]); pairs.append((s, b[best[1]], best[2]))
            else: res['sites'].append((s.addr, None, 'unpaired-stock', k))
        for j, h in enumerate(b):
            if j not in used: res['sites'].append((None, h.addr, 'unpaired-head', k))
    # loop pairing via site pairs
    lp = {}; lph = {}
    for s, h, d in pairs:
        bs = block_of(AS_, s.addr); bh = block_of(AH_, h.addr)
        ins_ = [L for L in LS if bs in L[2]]; inh = [L for L in LH if bh in L[2]]
        if ins_ and inh:
            a = min(ins_, key=lambda L: len(L[2]))[0]; b = min(inh, key=lambda L: len(L[2]))[0]
            if a not in lp and b not in lph: lp[a] = b; lph[b] = a
    ids = {}
    for i, a in enumerate(sorted(lp)): ids[('s', a)] = i; ids[('h', lp[a])] = i
    nxt = [len(ids)]
    def kidS(h):
        if ('s', h) not in ids: ids[('s', h)] = nxt[0]; nxt[0] += 1
        return ids[('s', h)]
    def kidH(h):
        if ('h', h) not in ids: ids[('h', h)] = nxt[0]; nxt[0] += 1
        return ids[('h', h)]
    cS = {}; cH = {}
    per_loop = collections.defaultdict(list)
    sitecl = []
    for s, h, d0 in pairs:
        rs, Ls, ts = site_closed(AS_, S, sres, LS, s, kidS, cS, None)
        rh, Lh, th = site_closed(AH_, H, hres, LH, h, kidH, cH, None)
        key = (Ls[0] if Ls else None, Lh[0] if Lh else None)
        K = ('k', ids.get(('s', Ls[0]))) if Ls and ('s', Ls[0]) in ids else None
        best = None
        for dl in (0, 1, -1):
            rh2 = {r: (shift_k(v, K, dl) if K is not None and isinstance(v, (tuple, frozenset)) else v) for r, v in rh.items()}
            P = mkproxy(s, rs); Q = mkproxy(h, rh2)
            d = cf.compare_sites(P, Q)
            sc = (len(d), abs(dl))
            if best is None or sc < best[0]: best = (sc, dl, d)
        sitecl.append((s, h, d0, best[2], best[1], ts | th, key, Ls, Lh))
        if Ls: per_loop[key].append(best[1])
    res['pairs'] = [(s.addr, h.addr, [(x[0], x[1], cf.fmt(x[2]), cf.fmt(x[3])) for x in d0], [(x[0], x[1], cf.fmt(x[2]), cf.fmt(x[3])) for x in dn], dl, sorted(map(str, tt))[:2], key) for s, h, d0, dn, dl, tt, key, Ls, Lh in sitecl]
    # exit predicates per paired loop
    for a, b in lp.items():
        try:
            cs = cS.get(a); ch = cH.get(b)
            if cs is None or ch is None: res['loops'][(a, b)] = 'no closed form'; continue
            Ls = next(L for L in LS if L[0] == a); Lh = next(L for L in LH if L[0] == b)
            ps, bs_ = exit_preds(AS_, cs, Ls[2]); ph, bh_ = exit_preds(AH_, ch, Lh[2])
            K = cs[2]
            dls = set(per_loop.get((a, b), [0])) or {0}
            dl = min(dls, key=abs)
            sset = sorted(canon_pred(p, K, 0) for p in ps); hset = sorted(canon_pred(p, K, dl) for p in ph)
            res['loops'][(a, b)] = {'delta': dl, 'stock_exits': sset, 'head_exits': hset, 'bad': (bs_, bh_), 'equal': (not bs_ and not bh_ and sset == hset and bool(sset))}
        except Exception as e:
            res['loops'][(a, b)] = 'exit analysis failed %r' % e

def run(linesf, rows_filter=None):
    lines = [l.rstrip('\n').split('\t') for l in open(linesf)][1:]
    rows = set((l[0], l[1]) for l in lines)
    if rows_filter: rows = set(r for r in rows if r[1] in rows_filter)
    cf.ROWSET = rows; cf.ROWHOOK = hook
    W = os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/')
    sys.argv = ['callflow.py', '--all', '--pairmap', os.path.expanduser('~/wt_perf_p2/Userspace/callflow_dec19/rev10/PAIRMAP.tsv'), '--true-extent', W + 'extent_all.tsv', '--out', '/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad/lp_scratch/x_ALL.tsv']
    os.makedirs('/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad/lp_scratch', exist_ok=True)
    cf.main()
    return lines

def classify(lines):
    out = []
    for l in lines:
        c, r, site, callee, cls, und, ev = (l + [''] * 7)[:7]
        R = RESULTS.get((c, r))
        if R is None or 'pairs' not in R:
            out.append(l[:4] + ['u', und, 'loopcf: row not analysed ' + (R or {}).get('note', '')]); continue
        pairs = R['pairs']
        if site == 'phi':
            rel = [p for p in pairs if p[6][0] is not None or p[6][1] is not None]
        else:
            m = re.match(r'([0-9a-f]+)/([0-9a-f]+)', site)
            sa, ha = int(m.group(1), 16), int(m.group(2), 16)
            rel = [p for p in pairs if p[0] == sa or p[1] == ha]
        unp = [x for x in R['sites'] if x[2].startswith('unpaired')]
        if not rel: out.append(l[:4] + ['u', und, 'loopcf: no site pair found for the line']); continue
        resid = [p for p in rel if p[3]]
        if resid:
            p = resid[0]
            out.append(l[:4] + ['u', 'loopcf residual: ' + p[3][0][1] + ' ' + p[3][0][0], 'site %x/%x closed forms still differ/unresolved: stock %s | head %s (delta %d)' % (p[0], p[1], p[3][0][2][:80], p[3][0][3][:80], p[4])]); continue
        lpk = {p[6] for p in rel if p[6][0] is not None}
        ex = [R['loops'].get(k) for k in lpk]
        exok = all(isinstance(e, dict) and e['equal'] for e in ex) if ex else True
        deltas = sorted({p[4] for p in rel})
        if exok and not unp:
            out.append(l[:4] + ['a', '', 'loop-closed-form equal: %d site pair(s) have identical argument forms after closing loop-carried values (alignment delta %s)%s' % (len(rel), deltas, '; exit predicates equal' if ex else '; no loop exit involved')])
        else:
            why = 'exit predicate not shown equal: ' + '; '.join(('stock %s head %s' % (e['stock_exits'], e['head_exits']) if isinstance(e, dict) else str(e)) for e in ex)[:200] if not exok else 'unpaired sites in row: %d' % len(unp)
            out.append(l[:4] + ['u', 'exit/trip count', 'args closed-form equal at %d site pair(s) but %s' % (len(rel), why)])
    return out

if __name__ == '__main__':
    ARGS = list(sys.argv)
    lines = run(ARGS[1], set(ARGS[3:]) or None)
    rows = classify([l for l in lines if not ARGS[3:] or l[1] in ARGS[3:]])
    open(ARGS[2], 'w').write('corpus\trow\tsite\tcallee_or_loop\tclass\tundecided_by\tevidence\n' + ''.join('\t'.join(x) + '\n' for x in rows))
    import collections
    print(collections.Counter(x[4] for x in rows))
