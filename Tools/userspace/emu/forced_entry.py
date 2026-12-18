#!/usr/bin/env python3
"""forced_entry.py STOCK_MACHO HEAD_MACHO TRIAGE_TSV OUTDIR [--func NAME] [--block ADDR] [--rows-from RESULTS_TSV VERDICT[,VERDICT]]   (fork F, Dec 18)
SIMULATED forced-entry differential for blocks the solver could not reach (NO-PATH / UNSAT within the loop bound): the guards on the way to the block are SOFT; the model
satisfies as many as possible, the LATER (nearer the block) ones first.  The resulting entry state (args, arena memory, data words, callee returns in call order) is executed from the
FUNCTION ENTRY on the stock image AND on the head image under unicorn (calls to imports/internal functions are stubbed, r3 := the model's k-th return), and the two runs are compared:
final r3, call sequence (callee name + r3..r10 with image addresses normalised to <image>), writes to the arena.  Verdicts: SAME / DIFF(what) / NOT-RUN(why).  This is a simulated run; it
exercises the function under a state chosen for the block, it does not prove the block is reachable (the violated guard count is reported).
Environment: SR_REBUILT_NM = nm of the head image (data symbol map, as for solve_reach.py)."""
import sys, os, re, json, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
import z3, struct, bisect

import_stubs = sr.import_stubs

def local_relocs(path):
    """local (non-extern) relocation addresses of word-sized vanilla pointers in a Mach-O dylib: [(addr, scattered_value_or_None)], plus the count of relocs of other kinds that could not be slid"""
    d = open(path, 'rb').read()
    if struct.unpack('>I', d[:4])[0] == 0xcafebabe:
        for i in range(struct.unpack('>I', d[4:8])[0]):
            ct, cs, off, sz, al = struct.unpack('>5I', d[8+20*i:28+20*i])
            if ct == 18: d = d[off:off+sz]; break
    ncmds = struct.unpack('>I', d[16:20])[0]; p = 28; out = []; other = 0; seg0 = None; hl = []
    for _ in range(ncmds):
        cmd, cs_ = struct.unpack('>II', d[p:p+8])
        if cmd == 1 and seg0 is None: seg0 = struct.unpack('>I', d[p+24:p+28])[0]
        if cmd == 0xb:
            f = struct.unpack('>18I', d[p+8:p+8+72]); lo, nl = f[16], f[17]
            for i in range(nl):
                w0, w1 = struct.unpack('>II', d[lo+8*i:lo+8*i+8])
                if w0 & 0x80000000:
                    ty = (w0 >> 24) & 0xf; ln = (w0 >> 28) & 3
                    if ty == 0 and ln == 2: out.append((w0 & 0xffffff))
                    else: other += 1
                else:
                    ty = w1 & 0xf; ln = (w1 >> 5) & 3; ext = (w1 >> 4) & 1
                    if ty == 0 and ln == 2 and not ext: out.append(w0)
                    elif ty in (4, 5, 6) and not ext: hl.append((ty, w0, struct.unpack('>I', d[lo+8*(i+1):lo+8*(i+1)+4])[0] & 0xffff))   # HI16/LO16/HA16 followed by its PAIR (r_address = the other 16 bits)
                    elif ty == 1: pass
                    else: other += 1
        p += cs_
    return [(a + (seg0 or 0)) for a in out], other, [(t, a + (seg0 or 0), pr) for t, a, pr in hl]

def nl_pointer_cells(path):
    """non-lazy symbol pointer cells: [(cell_addr, symbol_name)] from the section type 6 + indirect symbol table (dyld binds these at load time, the head file holds 0 there; the prelinked stock file holds the bound value)"""
    img = sr.Image(path); d = img.d; nc = struct.unpack('>I', d[16:20])[0]; p = 28; symoff = nsyms = stroff = indoff = nind = 0; secs = []
    for _ in range(nc):
        cmd, cs = struct.unpack('>II', d[p:p+8])
        if cmd == 1:
            nsec = struct.unpack('>I', d[p+48:p+52])[0]
            for i in range(nsec):
                q = p + 56 + 68 * i; addr, size = struct.unpack('>2I', d[q+32:q+40]); fl, r1 = struct.unpack('>2I', d[q+56:q+64]); secs.append((addr, size, fl, r1))
        elif cmd == 2: symoff, nsyms, stroff = struct.unpack('>I', d[p+8:p+12])[0], struct.unpack('>I', d[p+12:p+16])[0], struct.unpack('>I', d[p+16:p+20])[0]
        elif cmd == 0xb: indoff, nind = struct.unpack('>II', d[p+56:p+64])
        p += cs
    out = []
    for addr, size, fl, r1 in secs:
        if fl & 0xff != 6: continue
        for k in range(size // 4):
            idx = r1 + k
            if idx >= nind: break
            si = struct.unpack('>I', d[indoff + 4 * idx: indoff + 4 * idx + 4])[0]
            if si & 0x80000000: out.append((addr + 4 * k, None)); continue          # INDIRECT_SYMBOL_LOCAL: dyld just slides the cell
            if si >= nsyms: continue
            strx = struct.unpack('>I', d[symoff + 12 * si: symoff + 12 * si + 4])[0]
            out.append((addr + 4 * k, d[stroff + strx: d.index(b'\0', stroff + strx)].decode('latin1')))
    return out

def extern_relocs(path):
    """external relocations (dyld binds them at load: weak-definition/vtable cells etc.): [(cell_addr, symbol_name)]"""
    img = sr.Image(path); d = img.d; nc = struct.unpack('>I', d[16:20])[0]; p = 28; symoff = stroff = 0; seg0 = None; ext = None
    for _ in range(nc):
        cmd, cs = struct.unpack('>II', d[p:p+8])
        if cmd == 1 and seg0 is None: seg0 = struct.unpack('>I', d[p+24:p+28])[0]
        elif cmd == 2: symoff = struct.unpack('>I', d[p+8:p+12])[0]; stroff = struct.unpack('>I', d[p+16:p+20])[0]
        elif cmd == 0xb: f = struct.unpack('>18I', d[p+8:p+80]); ext = (f[14], f[15])
        p += cs
    out = []
    for i in range(ext[1] if ext else 0):
        w0, w1 = struct.unpack('>II', d[ext[0]+8*i:ext[0]+8*i+8])
        if w0 & 0x80000000: continue
        if (w1 & 0xf) == 0 and ((w1 >> 5) & 3) == 2 and (w1 >> 4) & 1:
            si = w1 >> 8; strx = struct.unpack('>I', d[symoff+12*si:symoff+12*si+4])[0]; out.append((w0 + (seg0 or 0), d[stroff+strx:d.index(b'\0', stroff+strx)].decode('latin1')))
    return out

class Side:
    def __init__(self, path, mutate=None, slide=0, mutate_const=None):
        self.img = sr.Image(path); self.mutated = None; self.slide = slide; self.unslid_relocs = 0
        if slide:
            rl, self.unslid_relocs, hl = local_relocs(path)
            im = self.img
            for a in rl:                                   # relocate __DATA pointers (word += slide) in the file bytes, BEFORE the segments move
                for vm, vs, fo, fs, _n in im.segs:
                    if vm <= a < vm + fs - 3:
                        o = fo + a - vm; w = int.from_bytes(im.d[o:o+4], 'big')
                        if w: im.d = im.d[:o] + ((w + slide) & 0xffffffff).to_bytes(4, 'big') + im.d[o+4:]
                        break
            def wr32(a, w):
                for vm, vs, fo, fs, _n in im.segs:
                    if vm <= a < vm + fs - 3: o = fo + a - vm; im.d = im.d[:o] + (w & 0xffffffff).to_bytes(4, 'big') + im.d[o+4:]; return
            def rd32(a):
                for vm, vs, fo, fs, _n in im.segs:
                    if vm <= a < vm + fs - 3: o = fo + a - vm; return int.from_bytes(im.d[o:o+4], 'big')
            sx16 = lambda x: x - 0x10000 if x & 0x8000 else x
            for ty, a, pr in hl:                           # absolute lis/addi-style pairs: value = (hi<<16) + signed lo; rewrite BOTH halves with value+slide
                w = rd32(a)
                if w is None: continue
                if ty == 6: val = ((w & 0xffff) << 16) + sx16(pr)      # HA16: the instruction holds the adjusted high half, the PAIR the low half
                elif ty == 5: val = (pr << 16) + sx16(w & 0xffff)       # LO16: the instruction holds the low half, the PAIR the (adjusted) high half
                else: val = ((w & 0xffff) << 16) + pr
                nv = (val + slide) & 0xffffffff
                wr32(a, (w & 0xffff0000) | (((nv + 0x8000) >> 16) & 0xffff if ty == 6 else (nv & 0xffff if ty == 5 else (nv >> 16) & 0xffff)))
            im.segs = [(vm + slide, vs, fo, fs, n) for vm, vs, fo, fs, n in im.segs]
            self.bound = 0; self.unbound = []
            byname = {}
            for a_, n_ in im.syms.items(): byname.setdefault(n_, []).append(a_ + slide)
            for cell, nme in nl_pointer_cells(path):
                c2 = cell + slide
                if nme is None:
                    w_ = rd32(c2)
                    if w_: wr32(c2, (w_ + slide) & 0xffffffff); self.bound += 1
                    continue
                if len(byname.get(nme, [])) == 1: wr32(c2, byname[nme][0]); self.bound += 1      # dyld would bind this cell to the image's own definition (weak-def vtables etc.)
                else: self.unbound.append(nme)
            self.ext_bound = 0
            for cell, nme in extern_relocs(path):
                if len(byname.get(nme, [])) == 1: wr32(cell + slide, (rd32(cell + slide) + byname[nme][0]) & 0xffffffff); self.ext_bound += 1
                else: self.unbound.append(nme)
            im.syms = {a + slide: n for a, n in im.syms.items()}; im.addrs = sorted(im.syms)
        if mutate: self.mutate_first_cond_branch(mutate[0], mutate[1], last=(len(mutate) > 2 and mutate[2]))
        if mutate_const: self.mutate_const_li(mutate_const)
        self.stubs = {a + slide: n for a, n in import_stubs(self.img).items()}; self.sorted = sorted(self.img.syms.items()); self.names = {n: a for a, n in self.sorted}
    def mutate_const_li(self, pcs):
        """control: change the immediate of the first EXECUTED `li rD,imm` (addi rD,0,imm) by xor 1 in this private copy"""
        im = self.img
        for a in pcs:
            for vm, vs, fo, fs, _n in im.segs:
                if vm <= a < vm + fs - 3:
                    o = fo + a - vm; w = int.from_bytes(im.d[o:o+4], 'big')
                    if (w >> 26) == 14 and ((w >> 16) & 31) != 0 and ((w >> 11) & 31) == 0 and (w & 0xffff) not in (0,):      # addi rD,0,imm (li) with a nonzero imm
                        w ^= 1; im.d = im.d[:o] + w.to_bytes(4, 'big') + im.d[o+4:]; self.mutated = '%x:li' % a; return
                    break
    def mutate_first_cond_branch(self, fn, pcs=None, last=False):
        """control: invert the first conditional branch of function fn in this (private, in-memory) copy of the image: beq<->bne style BO flip, so the mutant must behave differently"""
        a = self.names.get(fn) if hasattr(self, 'names') else None
        if a is None: self.names = {n: x for x, n in sorted(self.img.syms.items())}; a = self.names.get(fn)
        if a is None: return
        e = self.img.func_of(a)[1]
        insns = self.img.insns(a, e)
        order = [insns[x] for x in (list(dict.fromkeys(reversed(pcs))) if last else pcs) if x in insns] if pcs else list(insns.values())     # prefer the first conditional branch the run actually EXECUTED
        for i in order:
            if i.mnemonic.startswith('b') and i.mnemonic not in ('b', 'bl', 'blr', 'bctr', 'bctrl', 'bla', 'ba', 'blrl') and not i.mnemonic.endswith('lr') and re.search(r'0x[0-9a-f]+$', i.op_str):
                for vm, vs, fo, fs, _n in self.img.segs:
                    if vm <= i.address < vm + vs:
                        o = fo + i.address - vm; w = int.from_bytes(self.img.d[o:o+4], 'big') ^ 0x01000000
                        self.img.d = self.img.d[:o] + w.to_bytes(4, 'big') + self.img.d[o+4:]; self.mutated = '%x' % i.address; return
    def cname(self, t):
        if t in self.stubs: return 'import:' + self.stubs[t]
        k = bisect.bisect_right([a for a, _ in self.sorted], t) - 1
        if k >= 0 and self.sorted[k][0] == t: return 'fn:' + self.sorted[k][1]
        return 'addr:%x' % t
    def seg_of(self, a):
        for vm, vs, fo, fs, nm in self.img.segs:
            if vm <= a < vm + vs: return nm
        return None

def load_ledger_info():
    """stock address -> (signature, return kind) from the fnfuzz ledgers in SR_LEDGERS (rz/ctx/imp *_real.tsv: idx name stockaddr off size sig ret)"""
    m = {}; d = os.environ.get('SR_LEDGERS', '')
    for t in ('rz', 'ctx', 'imp'):
        f = os.path.join(d, '%s_real.tsv' % t)
        if not os.path.exists(f): continue
        for l in open(f):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 7: continue
            m.setdefault(int(q[2], 16), (q[5], q[6], t, q[1]))
    return m
LEDGER = {}
def arity_of_addr(a):
    e = LEDGER.get(a)
    return None if e is None else (0 if e[0] in ('-', '') else len(e[0]))

def run_side(side, entry, regs, mem, rets, limit=int(os.environ.get('FE_LIMIT', '60000')), arities=None):
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE, UC_HOOK_MEM_READ_UNMAPPED, UC_HOOK_MEM_WRITE_UNMAPPED, UC_HOOK_MEM_WRITE
    import unicorn.ppc_const as pc_
    img = side.img; uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 + UC_MODE_BIG_ENDIAN)
    for vm, vs, fo, fs, _nm in img.segs:
        if vs == 0: continue
        lo = vm & ~0xfff; hi = (vm + vs + 0xfff) & ~0xfff
        try: uc.mem_map(lo, hi - lo)
        except Exception: pass
        uc.mem_write(vm, img.d[fo:fo+min(fs, vs)])
    uc.mem_map(sr.ARENA_LO, sr.ARENA_SZ); uc.mem_map(sr.STACK_TOP - 0x10000, 0x20000)
    for a, b in mem.items():
        try: uc.mem_write(a, bytes([b]))
        except Exception: pass
    for k, v in regs.items(): uc.reg_write(getattr(pc_, 'UC_PPC_REG_%d' % k), v)
    uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000)
    res = dict(calls=[], writes=[], r3=None, why='ok', n=0, extra=0, pcs=[])
    regn = [getattr(pc_, 'UC_PPC_REG_%d' % k) for k in range(3, 11)]
    def norm(v):
        if v < 0x1000: return v                                     # the head dylib is linked at base 0 (unslid): small values are integers/NULL, not image addresses
        sg = side.seg_of(v)
        if sg in ('__TEXT', '__DATA'): return '<image>'
        if sr.STACK_TOP - 0x20000 <= v < sr.STACK_TOP + 0x20000: return '<stack>'     # frame layouts differ between the images
        return v
    def hook(u, addr, size, ud):
        res['n'] += 1
        if len(res['pcs']) < 20000: res['pcs'].append(addr)
        if addr == 0xdead0000: u.emu_stop(); return
        if res['n'] > limit: u.emu_stop(); res['why'] = 'instruction budget'; return
        w = int.from_bytes(u.mem_read(addr, 4), 'big'); tgt = None
        if (w & 0xfc000003) == 0x48000001: li = w & 0x03fffffc; li = li - (1 << 26) if li & (1 << 25) else li; tgt = (addr + li) & 0xffffffff
        elif w == 0x4e800421: tgt = u.reg_read(pc_.UC_PPC_REG_CTR)
        elif w == 0x4e800021 + 1 and False: pass
        if tgt is not None:
            k = len(res['calls']); res['calls'].append((side.cname(tgt), [norm(u.reg_read(r)) for r in regn], (arity_of_addr(tgt) if arities is None else (arities[k] if k < len(arities) else None))))
            u.reg_write(pc_.UC_PPC_REG_3, rets[k] if k < len(rets) else 0); u.reg_write(pc_.UC_PPC_REG_PC, addr + 4)
    def wr(u, access, address, size, value, ud):
        if sr.ARENA_LO <= address < sr.ARENA_LO + sr.ARENA_SZ: res['writes'].append((address, size, value & ((1 << (8 * size)) - 1)))
    def unm(u, access, address, size, value, ud):
        res['extra'] += 1
        if res['extra'] > 64: return False
        try: u.mem_map(address & ~0xfff, 0x1000); return True
        except Exception: return False
    uc.hook_add(UC_HOOK_CODE, hook); uc.hook_add(UC_HOOK_MEM_WRITE, wr); uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED, unm)
    pcn = entry; skipped = 0
    for _ in range(8):
        try: uc.emu_start(pcn, 0xdead0000, count=limit + 10); break
        except Exception as e:
            try: pcn = uc.reg_read(pc_.UC_PPC_REG_PC)
            except Exception: res['why'] = 'fault: %s' % e; break
            if 'EXCEPTION' in str(e) and skipped < 5: skipped += 1; pcn += 4; res['why'] = 'skipped-insn'; continue
            res['why'] = 'fault: %s' % e; break
    res['r3'] = norm(uc.reg_read(pc_.UC_PPC_REG_3)); res['skipped'] = skipped
    res['regs'] = {k: norm(uc.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k))) for k in [1] + list(range(13, 32))}
    return res

def make_translator(st_side, hd_side):
    """stock image address -> head image address (slid), by the unique symbol that covers it (vtables, data objects, functions); None when no unique same-named symbol exists"""
    from collections import Counter
    sc = Counter(st_side.img.syms.values()); hc = Counter(hd_side.img.syms.values()); hn = {n: a for a, n in hd_side.img.syms.items()}
    lo = min(v for v, *_ in st_side.img.segs if v); hi = max(v + z for v, z, *_ in st_side.img.segs)
    def tr(v):
        if not (lo <= v < hi): return v
        k = bisect.bisect_right(st_side.img.addrs, v) - 1
        if k < 0: return v
        sa = st_side.img.addrs[k]; n = st_side.img.syms[sa]
        if v - sa < 0x2000 and sc[n] == 1 and hc[n] == 1: return hn[n] + (v - sa)
        return v
    return tr

def ordered_rets(model):
    out = []
    for d in model.decls():
        m = re.match(r'ret[0-9a-f]+_r3_(\d+)$', d.name())
        if m: out.append((int(m.group(1)), model[d].as_long()))
    return [v for _, v in sorted(out)]

def veq(x, y):
    if x == y: return True
    if '<image>' in (x, y):                       # the head dylib is unslid (base 0): a head value below ~2MB may be a plain integer that only LOOKS like an image address -> ambiguous, not a difference
        o = y if x == '<image>' else x
        return isinstance(o, int) and o < 0x200000
    return False
def sname(n):
    n = n.split(':', 1)[1] if ':' in n else n
    return re.sub(r'_[0-9a-f]{8}$', '', n)            # the head disambiguates same-named functions with an _<stock addr> suffix
def compare(a, b, void=False):
    d = []
    if not void and not veq(a['r3'], b['r3']): d.append('r3 %s != %s' % (a['r3'], b['r3']))
    if not all(veq(a['regs'][k], b['regs'].get(k)) for k in a['regs']): d.append('regs differ at return: ' + ','.join('r%d' % k for k in a['regs'] if a['regs'][k] != b['regs'].get(k)))
    if len(a['calls']) != len(b['calls']): d.append('call count %d != %d' % (len(a['calls']), len(b['calls'])))
    else:
        for i, (x, y) in enumerate(zip(a['calls'], b['calls'])):
            if sname(x[0]) != sname(y[0]) or not all(veq(p_, q_) for p_, q_ in zip(x[1][:(x[2] if x[2] is not None else 4)], y[1][:(x[2] if x[2] is not None else 4)])): d.append('call#%d stock %s head %s' % (i, x, y)); break      # callee + r3..r6 (r7..r10 are junk for most callees: weak, below)
        else:
            for i, (x, y) in enumerate(zip(a['calls'], b['calls'])):
                if x[2] is None and not all(veq(p_, q_) for p_, q_ in zip(x[1][4:], y[1][4:])): d.append('WEAK call#%d r7..r10 stock %s head %s' % (i, x[1][4:], y[1][4:])); break
    if sorted(a['writes']) != sorted(b['writes']): d.append('arena writes differ (%d vs %d)' % (len(a['writes']), len(b['writes'])))
    return d

def main():
    args = sys.argv[1:]
    if len(args) < 4: print(__doc__); sys.exit(2)
    stockp, headp, tsv, outd = args[:4]; funcs = set(); blocks = set(); rows_from = None; verdicts = set(); i = 4
    while i < len(args):
        if args[i] == '--func': funcs.add(args[i+1]); i += 2
        elif args[i] == '--block': blocks.add(int(args[i+1], 16)); i += 2
        elif args[i] == '--rows-from': rows_from = args[i+1]; verdicts = set(args[i+2].split(',')); i += 3
        else: i += 1
    os.makedirs(outd, exist_ok=True)
    want = None
    if rows_from:
        want = set()
        for l in open(rows_from):
            p = l.rstrip('\n').split('\t')
            if len(p) > 3 and any(p[3].startswith(v) for v in verdicts): want.add((p[0], int(p[1], 16)))
    SLIDE = int(os.environ.get('FE_SLIDE', '0x97b7b000'), 0)
    st_side = Side(stockp); hd_side = Side(headp, slide=SLIDE)
    LEDGER.update(load_ledger_info()); nm = sr.load_nm(os.environ.get('SR_REBUILT_NM', '')); res = open(os.path.join(outd, 'forced_results.tsv'), 'a')
    for l in open(tsv):
        if l.startswith('#') or not l.strip(): continue
        p = l.rstrip('\n').split('\t'); fn, blk = p[0], int(p[1], 16)
        if funcs and fn not in funcs: continue
        if blocks and blk not in blocks: continue
        if want is not None and (fn, blk) not in want: continue
        fe = st_side.img.func_of(blk)
        if not fe: continue
        entry, end = fe; t0 = time.time()
        hasjt = any(i.mnemonic == 'bctr' for i in st_side.img.insns(entry, end).values())
        sv = sr.Solver(st_side.img, entry, end, relax=True); r = sv.search_relaxed(blk, max_states=6000, loop_bound=4, deadline=float(os.environ.get('SOLVE_DEADLINE', '60')))
        if r[0] != 'SAT': out = (fn, '%x' % blk, 'NOT-RUN', r[1] + ('; the function has an indirect jump (bctr): the block may be a jump-table target' if hasjt and 'not CFG-reachable' in r[1] else ('; no CFG edge reaches it and the function has no bctr: statically dead code' if 'not CFG-reachable' in r[1] else '')), 0, 0, 0)
        else:
            _, st, model, viol, tot, level = r; conc = sr.concretize(sv, st, model); rets = ordered_rets(model)
            hname = st_side.img.syms.get(entry, fn)                        # the triage names are corpus names; the images share the (mangled) symbol
            if hname not in hd_side.names and fn in hd_side.names: hname = fn
            if hname not in hd_side.names: out = (fn, '%x' % blk, 'NOT-RUN', 'no head symbol %s' % hname, viol, tot, 0)
            else:
                hentry = hd_side.names[hname]; hmem = {}; unres = 0; tr = make_translator(st_side, hd_side)
                for a, b in conc['mem'].items():
                    if sr.ARENA_LO <= a < sr.ARENA_LO + sr.ARENA_SZ or sr.STACK_TOP - 0x10000 <= a < sr.STACK_TOP + 0x10000: hmem[a] = b
                    else:
                        ra = sr.rebuilt_data_addr(st_side.img, nm, a & ~3)
                        if ra is None: unres += 1
                        else: hmem[ra + hd_side.slide + (a & 3)] = b
                for a0 in sorted({a & ~3 for a in hmem if not (sr.ARENA_LO <= a < sr.ARENA_LO + sr.ARENA_SZ) and not (sr.STACK_TOP - 0x10000 <= a < sr.STACK_TOP + 0x10000)} | {a & ~3 for a in hmem}):
                    if all((a0 + i) in hmem for i in range(4)):             # a whole word that holds a STOCK image address (vptr, function/data pointer): give the head the matching head address
                        w = int.from_bytes(bytes(hmem[a0 + i] for i in range(4)), 'big'); w2 = tr(w)
                        if w2 != w:
                            for i, bb in enumerate(w2.to_bytes(4, 'big')): hmem[a0 + i] = bb
                hregs = {k: tr(v) for k, v in conc['regs'].items()}
                lg = LEDGER.get(entry)
                if lg:
                    sp_ = os.path.join(outd, 'forced_%s_%x.spec' % (fn, blk)); dl, _u = sr.emit_spec(fn, blk, conc, sr.model_rets(model), sp_, lg[3], st_side.img, nm)
                    with open(sp_, 'a') as sf: sf.write('# FORCED-ENTRY state (simulated differential): %d of %d guards on the way to block %x are violated by this state; it exercises the function, it does not reach the block\n' % (viol, tot, blk))
                    if dl: open(os.path.join(outd, 'forced_%s_%x.data' % (fn, blk)), 'w').write('\n'.join(dl) + '\n')
                    open(os.path.join(outd, 'forced_g5_cmds.tsv'), 'a').write('%s\t%x\t%s\t%s\tsh ~/rung3/fnf_F/solver_run.sh %s %s forced_%s_%x.spec %s 20\t%s\n' % (fn, blk, lg[2], lg[3], lg[3], lg[2], fn, blk, ('forced_%s_%x.data' % (fn, blk)) if dl else '-', 'forced-state:%d/%d-guards-violated' % (viol, tot)))
                if unres: out = (fn, '%x' % blk, 'NOT-RUN', 'data word(s) without a head address (%d bytes)' % unres, viol, tot, len(rets))
                else:
                    a = run_side(st_side, entry, conc['regs'], conc['mem'], rets); ar = [c[2] for c in a['calls']]; b = run_side(hd_side, hentry, hregs, hmem, rets, arities=ar)
                    lg = LEDGER.get(entry); void = bool(lg and lg[1] == 'v'); inc = [w for w in (a['why'], b['why']) if w not in ('ok', 'skipped-insn')]
                    df = compare(a, b, void) if not inc else []
                    if os.environ.get('FE_CONTROLS', '1') == '1':
                        a2 = run_side(Side(stockp), entry, conc['regs'], conc['mem'], rets); cc = compare(a, a2)            # control 1: stock vs a fresh copy of stock: must be identical
                        cms = []                                                                                                # control 2 (strengthened): head mutants must differ: (a) first executed cond branch inverted, (b) the LAST executed one (nearest the target block), (c) an executed li constant changed
                        for mk in (dict(mutate=(hname, b['pcs'], False)), dict(mutate=(hname, b['pcs'], True)), dict(mutate_const=b['pcs'])):
                            hm = Side(headp, slide=SLIDE, **mk)
                            if hm.mutated: bm = run_side(hm, hentry, hregs, hmem, rets); cms.append(bool(compare(b, bm)) or bm['why'] != b['why'])
                        cm = None if not cms else [c for c in cms]
                        ctl = 'copy=%s mutant=%s' % ('0diff' if not cc else 'FAIL(%s)' % cc[0][:40], 'n/a' if cm is None else ('differs %d/%d' % (sum(cm), len(cm)) if any(cm) else 'SAME(weak) 0/%d' % len(cm)))
                    else: ctl = 'controls-off'
                    json.dump(dict(func=fn, block='%x' % blk, regs={str(k): v for k, v in conc['regs'].items()}, rets=rets, stock=a, head=b, violated=viol, soft=tot), open(os.path.join(outd, 'forced_%s_%x.json' % (fn, blk)), 'w'), default=str)
                    out = (fn, '%x' % blk, ('INCONCLUSIVE' if inc else 'SAME') if not df else ('DIFF-WEAK' if all(x.startswith('WEAK') for x in df) else ('DIFF-HEAD-INDIRECT' if any("head ('addr:" in x for x in df) else 'DIFF')), (('; '.join(df)[:300] or ('run ended early: ' + ' / '.join(inc)[:120] if inc else 'identical r3/regs/calls/arena-writes')) + ('' if not void else ' (ledger: void, r3 not compared)')) + ' [' + ctl + '; ' + level + ']', viol, tot, len(a['calls']))
        line = '%s\t%s\t%s\t%s\tviolated=%d/%d\tcalls=%d\t%.1fs\n' % (out + (time.time() - t0,)) if False else '\t'.join(map(str, out)) + '\t%.1fs\n' % (time.time() - t0)
        res.write(line); res.flush(); print(line, end='')
if __name__ == '__main__': main()
