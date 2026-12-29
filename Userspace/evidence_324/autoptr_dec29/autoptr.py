#!/usr/bin/env python3
"""autoptr.py -- emulator-feedback pointer placement (Fork G, Dec 29). STOCK image only.
 usage: autoptr.py --spec SPEC --ledger LEDGER --row NAME --out OUTSPEC --log LOG [--trials 60] [--iters 12] [--ctx-size 0x18700]
Loop: run stock on N trials; for every trial that faults on an uncontrolled address find the arena word that held the faulting base pointer
(exact value, or value minus a small addi displacement), map it to (graph type, field offset), and add `ptr OFF APk` (APk = fresh randfill object, size 0x400)
to that type and its _N<k> siblings. Only pointers to fresh typed objects are added (no behaviour-forcing values). Stops at ASU<=5%, no origin found, ASU not falling, or iteration cap."""
import sys, os, re, argparse, struct, collections
EMU = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, EMU)
ap = argparse.ArgumentParser(); ap.add_argument('--spec', required=True); ap.add_argument('--ledger', required=True); ap.add_argument('--row', required=True)
ap.add_argument('--out', required=True); ap.add_argument('--log', required=True); ap.add_argument('--trials', type=int, default=60); ap.add_argument('--iters', type=int, default=12)
ap.add_argument('--ctx-size', default='0x18700'); ap.add_argument('--env', default='FLOATARGS PROFILE_GRAPH ARENA_KB=256'); ap.add_argument('--stock', default=EMU + '/j137/GLEngine_stockcopy'); ap.add_argument('--head', default=EMU + '/j137/GLEngine_rebuilt')
ap.add_argument('--per-iter', type=int, default=6); ap.add_argument('--int-picks', action='store_true')
a = ap.parse_args()
import emurun as E
for e in a.env.split():
    k, _, v = e.partition('=')
    if k == 'FLOATARGS': E.Cfg.floatargs = True
    elif k == 'PROFILE_GRAPH': E.Cfg.graph = True
    elif k == 'ARENA_KB': E.Cfg.arena = int(v) * 1024
anchor, cs = E.read_ledger(a.ledger)
cand = [c for c in cs if c[1] == a.row][0]
MS = E.Machine('S', a.stock, a.head, 'R'); MS.ranges_world = list(MS.img.ranges)
E.SLRANGES[:] = MS.img.ranges
cid, name, saddr, roff, size, pc, rc = cand
fs = E.SLIDE['S'] + saddr
def parse(text):
    bl = []; cur = None
    for l in text.split('\n'):
        if l and l[0] not in ' \t#':
            cur = [l.split()[0], l.split()[1], [l]]; bl.append(cur)
        elif cur is not None and l.strip(): cur[2].append(l)
    return bl
def render(bl): return ''.join(l + '\n' for b in bl for l in b[2])
text = open(a.spec).read(); bl = parse(text)
# iteration 0 normalisation: ctx (arg 0 ptr, pc[0]=='p') >= ctx-size
CS = int(a.ctx_size, 0)
if pc[:1] == 'p':
    ctxt = set()
    for b in bl:
        if b[0] == 'func':
            for l in b[2]:
                t = l.split()
                if t[:3] == ['arg', '0', 'ptr']: ctxt.add(t[3])
    for b in bl:
        if b[0] == 'type' and b[1] in ctxt:
            t = b[2][0].split()
            if int(t[2], 0) < CS: b[2][0] = ' '.join(['type', t[1], hex(CS)] + t[3:])
# integer-argument value picks: immediates of andi./cmpwi/cmplwi/rlwinm masks in the stock body (generic flag/enum coverage; values only select among paths stock itself guards on)
def int_imms():
    from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN); I = E.Img(a.stock, 0); ims = set()
    for i in md.disasm(bytes(I.mem[saddr:saddr + size]), saddr):
        m = i.mnemonic.rstrip('.')
        if m in ('andi', 'andis', 'cmpwi', 'cmplwi', 'ori', 'cmpw'):
            for x in i.op_str.split(',')[-1:]:
                try: v = int(x.strip(), 0)
                except ValueError: continue
                if m == 'andis': v <<= 16
                if m == 'cmpwi' and v < 0: v &= 0xffffffff
                ims.add(v & 0xffffffff)
    return sorted(ims)
IMMS = int_imms()
allm = 0
for v in IMMS: allm |= v
INTPICK = [0, allm & 0xffffffff] + [v for v in IMMS if v][:30]   # arg pick: up to 64 values natively
if a.int_picks:
    pcl = [c for c in pc if c != '-']
    for b in bl:
        if b[0] == 'func':
            for j, l in enumerate(b[2]):
                t = l.split()
                if len(t) >= 4 and t[0] == 'arg' and t[2] == 'pick' and int(t[1]) < len(pcl) and pcl[int(t[1])] == 'i':
                    b[2][j] = '  arg %s pick %s' % (t[1], ' '.join('0x%x' % x for x in INTPICK))
nap = 0
def new_ap():
    global nap
    nm = 'AP%d' % nap; nap += 1
    bl.insert(0, ['type', nm, ['type %s 0x400' % nm, '  randfill 0 0x400 0x40000000']]); return nm
def base(n): return re.sub(r'_N\d+$', '', n)
def decode_base(uc, pcv):
    w = struct.unpack('>I', bytes(uc.mem_read(pcv, 4)))[0]; op = w >> 26; ra = (w >> 16) & 31; rb = (w >> 11) & 31
    regs = []
    if op in (32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55):   # D-form load/store incl. fp
        if ra: regs.append(ra)
    elif op == 31:
        if ra: regs.append(ra)
        regs.append(rb)
    return w, regs
log = open(a.log, 'w'); prev = None; stall = 0; fixed = set(); gen = {}
def L(s): log.write(s + '\n'); log.flush(); print(s)
for it in range(a.iters + 1):
    open(a.out, 'w').write(render(bl))
    E._GS[0] = None; E.Cfg.gspec = a.out; E._BT = (None, None)
    orig = collections.Counter(); nasu = 0; nfault = 0; noorig = 0; ex = {}
    for t in range(a.trials):
        seed = (0x9e3779b1 * (t + 1) + cid * 7919) & E.M32
        r = E.run_one(MS, fs, cand, t, seed, 0, 0)
        if r['unc']:
            nasu += 1
            uc = MS.uc; pcv = uc.reg_read(E.UC_PPC_REG_PC); w, regs = decode_base(uc, pcv)
            GS = E.gspec_get(); objs = list(GS.objlog); words = E._BT[1][0]
            found = None
            # fast reverse index
            idx = collections.defaultdict(list)
            for i, wv in enumerate(words): idx[wv].append(i)
            for rg in regs:
                p = uc.reg_read(E.R_[rg])
                for d in range(0, 0x800, 4):
                    hits = idx.get((p - d) & E.M32)
                    if hits:
                        for i in hits:
                            ad = E.ARENA_BASE + 4 * i
                            for (oa, osz, on) in objs:
                                if oa <= ad < oa + osz: found = (on, ad - oa, p, d); break
                            if found: break
                    if found: break
                if found: break
            if found: orig[(found[0], found[1])] += 1; ex[(found[0], found[1])] = (t, found[2], found[3], E.MS.faddr if False else r['faddr'])
            else: noorig += 1
    rate = nasu / a.trials
    L('iter %d trials %d ASU %d (%.0f%%) origin-found %d no-origin %d types %d' % (it, a.trials, nasu, 100 * rate, nasu - noorig, noorig, sum(1 for b in bl if b[0] == 'type')))
    if rate <= 0.05: L('STOP: ASU<=5%'); break
    if it == a.iters: L('STOP: iteration cap'); break
    if not orig: L('STOP: no origin found for remaining faults'); break
    if prev is not None and nasu >= prev: stall += 1
    else: stall = 0
    if stall >= 4: L('STOP: ASU not falling (4 iterations)'); break
    prev = nasu
    nt = sum(1 for b in bl if b[0] == 'type')
    top = [k for k, c in orig.most_common(a.per_iter) if k not in fixed]
    if not top: L('STOP: remaining origins already fixed (ineffective)'); break
    for (tn, off) in top:
        c = orig[(tn, off)]; fixed.add((tn, off))
        if nt + 1 > 150: L('STOP: type cap'); break
        g0 = gen.get(tn, 0)
        if tn.startswith('AP') and g0 >= 4: apn = tn; selfp = True   # long chain: recursive list, 50% null terminates it
        else: apn = new_ap(); nt += 1; gen[apn] = g0 + 1; selfp = False
        tb = base(tn); cnt = 0
        for b in bl:
            if b[0] == 'type' and (base(b[1]) == tb or b[1] == tn):
                b[2].append('  ptr 0x%x %s%s' % (off, apn, ' 50' if selfp else '')); cnt += 1
        e = ex[(tn, off)]
        L('  add ptr 0x%x %s to %s (+%d sibling types): trials %d, e.g. trial %d faulting-base 0x%08x (word+0x%x) fault@0x%x' % (off, apn, tb, cnt - 1, c, e[0], e[1], e[2], e[3] or 0))
open(a.out, 'w').write(render(bl))
