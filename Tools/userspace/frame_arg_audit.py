#!/usr/bin/env python3
"""frame_arg_audit.py - stock vs rebuilt call-site audit of frame-address pointer arguments (fork G, Dec 19, #371 class).

Class: a pointer argument that is a frame address (addi rX,r1,imm) points INTO a frame object in stock (e.g. sp+0x9c inside the 36-byte ilInstC
object memset at sp+0x8c: the callee writes a field of the record); in the rebuilt corpus the same argument is a different local, so the field the
stock code filled stays unwritten (#371 fragmentTranslateDsl; #358 is the same family).

usage: frame_arg_audit.py CORPUS_DIR STOCK.dis HEAD.dis OUT_PREFIX
  CORPUS_DIR  Userspace/<corpus>/ppc  (function list: '/* name @ 0xADDR (N bytes) */' comments = stock address/size per function)
  STOCK.dis   otool -tV of the stock binary (stripped: addresses only)   HEAD.dis  otool -tV of the rebuilt image (symbols)
Per function (both sides): forward register scan (addi rX,r1,imm ; mr/or ; li) up to the next bl, args r3..r10, giving per call
(callee, occurrence-index, argreg) -> sp+imm / const. Objects = memset/bzero frame regions in the stock function (sp+imm, size).
Flags (strong): a stock arg lies INSIDE a memset object but not at its base (embedded field address) and the matching head arg
(same callee/occurrence/argreg) is not at the same offset inside the head's matching memset object (k-th memset <-> k-th memset), or is not a
frame address at all. Weak: two frame-address args of ONE call whose distance differs between stock and head (separate locals vs one object).
Writes OUT_PREFIX.strong.tsv, OUT_PREFIX.weak.tsv and prints counts."""
import re, sys, os, collections

CALLEE_MEMSET = ('_memset', 'memset', '_bzero', 'bzero')

def parse_corpus(d):
    fl = {}
    pat = re.compile(r'^/\* (\S+) @ 0x([0-9a-fA-F]+) \((\d+) bytes\) \*/')
    for f in sorted(os.listdir(d)):
        if not f.startswith('part_') or not f.endswith('.c'):
            continue
        for ln in open(os.path.join(d, f), errors='replace'):
            m = pat.match(ln)
            if m:
                fl[m.group(1)] = (int(m.group(2), 16), int(m.group(3)))
    return fl

def read_dis(p):
    """-> list of (addr_or_None, label_or_None, mnemonic, operands, comment)"""
    out = []
    for ln in open(p, errors='replace'):
        ln = ln.rstrip('\n')
        if not ln or ln.startswith('/') or ln.startswith('(__'):
            continue
        if not ln.startswith('0') and ln.endswith(':'):
            out.append((None, ln[:-1], '', '', ''))
            continue
        parts = ln.split('\t')
        if len(parts) < 2 or not re.fullmatch(r'[0-9a-f]{8}', parts[0]):
            continue
        ops = ' '.join(parts[2:]) if len(parts) > 2 else ''
        com = ''
        if ';' in ops:
            ops, com = ops.split(';', 1)
        out.append((int(parts[0], 16), None, parts[1], ops.strip(), com.strip()))
    return out

def sint(s):
    s = s.strip()
    if s.startswith('__mh') or s.startswith('_'):
        return 0
    try:
        return int(s, 16) if s.lower().startswith(('0x', '-0x')) else int(s)
    except ValueError:
        return 0

def sp_off(v):
    """addi operands use unsigned 16-bit hex in otool: fold to signed"""
    v &= 0xffff
    return v - 0x10000 if v & 0x8000 else v

WRITES_NONE = re.compile(r'^(st|cmp|b|mt|sync|isync|eieio|dcb|icb|tw|nop|sc|dss|dst|mtfs|fcmp|lvx_never)')
def dest_of(mn, ops):
    if WRITES_NONE.match(mn) and not mn.startswith(('stwu',)):
        return None
    if mn.startswith(('stwu', 'stbu', 'sthu', 'stfsu', 'stfdu')):
        return None
    m = re.match(r'(r\d+)\s*,', ops)
    return m.group(1) if m else None

ACC = {'lwz': 4, 'stw': 4, 'lfs': 4, 'stfs': 4, 'lfd': 8, 'stfd': 8, 'lhz': 2, 'lha': 2, 'sth': 2, 'lbz': 1, 'stb': 1,
       'lwzu': 4, 'stwu': 4, 'lwbrx': 4}

def scan_function(insns, resolve, extra=None, tail=False):
    """insns: list of (addr,label,mn,ops,comment) of one function. returns list of calls.
    extra (dict, optional) is filled with: touched = {sp offset: width} of direct and derived-pointer accesses, stores = list of stored frame-address imms
    (addi rX,r1,imm then stw rX,d(rY) with rY any base), stackargs are merged into calls as args keys 20+k (k-th word at 0x38(r1))"""
    regs = {}
    calls = []
    pend_stack = {}
    if extra is not None:
        extra.setdefault('touched', {}); extra.setdefault('stores', [])
    occ = collections.Counter()
    for (addr, label, mn, ops, com) in insns:
        is_tail = False
        if tail and mn == 'b':
            tgt = ops.strip().split()[0] if ops.strip() else ''
            try:
                ta = int(tgt, 16)
                is_tail = not (insns[0][0] is not None and insns[0][0] <= ta <= insns[-1][0])
            except ValueError:
                is_tail = tgt != '' and not tgt.startswith('.')
        if is_tail or mn in ('bl', 'bla', 'bctrl', 'blrl'):
            if is_tail or mn == 'bl' or mn == 'bla':
                callee = resolve(ops.strip(), com)
            else:
                callee = '<indirect>'
            args = {}
            nm_ = callee.lstrip('_')
            maxr = 4 if nm_ in ('realloc', 'malloc', 'free', 'calloc') else 10
            for r in range(3, maxr + 1):
                v = regs.get('r%d' % r)
                if v is not None:
                    args[r] = v
            for off, v in pend_stack.items():
                args[20 + (off - 0x38) // 4] = v
            pend_stack = {}
            o = occ[callee]
            occ[callee] += 1
            calls.append((callee, o, args))
            for r in range(0, 13):
                regs.pop('r%d' % r, None)
            continue
        if extra is not None and mn in ACC:
            mm = re.match(r'(r\d+|f\d+),(\S+)\((r\d+)\)', ops)
            if mm:
                d = sp_off(sint(mm.group(2)))
                base = mm.group(3)
                if base == 'r1':
                    extra['touched'][d] = max(extra['touched'].get(d, 0), ACC[mn])
                    if mn in ('stw',) and 0x38 <= d < 0x80 and regs.get(mm.group(1)) and regs[mm.group(1)][0] == 'sp':
                        pend_stack[d] = regs[mm.group(1)]
                    if mn == 'stw' and regs.get(mm.group(1)) and regs[mm.group(1)][0] == 'sp' and not (0x38 <= d < 0x80):
                        extra['stores'].append(regs[mm.group(1)][1])
                elif regs.get(base) and regs[base][0] == 'sp':
                    o_ = regs[base][1] + d
                    extra['touched'][o_] = max(extra['touched'].get(o_, 0), ACC[mn])
                    if mn == 'stw' and regs.get(mm.group(1)) and regs[mm.group(1)][0] == 'sp':
                        extra['stores'].append(regs[mm.group(1)][1])
                elif mn == 'stw' and regs.get(mm.group(1)) and regs[mm.group(1)][0] == 'sp':
                    extra['stores'].append(regs[mm.group(1)][1])
        if mn == 'addi':
            m = re.match(r'(r\d+),(r\d+),(\S+)', ops)
            if m:
                rd, ra, imm = m.group(1), m.group(2), sint(m.group(3))
                if ra == 'r1':
                    regs[rd] = ('sp', sp_off(imm))
                    continue
                if ra == 'r0' or ra == '0':
                    regs[rd] = ('c', sp_off(imm))
                    continue
                v = regs.get(ra)
                if v is not None and v[0] == 'sp':
                    regs[rd] = ('sp', v[1] + sp_off(imm))
                    continue
            regs.pop(ops.split(',')[0], None)
            continue
        if mn == 'li':
            m = re.match(r'(r\d+),(\S+)', ops)
            if m:
                regs[m.group(1)] = ('c', sp_off(sint(m.group(2))))
                continue
        if mn in ('or', 'mr'):
            m = re.match(r'(r\d+),(r\d+),(r\d+)', ops)
            if m and m.group(2) == m.group(3):
                v = regs.get(m.group(2))
                if v is not None:
                    regs[m.group(1)] = v
                else:
                    regs.pop(m.group(1), None)
                continue
        d = dest_of(mn, ops)
        if d:
            regs.pop(d, None)
    return calls

def build_stock(corpus_fl, dis):
    by_addr = {}
    addrs = []
    for i, ins in enumerate(dis):
        if ins[0] is not None:
            by_addr[ins[0]] = i
    starts = {a: n for n, (a, s) in corpus_fl.items()}
    def resolve_factory():
        def resolve(op, com):
            m = re.search(r'symbol stub for:\s*(\S+)', com)
            if m:
                return m.group(1)
            try:
                a = int(op.split()[0], 16) if op else None
            except ValueError:
                return op.split()[0] if op else '?'
            if a in starts:
                return starts[a]
            return 'sub_%x' % a
        return resolve
    funcs = {}
    for n, (a, s) in corpus_fl.items():
        if a not in by_addr:
            continue
        i0 = by_addr[a]
        n_ins = max(1, s // 4)
        funcs[n] = dis[i0:i0 + n_ins]
    return funcs, resolve_factory()

def build_head(dis, known=None):
    funcs = {}
    alias = collections.defaultdict(list)
    cur = None
    for ins in dis:
        if ins[1] is not None and known is not None and cur is not None and ins[1] not in known and ('_' + ins[1]) not in known and ins[1].lstrip('_') not in known:
            continue
        if ins[1] is not None:
            cur = ins[1]
            funcs[cur] = []
            dm = demangle(cur)
            if dm:
                alias[dm].append(cur)
            continue
        if cur is not None:
            funcs[cur].append(ins)
    def resolve(op, com):
        m = re.search(r'symbol stub for:\s*(\S+)', com)
        if m:
            return m.group(1)
        op = op.strip()
        if re.fullmatch(r'0x[0-9a-f]+', op):
            return 'sub_' + op[2:]
        return op.split()[0] if op else '?'
    for k, v in alias.items():
        if len(v) == 1 and k not in funcs:
            funcs[k] = funcs[v[0]]
    return funcs, resolve

def demangle(lbl):
    m = re.match(r'^_?_Z(N?)K?', lbl)
    if not m:
        return None
    pos = m.end()
    names = []
    nested = bool(m.group(1))
    while pos < len(lbl):
        mm = re.match(r'(\d+)', lbl[pos:])
        if mm:
            ln = int(mm.group(1)); pos += len(mm.group(1))
            names.append(lbl[pos:pos + ln]); pos += ln
            if not nested:
                break
            continue
        mm = re.match(r'(C[0-4]|D[0-4])', lbl[pos:])
        if mm and nested:
            k = mm.group(1)
            names.append('deleting_dtor' if k == 'D0' else ('ctor' if k[0] == 'C' else 'dtor')); pos += 2
            continue
        break
    return '__'.join(names) if names else None

def extent_after(touched, x, cap=0x200):
    """bytes of contiguous touched frame bytes starting at x (gaps of <=0 bytes: strictly contiguous words)"""
    cover = set()
    for o, w in touched.items():
        for b in range(o, o + w):
            cover.add(b)
    n = 0
    while x + n in cover and n < cap:
        n += 1
    return n

def callee_reach(insns, reg):
    """max byte offset (+width) the function reads/writes through parameter register reg (r3..r10) directly or via mr copies, before the reg is redefined"""
    alias = {reg}; reach = 0; n = 0
    for (addr, label, mn, ops, com) in insns:
        n += 1
        if mn in ('or', 'mr'):
            m = re.match(r'(r\d+),(r\d+),(r\d+)', ops)
            if m and m.group(2) == m.group(3) and m.group(2) in alias:
                alias.add(m.group(1)); continue
        if mn in ACC or mn in ('lhzx',):
            m = re.match(r'(r\d+|f\d+),(\S+)\((r\d+)\)', ops)
            if m and m.group(3) in alias:
                d = sp_off(sint(m.group(2)))
                if d >= 0:
                    reach = max(reach, d + ACC.get(mn, 4))
        d_ = dest_of(mn, ops)
        if d_ and d_ in alias and mn not in ('or', 'mr'):
            alias.discard(d_)
        if not alias:
            break
    return reach

def norm(n):
    return n[1:] if n.startswith('_') else n

def objects(calls):
    objs = []
    for (callee, o, args) in calls:
        if norm(callee) in ('memset', 'bzero') and 3 in args and args[3][0] == 'sp':
            sz = None
            if norm(callee) == 'memset' and 5 in args and args[5][0] == 'c':
                sz = args[5][1]
            if norm(callee) == 'bzero' and 4 in args and args[4][0] == 'c':
                sz = args[4][1]
            if sz and sz > 0:
                objs.append((args[3][1], sz))
    return objs

def main():
    cdir, sdis, hdis, outp = sys.argv[1:5]
    fl = parse_corpus(cdir)
    sd = []
    for sp_ in sdis.split(','):
        sd += read_dis(sp_)
    s_funcs, s_res = build_stock(fl, sd)
    h_funcs, h_res = build_head(read_dis(hdis))
    strong, weak, bag, ext_ = [], [], [], []
    scanned = matched = 0
    for name in sorted(s_funcs):
        hf = h_funcs.get(name) or h_funcs.get('_' + name) or h_funcs.get(name.lstrip('_'))
        if hf is None:
            continue
        scanned += 1
        sx, hx = {}, {}
        sc = scan_function(s_funcs[name], s_res, sx)
        hc = scan_function(hf, h_res, hx)
        hmap = {}
        for (callee, o, args) in hc:
            hmap[(norm(callee), o)] = args
        sobjs = objects(sc)
        hobjs = objects(hc)
        any_obj = False
        for (callee, o, args) in sc:
            hargs = hmap.get((norm(callee), o))
            fa = [r for r in args if args[r][0] == 'sp']
            # strong: embedded-field address
            for r in fa:
                imm = args[r][1]
                for k, (base, sz) in enumerate(sobjs):
                    if base < imm < base + sz and not (norm(callee) in ('memset', 'bzero') and r == 3):
                        any_obj = True
                        if hargs is None:
                            continue
                        hv = hargs.get(r)
                        if hv is None:
                            break
                        if hv[0] != 'sp':
                            strong.append((name, callee, o, r, hex(imm), hex(base), sz, imm - base, 'head arg is not a frame address (%s)' % (hv,)))
                        else:
                            cands = [(hb, hs) for (hb, hs) in hobjs if hs == sz]
                            ok = any(hb <= hv[1] < hb + hs and hv[1] - hb == imm - base for (hb, hs) in cands)
                            if not ok:
                                inobj = [(hex(hb), hs, hex(hv[1] - hb)) for (hb, hs) in hobjs if hb <= hv[1] < hb + hs]
                                strong.append((name, callee, o, r, hex(imm), hex(base), sz, imm - base, 'head arg %s: %s' % (hex(hv[1]), ('inside head object(s) at other offset ' + str(inobj)) if inobj else 'not inside any head memset object of that size (separate local)')))
                        break
            # weak: distances between frame args of one call
            if hargs is not None and len(fa) >= 2:
                for i in range(len(fa)):
                    for j in range(i + 1, len(fa)):
                        a, b = fa[i], fa[j]
                        if a in hargs and b in hargs and hargs[a][0] == 'sp' and hargs[b][0] == 'sp':
                            ds = args[b][1] - args[a][1]
                            dh = hargs[b][1] - hargs[a][1]
                            if ds != dh and abs(ds) < 0x80:
                                weak.append((name, callee, o, a, b, ds, dh))
        # alignment-free check: per (callee,argreg,size) multiset of embedded-field offsets
        def bagof(calls, objs):
            c = collections.Counter()
            for (callee, o, args) in calls:
                for r, v in args.items():
                    if v[0] != 'sp' or (norm(callee) in ('memset', 'bzero') and r == 3):
                        continue
                    for (b, z) in objs:
                        if b < v[1] < b + z:
                            c[(norm(callee), r, z, v[1] - b)] += 1
                            break
            return c
        sb, hb_ = bagof(sc, sobjs), bagof(hc, hobjs)
        for k, n in (sb - hb_).items():
            bag.append((name, k[0], k[1], k[2], k[3], n, sb[k], hb_[k]))
        # second derivation (no memset needed): per (callee,argreg) / stored-address multiset of contiguous touched extent after the address
        def extbag(calls, ext):
            c = collections.Counter()
            for (callee, o, args) in calls:
                for r, v in args.items():
                    if v[0] == 'sp' and not (norm(callee) in ('memset', 'bzero') and r == 3):
                        e = extent_after(ext['touched'], v[1])
                        c[(norm(callee), r, min(e, 64) // 4 * 4)] += 1
            return c
        def storebag(ext):
            c = collections.Counter()
            for v in ext['stores']:
                c[('<stored>', 0, min(extent_after(ext['touched'], v), 64) // 4 * 4)] += 1
            return c
        se = extbag(sc, sx) + storebag(sx)
        he = extbag(hc, hx) + storebag(hx)
        for k, n in (se - he).items():
            if k[2] >= 8:
                hm = max([kk[2] for kk in he if kk[0] == k[0] and kk[1] == k[1]] or [-1])
                reach = -1
                cf = s_funcs.get(k[0]) or s_funcs.get('_' + k[0])
                if cf is not None and 3 <= k[1] <= 10:
                    reach = callee_reach(cf, 'r%d' % k[1])
                ext_.append((name, k[0], k[1], k[2], n, se[k], he[k], hm, reach))
        matched += 1
    with open(outp + '.strong.tsv', 'w') as f:
        f.write('function\tcallee\tocc\targreg\tstock_imm\tstock_obj_base\tobj_size\tfield_off\tnote\n')
        for r in strong:
            f.write('\t'.join(str(x) for x in r) + '\n')
    with open(outp + '.weak.tsv', 'w') as f:
        f.write('function\tcallee\tocc\targA\targB\tstock_delta\thead_delta\n')
        for r in weak:
            f.write('\t'.join(str(x) for x in r) + '\n')
    with open(outp + '.bag.tsv', 'w') as f:
        f.write('function\tcallee\targreg\tobj_size\tfield_off\tmissing_in_head\tstock_count\thead_count\n')
        for r in bag:
            f.write('\t'.join(str(x) for x in r) + '\n')
    with open(outp + '.ext.tsv', 'w') as f:
        f.write('function\tcallee\targreg(20+=stack arg)\tstock_extent_bytes\tmissing_in_head\tstock_count\thead_count\thead_max_extent_same_key\tcallee_reach_bytes\n')
        for r in ext_:
            f.write('\t'.join(str(x) for x in r) + '\n')
    print('ext sites %d in %d functions' % (len(ext_), len(set(r[0] for r in ext_))))
    print('bag sites %d in %d functions' % (len(bag), len(set(r[0] for r in bag))))
    sf = len(set(r[0] for r in strong)); wf = len(set(r[0] for r in weak))
    print('%s: corpus functions %d, found in both images %d, scanned %d, strong sites %d in %d functions, weak sites %d in %d functions' % (os.path.basename(os.path.dirname(os.path.normpath(cdir))) if cdir.rstrip('/').endswith('ppc') else cdir, len(fl), scanned, matched, len(strong), sf, len(weak), wf))

if __name__ == '__main__':
    main()
