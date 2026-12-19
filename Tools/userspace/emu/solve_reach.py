#!/usr/bin/env python3
"""solve_reach.py - solver-driven input generator for uncovered blocks of STOCK PPC functions (fork F, Dec 18).

  solve_reach.py STOCK_MACHO TRIAGE_TSV OUTDIR [--func NAME]... [--block ADDR]... [--max-states N]

For each target block (row of uncovered_guard_triage.tsv) it symbolically executes the real stock function from its entry along CFG paths to the block (z3 bit-vectors, Capstone
decoding), solves the path condition, and writes
  OUTDIR/<func>_<block>.json   registers + arena memory words (the register/memory poke form),
  OUTDIR/<func>.spec           fnfuzz FNFUZZ_GRAPHSPEC fragment (object graph of the argument pointers) when the memory accesses are rooted at the arguments,
  OUTDIR/results.tsv           func block class verdict reason steps
and then REPLAYS the model under unicorn on the stock image: verdict REACHED only if the block address is executed.
Verdicts: REACHED (block hit in the replay), SOLVED-NOT-REPLAYED (model found, replay did not hit: reason), UNSAT (no path satisfies; a bounded search, so only for loop bound <= 2),
UNKNOWN (unsupported instruction / state budget / no CFG path).  A path through a call is solved with the callee return FREE (stubbed in the replay): reason `stubbed-callee:<addr>`;
such a block is reachable on stock only if the real callee can return that value (needs fault injection / a callee-specific spec), and the verdict says so.
Memory model: z3 Array BV32->BV8 (initial contents symbolic) + the image bytes for constant addresses; every load/store whose address is not a constant and not in the stack window
is constrained into the ARENA (0x40000000..+0x10000), the replay maps the arena and writes the model's initial bytes."""
import sys, os, re, struct, json, itertools, time
import z3, capstone
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ARENA_LO, ARENA_SZ = 0x40000000, 0x10000
STACK_TOP = 0x7ff00000
BV = lambda n, w=32: z3.BitVecVal(n & ((1 << w) - 1), w)
class Unsupported(Exception): pass

def load_macho(path):
    d = open(path, 'rb').read()
    if struct.unpack('>I', d[:4])[0] == 0xcafebabe:
        for i in range(struct.unpack('>I', d[4:8])[0]):
            ct, cs, off, sz, al = struct.unpack('>5I', d[8+20*i:28+20*i])
            if ct == 18: d = d[off:off+sz]; break
    ncmds = struct.unpack('>I', d[16:20])[0]; p = 28; segs = []; symoff = nsyms = stroff = 0
    for _ in range(ncmds):
        cmd, cs_ = struct.unpack('>II', d[p:p+8])
        if cmd == 1: segs.append(struct.unpack('>4I', d[p+24:p+40]) + (d[p+8:p+24].rstrip(b'\0').decode(),))
        elif cmd == 2: symoff, nsyms, stroff, _s = struct.unpack('>4I', d[p+8:p+24])
        p += cs_
    syms = {}
    for i in range(nsyms):
        sx, ty, se, ds, va = struct.unpack('>IBBhI', d[symoff+12*i:symoff+12*i+12])
        if va and not (ty & 0xe0) and (ty & 0x0e) == 0x0e: syms[va] = d[stroff+sx:d.index(b'\0', stroff+sx)].decode('latin1')
    return d, segs, syms

class Image:
    def __init__(self, path):
        self.d, self.segs, self.syms = load_macho(path)
        self.cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN); self.cs.skipdata = True; self.cs.skipdata_setup = ('.data', None, None)     # switch tables sit inside the function: do not stop at them
        self.addrs = sorted(self.syms)
    def byte(self, a):
        for vm, vs, fo, fs, _nm in self.segs:
            if vm <= a < vm + vs: return self.d[fo + a - vm] if a - vm < fs else 0
        return None
    def is_data(self, a):
        for vm, vs, fo, fs, nm in self.segs:
            if vm <= a < vm + vs: return nm == '__DATA'
        return False
    def func_of(self, a):
        import bisect
        k = bisect.bisect_right(self.addrs, a) - 1
        if k < 0: return None
        nxt = self.addrs[k+1] if k + 1 < len(self.addrs) else a + 0x1000
        return self.addrs[k], nxt
    def insns(self, lo, hi):
        for vm, vs, fo, fs, _nm in self.segs:
            if vm <= lo < vm + vs:
                return {i.address: i for i in self.cs.disasm(self.d[fo+lo-vm:fo+hi-vm], lo)}
        return {}

U = z3.UGT
def sx(v, w): return z3.SignExt(32 - w, v)
class State:
    def __init__(self, nargs=8):
        self.r = [z3.BitVecVal(0, 32) for _ in range(32)]
        for i in range(nargs): self.r[3 + i] = z3.BitVec('arg%d' % i, 32)
        self.r[1] = BV(STACK_TOP)
        for i in (13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31): self.r[i] = z3.BitVec('init_r%d' % i, 32)
        self.cr = {}                     # i -> (lt, gt, eq)
        self.lr = z3.BitVec('init_lr', 32); self.ctr = z3.BitVec('init_ctr', 32)
        self.mem = z3.Array('mem0', z3.BitVecSort(32), z3.BitVecSort(8)); self.mem0_init = self.mem
        self.cons = []; self.calls = []; self.reads = []; self.steps = 0; self.visits = {}; self.trace = []
    def copy(self):
        s = State.__new__(State); s.r = list(self.r); s.cr = dict(self.cr); s.lr = self.lr; s.ctr = self.ctr; s.mem = self.mem; s.mem0_init = self.mem0_init
        s.crsave = dict(getattr(self, 'crsave', {})); s.datareads = list(getattr(self, 'datareads', [])); s.cons = list(self.cons); s.soft = list(getattr(self, 'soft', [])); s.calls = list(self.calls); s.callargs = list(getattr(self, 'callargs', [])); s.allocs = list(getattr(self, 'allocs', [])); s.reads = list(self.reads); s.steps = self.steps; s.visits = dict(self.visits); s.trace = list(self.trace); s.ldmap = dict(getattr(self, 'ldmap', {})); s.indirect = list(getattr(self, 'indirect', [])); return s

class Solver:
    def __init__(self, img, func_entry, func_end, relax=False):
        self.relax = relax; self.img = img; self.entry = func_entry; self.end = func_end; self.ins = img.insns(func_entry, func_end)
        self.nfresh = 0; self.jt_targets = self._jt_targets()
    def _jt_targets(self):
        """possible bctr targets (switch tables): absolute words in the image pointing into this function + 'orphan leaders' (the instruction after an unconditional terminator that no direct edge reaches)."""
        ins = self.ins; out = set()
        if not any(i.mnemonic == 'bctr' for i in ins.values()): return out
        for vm, vs, fo, fs, nm in self.img.segs:
            if nm != '__TEXT': continue
            for o in range(0, min(fs, vs) - 3, 4):
                w = int.from_bytes(self.img.d[fo+o:fo+o+4], 'big')
                if self.entry <= w < self.end and w % 4 == 0 and w in ins: out.add(w)
        reach = set(); work = [self.entry]
        while work:
            a = work.pop()
            if a in reach or a not in ins: continue
            reach.add(a); x = ins[a]; mn = x.mnemonic
            if mn in ('blr', 'bctr'): continue
            if mn in ('b', 'ba'): work.append(int(x.op_str, 0)); continue
            if mn.startswith('b') and mn not in ('bl', 'bla', 'bctrl', 'blrl') and not mn.endswith('lr'):
                g = re.search(r'(0x[0-9a-f]+)$', x.op_str)
                if g: work.append(int(g.group(1), 16))
            work.append(a + 4)
        prev = None
        for a in sorted(ins):
            if prev is not None and prev in ins and ins[prev].mnemonic in ('b', 'ba', 'blr', 'bctr') and a not in reach: out.add(a)
            prev = a
        return out
    def _tab(self, ra, rb):
        """(base, index) when one operand is a constant image address outside __DATA (a switch table) and the other is symbolic"""
        a = z3.simplify(ra); b = z3.simplify(rb)
        for base, idx in ((a, b), (b, a)):
            if z3.is_bv_value(base) and not z3.is_bv_value(idx):
                v = base.as_long()
                if self.img.byte(v) is not None and not self.img.is_data(v) and v % 4 == 0: return v, idx
        return None
    def _lookup(self, st, base, idx):
        n = 0
        while n < 256 and self.img.byte(base + 4 * n) is not None and self.img.byte(base + 4 * n + 3) is not None: n += 1
        words = [int.from_bytes(bytes(self.img.byte(base + 4 * i + k) for k in range(4)), 'big') for i in range(n)]
        e = BV(words[-1]); 
        for i in range(n - 2, -1, -1): e = z3.If(idx == BV(4 * i), BV(words[i]), e)
        st.cons.append(z3.And(z3.ULT(idx, BV(4 * n)), (idx & BV(3)) == BV(0)))
        return e
    def addc(self, st, cond):
        if self.relax:
            if not hasattr(st, 'soft'): st.soft = []
            st.soft.append(cond)
        else: st.cons.append(cond)
    def fresh(self, name): self.nfresh += 1; return z3.BitVec('%s_%d' % (name, self.nfresh), 32)
    # ---- memory
    def addr_ok(self, st, ea):
        e = z3.simplify(ea)
        if z3.is_bv_value(e):
            return
        # stack accesses: r1 is the constant STACK_TOP, so `r1+c` simplifies to a value; anything else must lie in the arena
        st.cons.append(z3.And(z3.ULE(BV(ARENA_LO), ea), z3.ULT(ea, BV(ARENA_LO + ARENA_SZ - 16))))
        if os.environ.get('SR_ALIGN', '1') == '1' and z3.is_app(e) and e.decl().kind() == z3.z3consts.Z3_OP_BADD:      # a base+displacement access: the BASE pointer must itself lie in the arena (the spec builds nodes AT bases, a base below the arena cannot be expressed)
            cs_ = [a for a in e.children() if z3.is_bv_value(a)]
            if cs_ and 0 < cs_[0].as_long() < 0x10000: st.cons.append(z3.ULE(BV(ARENA_LO), e - cs_[0]))
    def load(self, st, ea, n):
        e = z3.simplify(ea)
        if z3.is_bv_value(e):
            a = e.as_long(); b = self.img.byte(a)
            if b is not None and self.img.is_data(a) and not (STACK_TOP - 0x10000 <= a < STACK_TOP + 0x100):
                parts = [z3.Select(st.mem, ea + i) for i in range(n)]; st.reads.append((ea, n)); st.datareads = getattr(st, 'datareads', []) + [(a, n)]
                return z3.Concat(*parts) if n > 1 else parts[0]
            if b is not None and not (STACK_TOP - 0x10000 <= a < STACK_TOP + 0x100):
                return z3.Concat(*[BV(self.img.byte(a + i) or 0, 8) for i in range(n)]) if n > 1 else BV(self.img.byte(a), 8)
        else:
            self.addr_ok(st, ea)
            if n == 4 and os.environ.get('SR_ALIGN', '1') == '1': st.cons.append((ea & BV(3)) == BV(0))      # the spec language builds word-aligned nodes: model aligned word loads (SR_ALIGN=0 allows unaligned ones)
        parts = [z3.Select(st.mem, ea + i) for i in range(n)]
        st.reads.append((ea, n)); t_ = z3.Concat(*parts) if n > 1 else parts[0]
        if n == 4:
            if not hasattr(st, 'ldmap'): st.ldmap = {}
            st.ldmap[t_.get_id()] = ea                    # remember where a word came from: an indirect call through it needs THAT cell pointed at a stub
        return t_
    def store(self, st, ea, val, n):
        e = z3.simplify(ea)
        if not z3.is_bv_value(e): self.addr_ok(st, ea)
        for i in range(n):
            byte = z3.Extract(8 * (n - 1 - i) + 7, 8 * (n - 1 - i), val)
            st.mem = z3.Store(st.mem, ea + i, byte)
    # ---- operands
    @staticmethod
    def reg(s): return int(s[1:])
    def val(self, st, s):
        s = s.strip()
        if re.match(r'^r\d+$', s): return st.r[self.reg(s)]
        return BV(int(s, 0))
    def ea_of(self, st, memop):
        m = re.match(r'^(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$', memop.strip())
        if m: d = int(m.group(1), 0); base = st.r[self.reg(m.group(2))]; return base + BV(d)
        m = re.match(r'^(r\d+), (r\d+)$', memop.strip())
        raise Unsupported('ea ' + memop)
    def setcr(self, st, i, a, b, signed):
        lt = z3.If(z3.BoolVal(True), (a < b) if signed else z3.ULT(a, b), z3.BoolVal(False)); gt = (a > b) if signed else z3.UGT(a, b)
        st.cr[i] = (lt, gt, a == b)
    def crbit(self, st, i, bit):
        if i not in st.cr: return z3.BoolVal(False)          # the replay starts with CR = 0 (lt = gt = eq = 0)
        return st.cr[i][bit]
    # ---- one instruction; returns list of (state, next_addr) successors, or a marker for the target
    def step(self, st, i):
        op, a = i.mnemonic, i.op_str; o = [x.strip() for x in re.split(r',(?![^()]*\))', a)] if a else []
        pc = i.address; nx = pc + 4; r = st.r; R = self.reg
        def wr(rt, v):
            sv_ = z3.simplify(v); r[R(rt)] = sv_
            lm_ = getattr(st, 'ldmap', None)
            if lm_ and v.get_id() in lm_: lm_[sv_.get_id()] = lm_[v.get_id()]
        if op in ('nop', 'sync', 'isync', 'eieio', 'dcbt', 'dcbtst', 'dcbf', 'dcbst', 'icbi', 'dcbz') : return [(st, nx)]
        if op in ('li',): wr(o[0], BV(int(o[1], 0)))
        elif op == 'lis': wr(o[0], BV(int(o[1], 0) << 16))
        elif op == 'addi': wr(o[0], self.val(st, o[1]) + BV(int(o[2], 0)) if o[1] != 'r0' else BV(int(o[2], 0)))
        elif op == 'addis': wr(o[0], (self.val(st, o[1]) if o[1] != 'r0' else BV(0)) + BV(int(o[2], 0) << 16))
        elif op in ('mr', 'mr.'): wr(o[0], r[R(o[1])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'mr.' else None
        elif op in ('or', 'or.'): wr(o[0], r[R(o[1])] | r[R(o[2])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'or.' else None
        elif op in ('and', 'and.'): wr(o[0], r[R(o[1])] & r[R(o[2])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'and.' else None
        elif op == 'xor': wr(o[0], r[R(o[1])] ^ r[R(o[2])])
        elif op == 'nor': wr(o[0], ~(r[R(o[1])] | r[R(o[2])]))
        elif op == 'andc': wr(o[0], r[R(o[1])] & ~r[R(o[2])])
        elif op == 'ori': wr(o[0], r[R(o[1])] | BV(int(o[2], 0)))
        elif op == 'oris': wr(o[0], r[R(o[1])] | BV(int(o[2], 0) << 16))
        elif op == 'xori': wr(o[0], r[R(o[1])] ^ BV(int(o[2], 0)))
        elif op == 'xoris': wr(o[0], r[R(o[1])] ^ BV(int(o[2], 0) << 16))
        elif op == 'andi.': wr(o[0], r[R(o[1])] & BV(int(o[2], 0))); self.setcr(st, 0, r[R(o[0])], BV(0), True)
        elif op == 'andis.': wr(o[0], r[R(o[1])] & BV(int(o[2], 0) << 16)); self.setcr(st, 0, r[R(o[0])], BV(0), True)
        elif op in ('add', 'add.'): wr(o[0], r[R(o[1])] + r[R(o[2])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'add.' else None
        elif op in ('subf', 'subf.'): wr(o[0], r[R(o[2])] - r[R(o[1])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'subf.' else None
        elif op in ('sub', 'sub.'): wr(o[0], r[R(o[1])] - r[R(o[2])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'sub.' else None
        elif op in ('subi',): wr(o[0], r[R(o[1])] - BV(int(o[2], 0)))
        elif op == 'neg': wr(o[0], -r[R(o[1])])
        elif op == 'mullw': wr(o[0], r[R(o[1])] * r[R(o[2])])
        elif op == 'mulli': wr(o[0], r[R(o[1])] * BV(int(o[2], 0)))
        elif op == 'divwu': wr(o[0], z3.UDiv(r[R(o[1])], r[R(o[2])]))
        elif op == 'divw': wr(o[0], r[R(o[1])] / r[R(o[2])])
        elif op == 'slw': wr(o[0], z3.If(z3.ULT(r[R(o[2])] & BV(0x3f), BV(32)), r[R(o[1])] << (r[R(o[2])] & BV(0x1f)), BV(0)))
        elif op == 'srw': wr(o[0], z3.If(z3.ULT(r[R(o[2])] & BV(0x3f), BV(32)), z3.LShR(r[R(o[1])], r[R(o[2])] & BV(0x1f)), BV(0)))
        elif op == 'sraw': wr(o[0], r[R(o[1])] >> z3.If(z3.ULT(r[R(o[2])] & BV(0x3f), BV(32)), r[R(o[2])] & BV(0x1f), BV(31)))
        elif op in ('adde', 'adde.', 'addze', 'addme', 'subfe', 'subfze'):    # carry-in modelled as a free bit (sound for reachability)
            ca = z3.ZeroExt(31, z3.Bool('ca%x' % pc) == z3.BoolVal(True)) if False else z3.If(z3.Bool('ca%x_%d' % (pc, self.nfresh)), BV(1), BV(0)); self.nfresh += 1
            if op.startswith('adde'): wr(o[0], r[R(o[1])] + r[R(o[2])] + ca)
            elif op == 'addze': wr(o[0], r[R(o[1])] + ca)
            elif op == 'addme': wr(o[0], r[R(o[1])] + ca - BV(1))
            elif op == 'subfe': wr(o[0], ~r[R(o[1])] + r[R(o[2])] + ca)
            else: wr(o[0], ~r[R(o[1])] + ca)
            if op.endswith('.'): self.setcr(st, 0, r[R(o[0])], BV(0), True)
        elif op in ('orc', 'orc.'): wr(o[0], r[R(o[1])] | ~r[R(o[2])]); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op.endswith('.') else None
        elif op == 'slw.': wr(o[0], z3.If(z3.ULT(r[R(o[2])] & BV(0x3f), BV(32)), r[R(o[1])] << (r[R(o[2])] & BV(0x1f)), BV(0))); self.setcr(st, 0, r[R(o[0])], BV(0), True)
        elif op == 'subfic': wr(o[0], BV(int(o[2], 0)) - r[R(o[1])])
        elif op == 'lwarx':
            ea = (r[R(o[2])] if o[1] in ('0', 'r0') else r[R(o[1])] + r[R(o[2])]); wr(o[0], self.load(st, ea, 4)); st.resv = ea
        elif op in ('stwcx.', 'stwcx'):
            ea = (r[R(o[2])] if o[1] in ('0', 'r0') else r[R(o[1])] + r[R(o[2])]); self.store(st, ea, r[R(o[0])], 4); st.cr[0] = (z3.BoolVal(False), z3.BoolVal(False), z3.BoolVal(True))   # single thread: the reservation always holds
        elif op in ('cror', 'crand', 'crxor', 'crnor', 'creqv', 'crandc', 'crorc'):
            def cb(nm):
                m = re.match(r'cr(\d)(lt|gt|eq|so|un)$', nm.strip())
                return int(m.group(1)), {'lt': 0, 'gt': 1, 'eq': 2, 'so': 3, 'un': 3}[m.group(2)]
            (di, dk), (ai, ak), (bi, bk) = cb(o[0]), cb(o[1]), cb(o[2]); x = self.crbit(st, ai, ak) if ak < 3 else z3.BoolVal(False); y = self.crbit(st, bi, bk) if bk < 3 else z3.BoolVal(False)
            v = {'cror': z3.Or(x, y), 'crand': z3.And(x, y), 'crxor': z3.Xor(x, y), 'crnor': z3.Not(z3.Or(x, y)), 'creqv': x == y, 'crandc': z3.And(x, z3.Not(y)), 'crorc': z3.Or(x, z3.Not(y))}[op]
            cur = list(st.cr.get(di, (z3.BoolVal(False),) * 3))
            if dk < 3: cur[dk] = v
            st.cr[di] = tuple(cur)
        elif op in ('srawi', 'srawi.'): wr(o[0], r[R(o[1])] >> BV(int(o[2], 0))); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op.endswith('.') else None
        elif op in ('rlwimi', 'rlwimi.'):
            sh, mb, me = int(o[2], 0), int(o[3], 0), int(o[4], 0); mask = 0; b = mb
            while True:
                mask |= 1 << (31 - b)
                if b == me: break
                b = (b + 1) % 32
            wr(o[0], (z3.RotateLeft(r[R(o[1])], sh) & BV(mask)) | (r[R(o[0])] & BV(~mask & 0xffffffff))); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op.endswith('.') else None
        elif op == 'slwi': wr(o[0], r[R(o[1])] << BV(int(o[2], 0)))
        elif op in ('srwi', 'srwi.'): wr(o[0], z3.LShR(r[R(o[1])], BV(int(o[2], 0)))); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op == 'srwi.' else None
        elif op in ('clrlwi', 'clrlwi.'): n = int(o[2], 0); wr(o[0], r[R(o[1])] & BV((1 << (32 - n)) - 1)); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op.endswith('.') else None
        elif op == 'clrrwi': n = int(o[2], 0); wr(o[0], r[R(o[1])] & BV(~((1 << n) - 1)))
        elif op == 'rotlwi': n = int(o[2], 0); wr(o[0], z3.RotateLeft(r[R(o[1])], n))
        elif op in ('rlwinm', 'rlwinm.'):
            sh, mb, me = int(o[2], 0), int(o[3], 0), int(o[4], 0)
            mask = 0
            b = mb
            while True:
                mask |= 1 << (31 - b)
                if b == me: break
                b = (b + 1) % 32
            wr(o[0], z3.RotateLeft(r[R(o[1])], sh) & BV(mask)); self.setcr(st, 0, r[R(o[0])], BV(0), True) if op.endswith('.') else None
        elif op == 'extsb': wr(o[0], sx(z3.Extract(7, 0, r[R(o[1])]), 8))
        elif op == 'extsh': wr(o[0], sx(z3.Extract(15, 0, r[R(o[1])]), 16))
        elif op == 'cntlzw':
            v = r[R(o[1])]; res = BV(32)
            for k in range(32): res = z3.If(z3.Extract(k, k, v) == 1, BV(31 - k), res)
            wr(o[0], res)
        elif op in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw'):
            if len(o) == 3: cri = int(o[0][2:]); x, y = o[1], o[2]
            else: cri = 0; x, y = o[0], o[1]
            A = r[R(x)]; B = (BV(int(y, 0)) if op.endswith('i') else r[R(y)])
            if op == 'cmplwi': B = BV(int(y, 0) & 0xffff)
            self.setcr(st, cri, A, B, op in ('cmpw', 'cmpwi'))
        elif op in ('lwz', 'lbz', 'lhz', 'lha', 'lwzu', 'lbzu', 'lhzu'):
            ea = self.ea_of(st, o[1]); n = {'w': 4, 'b': 1, 'h': 2}[op[1]]; v = self.load(st, ea, n)
            wr(o[0], (v if n == 4 else z3.ZeroExt(32 - 8 * n, v)) if op != 'lha' else sx(v, 16))
            if op.endswith('u'): r[R(re.match(r'.*\((r\d+)\)', o[1]).group(1))] = z3.simplify(ea)
        elif op == 'lwzx' and o[1] != 'r0' and self._tab(r[R(o[1])], r[R(o[2])]) is not None:
            wr(o[0], self._lookup(st, *self._tab(r[R(o[1])], r[R(o[2])])))
        elif op in ('lwzx', 'lbzx', 'lhzx', 'lhax'):
            ea = r[R(o[1])] + r[R(o[2])] if o[1] != 'r0' else r[R(o[2])]; n = {'w': 4, 'b': 1, 'h': 2}[op[1]]; v = self.load(st, ea, n)
            wr(o[0], z3.ZeroExt(32 - 8 * n, v) if op != 'lhax' else sx(v, 16))
        elif op in ('stw', 'stb', 'sth', 'stwu'):
            ea = self.ea_of(st, o[1]); n = {'w': 4, 'b': 1, 'h': 2}[op[2]]; v = r[R(o[0])]
            self.store(st, ea, z3.Extract(8 * n - 1, 0, v) if n < 4 else v, n)
            if op == 'stwu': r[R(re.match(r'.*\((r\d+)\)', o[1]).group(1))] = z3.simplify(ea)
        elif op in ('stwx', 'stbx', 'sthx'):
            ea = r[R(o[1])] + r[R(o[2])] if o[1] != 'r0' else r[R(o[2])]; n = {'w': 4, 'b': 1, 'h': 2}[op[2]]; v = r[R(o[0])]
            self.store(st, ea, z3.Extract(8 * n - 1, 0, v) if n < 4 else v, n)
        elif op == 'stmw':
            ea = self.ea_of(st, o[1])
            for k in range(self.reg(o[0]), 32): self.store(st, ea + BV(4 * (k - self.reg(o[0]))), r[k], 4)
        elif op == 'lmw':
            ea = self.ea_of(st, o[1])
            for k in range(self.reg(o[0]), 32): r[k] = z3.simplify(self.load(st, ea + BV(4 * (k - self.reg(o[0]))), 4))
        elif op == 'mfcr':
            v = self.fresh('crsave'); st.crsave = getattr(st, 'crsave', {}); st.crsave[v.decl().name()] = dict(st.cr); wr(o[0], v)
        elif op in ('mtcrf', 'mtcr', 'mtocrf'):
            src = r[R(o[-1])]; nm = src.decl().name() if z3.is_app(src) and src.num_args() == 0 else None
            sv_ = getattr(st, 'crsave', {})
            if nm in sv_: st.cr = dict(sv_[nm])
            else:                                                  # CR fields := the nibbles of rS selected by the mask
                mask = int(o[0], 0) if len(o) == 2 else 0xff
                for i in range(8):
                    if mask & (0x80 >> i):
                        nb = z3.Extract(31 - 4 * i, 28 - 4 * i, src)
                        st.cr[i] = tuple(z3.Extract(b, b, nb) == z3.BitVecVal(1, 1) for b in (3, 2, 1))
        elif op in ('fcmpu', 'fcmpo'):
            cri = int(o[0][2:]); lt, gt, eq = [z3.Bool('fc%x_%d' % (pc, j)) for j in range(3)]
            st.cons.append(z3.Or(z3.And(lt, z3.Not(gt), z3.Not(eq)), z3.And(gt, z3.Not(lt), z3.Not(eq)), z3.And(eq, z3.Not(lt), z3.Not(gt)))); st.cr[cri] = (lt, gt, eq)
        elif re.match(r'^(lf[sd]x?u?|stf[sd]x?u?|fmr|fadds?|fsubs?|fmuls?|fdivs?|fmadds?|fmsubs?|fnmadds?|fnmsubs?|fneg|fabs|frsp|fctiwz|fsel|fres|frsqrte|fsqrt)$', op):
            st.fpnote = True
            if op.startswith('lfs') or op.startswith('lfd'): self.load(st, self.ea_of(st, o[1]), 4) if '(' in o[1] else None
        elif op == 'mflr': wr(o[0], st.lr)
        elif op == 'mtlr': st.lr = r[R(o[0])]
        elif op == 'mfctr': wr(o[0], st.ctr)
        elif op == 'mtctr': st.ctr = r[R(o[0])]
        elif op == 'bdnzl' and False: pass
        elif op in ('bl', 'bla'):                                  # call: callee return value free (stubbed in the replay), volatile registers havoc'd
            t = int(a, 0); st.calls.append((pc, t, 'bl'))
            if not hasattr(self, '_imps'): self._imps = import_stubs(self.img)
            nm_ = self._imps.get(t, '').lstrip('_')
            if nm_ in ('memset', 'bzero'):                 # libc memset executes natively in the harness: its fill of a constant-length range is a real memory effect (e.g. it clears a freshly returned node)
                n_ = z3.simplify(r[5] if nm_ == 'memset' else r[4]); v_ = z3.simplify(r[4]) if nm_ == 'memset' else BV(0)
                if z3.is_bv_value(n_) and 0 < n_.as_long() <= 0x400 and z3.is_bv_value(v_):
                    for i_ in range(n_.as_long()): self.store(st, r[3] + BV(i_), BV(v_.as_long() & 0xff, 8), 1)
            if nm_ in ('memcpy', 'memmove', 'memset', 'bzero', 'memcmp'):        # libc executes natively in the harness: a wild or oversized range faults the real run (the emulator treated these as no-ops), so the model must keep the ranges in the arena
                if nm_ == 'bzero': rngs_ = [(r[3], r[4])]
                elif nm_ == 'memset': rngs_ = [(r[3], r[5])]
                else: rngs_ = [(r[3], r[5]), (r[4], r[5])]
                for p_, n_ in rngs_:
                    st.cons.append(z3.Or(n_ == BV(0), z3.And(z3.ULE(n_, BV(0x400)), z3.ULE(BV(ARENA_LO), p_), z3.ULT(p_ + n_, BV(ARENA_LO + ARENA_SZ - 16)), z3.ULE(p_, p_ + n_), (p_ & BV(3)) == BV(0))))
            ca_ = {}
            for k_ in range(3, 11):                      # arguments that are stack addresses: an out-parameter the callee would write (needed to explain initial stack bytes the path reads)
                v_ = z3.simplify(r[k_])
                if z3.is_bv_value(v_) and STACK_TOP - 0x10000 <= v_.as_long() < STACK_TOP + 0x10000: ca_[k_] = v_.as_long() - STACK_TOP
            if not hasattr(st, 'callargs'): st.callargs = []
            st.callargs.append((pc, ca_))
            for k in [0] + list(range(3, 13)): r[k] = self.fresh('ret%x_r%d' % (pc, k)) if k == 3 else self.fresh('clob%x_r%d' % (pc, k))
            if nm_ in ('malloc', 'calloc', 'realloc', 'valloc'):      # the harness hands out a FRESH node: it cannot overlap the argument nodes or an earlier fresh node (the solver's flat arena would otherwise alias them and the model would depend on that overlap)
                al_ = getattr(st, 'allocs', []); rv_ = r[3]
                for a_ in [z3.BitVec('arg%d' % k_, 32) for k_ in range(8)] + al_:
                    st.cons.append(z3.Or(rv_ == BV(0), z3.ULE(a_ + BV(0x400), rv_), z3.ULE(rv_ + BV(0x400), a_)))
                st.allocs = al_ + [rv_]
            st.cr = {}; return [(st, nx)]
        elif op in ('bctrl', 'blrl'):
            st.calls.append((pc, None, op))
            if not hasattr(st, 'indirect'): st.indirect = []
            ea_i = getattr(st, 'ldmap', {}).get(st.ctr.get_id()) if op == 'bctrl' else None
            argk = None
            if ea_i is None and op == 'bctrl' and z3.is_bv(st.ctr) and st.ctr.decl().arity() == 0 and re.match(r'arg(\d)$', st.ctr.decl().name()): argk = int(st.ctr.decl().name()[3:])      # the call target IS an argument (a callback passed in)
            st.indirect.append((pc, ea_i, argk))
            if ea_i is not None and os.environ.get('SR_ALIGN', '1') == '1':      # the slot a call loads its target from must be its own cell (not one the model also uses as a pointer / data word)
                for e0, n0 in st.reads:
                    if e0.get_id() != ea_i.get_id(): st.cons.append(z3.Or(z3.ULE(ea_i + BV(4), e0), z3.ULE(e0 + BV(n0), ea_i)))
            for k in [0] + list(range(3, 13)): r[k] = self.fresh('ret%x_r%d' % (pc, k)) if k == 3 else self.fresh('clob%x_r%d' % (pc, k))
            st.cr = {}; return [(st, nx)]
        elif op == 'bdnzl': st.lr = BV(nx); return [(st, nx)]       # `bdnzl .+4`: the PIC get-pc idiom; LR := next
        elif op in ('bdnz', 'bdz', 'bdnz+', 'bdnz-', 'bdz+', 'bdz-'):
            st.ctr = st.ctr - BV(1); t = int(a, 0); cond = (st.ctr != BV(0)) if op.startswith('bdnz') else (st.ctr == BV(0))
            s1 = st.copy(); s1.ctr = st.ctr; self.addc(s1, cond); s2 = st; self.addc(s2, z3.Not(cond))
            return [(s1, t), (s2, nx)]
        elif op == 'blr': return [(st, None)]
        elif op in ('b', 'ba'): return [(st, int(a, 0))]
        elif op == 'bctr':
            ctr = z3.simplify(st.ctr)
            if z3.is_bv_value(ctr):
                t = ctr.as_long(); return [(st, t)] if t in self.ins else [(st, None)]
            outs = []; sol = z3.Solver(); sol.set('timeout', 4000); sol.add(*st.cons)
            for _ in range(64):
                if sol.check() != z3.sat: break
                v = sol.model().eval(ctr, model_completion=True).as_long(); sol.add(ctr != BV(v))
                if v in self.ins and v % 4 == 0 and self.entry <= v < self.end:
                    s2 = st.copy(); s2.cons.append(ctr == BV(v)); outs.append((s2, v))
            if not outs and self.relax: outs = [(st.copy(), t) for t in sorted(self.jt_targets)[:64]]     # relaxed: any switch-table target
            return outs or [(st, None)]
        elif re.match(r'^b(eq|ne|lt|gt|le|ge|nl|ng)lr(\+|-)?$', op):          # conditional return: taken ends the path
            cri = int(o[0][2:]) if o else 0; k = op[1:3]
            lt, gt, eq = [self.crbit(st, cri, j) for j in (0, 1, 2)]
            cond = {'eq': eq, 'ne': z3.Not(eq), 'lt': lt, 'gt': gt, 'le': z3.Not(gt), 'ge': z3.Not(lt), 'nl': z3.Not(lt), 'ng': z3.Not(gt)}[k]
            s1 = st.copy(); self.addc(s1, cond); s2 = st; self.addc(s2, z3.Not(cond))
            return [(s1, None), (s2, nx)]
        elif re.match(r'^b(eq|ne|lt|gt|le|ge|ns|so|nl|ng)(\+|-)?$', op):
            cri = int(o[0][2:]) if len(o) == 2 else 0; t = int(o[-1], 0); k = op[1:3]
            lt, gt, eq = [self.crbit(st, cri, j) for j in (0, 1, 2)]
            cond = {'eq': eq, 'ne': z3.Not(eq), 'lt': lt, 'gt': gt, 'le': z3.Not(gt), 'ge': z3.Not(lt), 'nl': z3.Not(lt), 'ng': z3.Not(gt)}.get(k)
            if cond is None: raise Unsupported(op)
            s1 = st.copy(); self.addc(s1, cond); s2 = st; self.addc(s2, z3.Not(cond))
            return [(s1, t), (s2, nx)]
        else: raise Unsupported(op + ' ' + a)
        return [(st, nx)]

    def cfg_dist(self, target):
        import collections
        succ = {}
        for a, x in self.ins.items():
            mn = x.mnemonic; nx = a + 4; out = []
            if mn == 'blr': out = []
            elif mn == 'bctr': out = sorted(self.jt_targets)
            elif mn in ('b', 'ba'): out = [int(x.op_str, 0)]
            elif mn.startswith('b') and mn not in ('bl', 'bla', 'bctrl', 'blrl') and not mn.endswith('lr'):
                g = re.search(r'(0x[0-9a-f]+)$', x.op_str); out = [nx] + ([int(g.group(1), 16)] if g else [])
            else: out = [nx]
            succ[a] = out
        pred = collections.defaultdict(list)
        for a, o in succ.items():
            for t in o: pred[t].append(a)
        dist = {target: 0}; q = collections.deque([target])
        while q:
            u = q.popleft()
            for v in pred[u]:
                if v not in dist: dist[v] = dist[u] + 1; q.append(v)
        return dist
    def search_relaxed(self, target, max_states=4000, loop_bound=4, deadline=60):
        """forced-entry search: branch conditions are SOFT. DFS toward the target by CFG distance; at the target maximise the number of satisfied branch conditions, later (nearer the block) conditions weighing more.
        returns ('SAT', st, model, violated_count, total) | ('UNKNOWN', reason)"""
        t0 = time.time(); dist = self.cfg_dist(target); work = [(State(), self.entry)]; n = 0; reason = None
        if self.entry not in dist: return ('UNKNOWN', 'block not CFG-reachable from the function entry')
        while work:
            if time.time() - t0 > deadline: return ('UNKNOWN', 'time budget')
            st, pc = work.pop()
            while True:
                if pc == target:
                    m = None; level = 'hard-memory-constraints'
                    for level in ('hard-memory-constraints', 'soft-memory-constraints', 'memory-constraints-dropped'):
                        o = z3.Optimize(); o.set('timeout', 15000)
                        if level == 'hard-memory-constraints': o.add(*st.cons)
                        elif level == 'soft-memory-constraints':
                            for c_ in st.cons: o.add_soft(c_, weight=1)
                        for k, cnd in enumerate(st.soft): o.add_soft(cnd, weight=k + 1)
                        for (da, dn) in getattr(st, 'datareads', []):
                            for k_ in range(dn): o.add_soft(z3.Select(st.mem0_init, BV(da + k_)) == BV(self.img.byte(da + k_) or 0, 8), weight=1)
                        if o.check() == z3.sat: break
                    else: break
                    m = o.model(); viol = sum(1 for cnd in st.soft if not z3.is_true(m.eval(cnd, model_completion=True)))
                    return ('SAT', st, m, viol, len(st.soft), level)
                if pc is None or pc not in self.ins or pc not in dist: break
                c = st.visits.get(pc, 0)
                if c >= loop_bound: break
                st.visits[pc] = c + 1; st.trace.append(pc); n += 1
                if n > max_states: return ('UNKNOWN', 'state budget')
                try: succ = self.step(st, self.ins[pc])
                except Unsupported as e: reason = reason or 'unsupported: %s' % e; break
                except (KeyError, ValueError) as e: reason = reason or 'operand: %s' % e; break
                nxt = [(s_, t_) for s_, t_ in succ if t_ is not None and t_ in dist]
                if not nxt: break
                nxt.sort(key=lambda e: dist[e[1]])
                for s_, t_ in nxt[1:][::-1]: work.append((s_, t_))
                st, pc = nxt[0]
        return ('UNKNOWN', reason or 'no CFG path within bounds')
    def search(self, target, max_states=4000, loop_bound=2, deadline=float(os.environ.get('SOLVE_DEADLINE', '60'))):
        """DFS over paths entry -> target. returns ('SAT', state, model) | ('UNSAT',) | ('UNKNOWN', reason)"""
        t0 = time.time(); work = [(State(), self.entry)]; nstates = 0; reason = None; found_path = False
        while work:
            if time.time() - t0 > deadline: return ('UNKNOWN', 'time budget')
            st, pc = work.pop(); st.steps += 1
            while True:
                if pc == target:
                    sv = z3.Optimize(); sv.set('timeout', 20000); sv.add(*st.cons)
                    for (da, dn) in getattr(st, 'datareads', []):
                        for k_ in range(dn): sv.add_soft(z3.Select(st.mem0_init, BV(da + k_)) == BV(self.img.byte(da + k_) or 0, 8))
                    res = sv.check(); found_path = True
                    if res == z3.sat: return ('SAT', st, sv.model())
                    break
                if pc is None or pc not in self.ins: break
                key = pc; c = st.visits.get(key, 0)
                if c >= loop_bound: break
                st.visits[key] = c + 1; st.trace.append(pc); nstates += 1
                if nstates > max_states: return ('UNKNOWN', 'state budget %d' % max_states)
                try: succ = self.step(st, self.ins[pc])
                except Unsupported as e: reason = reason or 'unsupported: %s' % e; break
                except (KeyError, ValueError) as e: reason = reason or 'operand: %s' % e; break
                if len(succ) >= 2:
                    ok = []
                    for s_, t_ in succ:
                        sv = z3.Solver(); sv.set('timeout', 5000); sv.add(*s_.cons)
                        if sv.check() != z3.unsat: ok.append((s_, t_))
                    for s_, t_ in ok[1:]: work.append((s_, t_))
                    if not ok: break
                    st, pc = ok[0]
                else:
                    st, pc = succ[0]
        if found_path: return ('UNSAT',)
        return ('UNKNOWN', reason or 'no CFG path within bounds') if reason else ('UNSAT-BOUNDED',)

def concretize(solver, st, model):
    """-> dict(regs={arg: value}, mem={addr: byte}, rets={call index: value}, calls=[(pc,target)])"""
    regs = {}
    for i in range(8):
        v = model.eval(z3.BitVec('arg%d' % i, 32), model_completion=True); regs[3 + i] = v.as_long()
    mem = {}
    for ea, n in st.reads:
        a = model.eval(ea, model_completion=True).as_long()
        for k in range(n):
            if ARENA_LO <= a + k < ARENA_LO + ARENA_SZ or STACK_TOP - 0x10000 <= a + k < STACK_TOP + 0x10000:
                mem[a + k] = model.eval(z3.Select(z3.Array('mem0', z3.BitVecSort(32), z3.BitVecSort(8)), z3.BitVecVal(a + k, 32)), model_completion=True).as_long()
    for (da, dn) in getattr(st, 'datareads', []):
        for k in range(dn):
            mem[da + k] = model.eval(z3.Select(z3.Array('mem0', z3.BitVecSort(32), z3.BitVecSort(8)), z3.BitVecVal(da + k, 32)), model_completion=True).as_long()
    rets = []
    for (pc, t, kind) in st.calls:
        nm = z3.BitVec('ret%x_r3_' % pc, 32)
        rets.append(None)
    ind = []
    for pc_, ea_, ak_ in getattr(st, 'indirect', []):
        try: ind.append((pc_, None if ea_ is None else model.eval(ea_, model_completion=True).as_long(), ak_))
        except Exception: ind.append((pc_, None, ak_))
    return dict(regs=regs, mem=mem, calls=st.calls, indirect=ind, callargs=list(getattr(st, 'callargs', [])))

def replay(img, entry, target, conc, rets_by_pc, deadline_insns=200000):
    """unicorn replay on the stock image. returns (hit: bool, reason)"""
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED, UC_HOOK_MEM_READ_UNMAPPED, UC_HOOK_MEM_WRITE_UNMAPPED
    from unicorn.ppc_const import UC_PPC_REG_PC, UC_PPC_REG_LR, UC_PPC_REG_1
    uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 + UC_MODE_BIG_ENDIAN)
    for vm, vs, fo, fs, _nm in img.segs:
        if vs == 0: continue
        lo = vm & ~0xfff; hi = (vm + vs + 0xfff) & ~0xfff
        try: uc.mem_map(lo, hi - lo)
        except Exception: pass
        uc.mem_write(vm, img.d[fo:fo+min(fs, vs)])
    uc.mem_map(ARENA_LO, ARENA_SZ); uc.mem_map(STACK_TOP - 0x10000, 0x20000)
    for a, b in conc['mem'].items():
        try: uc.mem_write(a, bytes([b]))
        except Exception: pass
    for k, v in conc['regs'].items(): uc.reg_write(UC_PPC_REG_1 + k - 1 if False else 3 + k - 3 and getattr(__import__('unicorn.ppc_const', fromlist=['x']), 'UC_PPC_REG_%d' % k), v)
    import unicorn.ppc_const as pc_
    uc.reg_write(pc_.UC_PPC_REG_1, STACK_TOP); uc.reg_write(UC_PPC_REG_LR, 0xdead0000)
    state = {'hit': False, 'n': 0, 'why': 'target not executed', 'seen': {}, 'mapped': []}
    callpcs = {pc for (pc, t, k) in conc['calls']}; imps_ = import_stubs(img)
    def hook(u, addr, size, ud):
        state['n'] += 1
        if addr == target: state['hit'] = True; u.emu_stop(); return
        if addr == 0xdead0000: u.emu_stop(); state['why'] = 'returned to caller without reaching the block'; return
        if state['n'] > deadline_insns: u.emu_stop(); state['why'] = 'instruction budget'; return
        if addr in callpcs:                                    # stub the call: r3 := the model's return, skip the call
            ct_ = next((t for (p_, t, k_) in conc['calls'] if p_ == addr), None); nm_ = imps_.get(ct_, '').lstrip('_')
            if nm_ in ('memset', 'bzero'):
                n_ = u.reg_read(pc_.UC_PPC_REG_5 if nm_ == 'memset' else pc_.UC_PPC_REG_4); v_ = (u.reg_read(pc_.UC_PPC_REG_4) & 0xff) if nm_ == 'memset' else 0
                if 0 < n_ <= 0x400:
                    try: u.mem_write(u.reg_read(pc_.UC_PPC_REG_3), bytes([v_]) * n_)
                    except Exception: pass
            q = rets_by_pc.get(addr) or [0]; i = state['seen'].get(addr, 0); state['seen'][addr] = i + 1
            u.reg_write(pc_.UC_PPC_REG_3, q[min(i, len(q) - 1)]); u.reg_write(UC_PPC_REG_PC, addr + 4)
    def unm(u, access, address, size, value, ud):          # replay environment: a data access outside every mapped page gets a zero page (the model's constraints do not cover untouched memory)
        if len(state['mapped']) > 64: return False
        pg = address & ~0xfff
        try: u.mem_map(pg, 0x1000); state['mapped'].append(pg); return True
        except Exception: return False
    uc.hook_add(UC_HOOK_CODE, hook); uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED, unm)
    from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
    wr_ = set(); srd = {}
    def mw_(u, acc, a, sz, val, ud):
        for i_ in range(sz): wr_.add(a + i_)
    def mr_(u, acc, a, sz, val, ud):                          # initial stack bytes the path reads BEFORE writing them (the model's zero stack default hides them: a real run has fill there)
        if STACK_TOP - 0x400 <= a < STACK_TOP + 0x400:
            for i_ in range(sz):
                if (a + i_) not in wr_ and (a + i_) not in srd: srd[a + i_] = int.from_bytes(u.mem_read(a + i_, 1), 'big')
    uc.hook_add(UC_HOOK_MEM_WRITE, mw_); uc.hook_add(UC_HOOK_MEM_READ, mr_); conc['_stackreads'] = srd
    skipped = []; pcnow = entry
    for _try in range(6):
        try: uc.emu_start(pcnow, 0xdead0000, count=deadline_insns + 10); break
        except Exception as e:
            if state['hit']: break
            try: pcnow = uc.reg_read(UC_PPC_REG_PC); w = int.from_bytes(uc.mem_read(pcnow, 4), 'big')
            except Exception: state['why'] = 'fault: %s' % e; break
            if 'EXCEPTION' in str(e) and len(skipped) < 5:                       # CPU exception (an instruction unicorn does not implement): log and step over it
                skipped.append('%x:%08x' % (pcnow, w)); pcnow += 4; continue
            state['why'] = 'fault: %s at %x' % (e, pcnow); break
    if skipped: state['why'] += ' [skipped-unemulated-insns %s]' % ','.join(skipped); state['skipped'] = skipped
    return state['hit'], state['why'] + ('' if not state.get('skipped') or not state['hit'] else '; REPLAY-SKIPPED-INSN')

import struct, bisect
def import_stubs(img):
    """stub address -> imported symbol name (32-bit Mach-O: __picsymbolstub1 / __symbol_stub, indirect symbol table)."""
    d = img.d; out = {}
    nc = struct.unpack('>I', d[16:20])[0]; p = 28; symoff = nsyms = stroff = indoff = nind = 0; secs = []
    for _ in range(nc):
        cmd, cs = struct.unpack('>II', d[p:p+8])
        if cmd == 1:
            nsec = struct.unpack('>I', d[p+48:p+52])[0]
            for i in range(nsec):
                q = p + 56 + 68 * i; addr, size = struct.unpack('>2I', d[q+32:q+40]); fl, r1, r2 = struct.unpack('>3I', d[q+56:q+68]); secs.append((addr, size, fl, r1, r2))
        elif cmd == 2: symoff, nsyms, stroff = struct.unpack('>3I', d[p+8:p+20]) if False else (struct.unpack('>I', d[p+8:p+12])[0], struct.unpack('>I', d[p+12:p+16])[0], struct.unpack('>I', d[p+16:p+20])[0])
        elif cmd == 0xb: indoff, nind = struct.unpack('>II', d[p+56:p+64])
        p += cs
    for addr, size, fl, r1, r2 in secs:
        if fl & 0xff != 8 or not r2 or not size: continue
        for k in range(size // r2):
            idx = r1 + k
            if idx >= nind: break
            si = struct.unpack('>I', d[indoff + 4 * idx: indoff + 4 * idx + 4])[0]
            if si >= nsyms: continue
            strx = struct.unpack('>I', d[symoff + 12 * si: symoff + 12 * si + 4])[0]
            out[addr + k * r2] = d[stroff + strx: d.index(b'\0', stroff + strx)].decode('latin1')
    return out


LEDGER_DIR = os.environ.get('SR_LEDGERS', '')
def load_ledgers():
    m = {}
    for t in ('rz', 'ctx', 'imp'):
        f = os.path.join(LEDGER_DIR, '%s_real.tsv' % t)
        if not LEDGER_DIR or not os.path.exists(f): continue
        for l in open(f):
            p = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(p) < 4: continue
            m.setdefault(p[2].lower(), []).append((t, p[1]))
    return m
def arity_of(entry):
    """number of declared arguments of the function at stock address ENTRY from the ledgers (col 6: one char per argument, '-' none); None if unknown"""
    for t in ('rz', 'ctx', 'imp'):
        f = os.path.join(LEDGER_DIR or '', '%s_real.tsv' % t)
        if not os.path.exists(f): continue
        for l in open(f):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) > 5 and q[2].lower() == '%x' % entry: return 0 if q[5] == '-' else len(q[5])
    return None
def load_nm(path):
    d = {}; byaddr = {}
    if path and os.path.exists(path):
        for l in open(path):
            p = l.split()
            if len(p) == 3 and re.match(r'^[0-9a-f]{8}$', p[0]): d[p[2]] = int(p[0], 16)
    return d
def rebuilt_data_addr(img, nm, a):
    """stock data address a -> rebuilt address: the rebuilt corpus names anonymous data DAT_/DOUBLE_/FLOAT_<stock addr>; named symbols match by name"""
    for nme, ra in nm.items():
        if re.search(r'_%08x$' % (a & ~3), nme) or re.search(r'_%08x$' % a, nme): return ra + (a - (a & ~3)) if nme.endswith('%08x' % (a & ~3)) else ra
    import bisect
    k = bisect.bisect_right(img.addrs, a) - 1
    if k >= 0:
        sa = img.addrs[k]; sn = img.syms[sa]
        if sn in nm and a - sa < 0x1000: return nm[sn] + (a - sa)
    return None

def emit_spec(fn, blk, conc, rets, path, rowname, img, nm):
    """fnfuzz FNFUZZ_GRAPHSPEC for one block + FNFUZZ_DATA file for global pokes. Pointer args / pointer-valued words that equal a node base become `ptr` (this also expresses pointer-equality guards:
    arg0 == *(arg1+52) is a node pointer stored at +52 of the arg1 node); scalar words `set`; global-data word pokes become `gset @SRD_<addr> VALUE` with a data-file line `SRD_<addr> stock rebuilt`
    (rebuilt address found from the corpus symbol names; unresolved -> `# NEEDS-DATA-MAP`). Callee returns cannot be forced in the real run: `# CALLRET` comments. Returns (data_lines, unresolved)."""
    inA = lambda v: ARENA_LO <= v < ARENA_LO + ARENA_SZ
    for a_, v_ in conc.get('_stackreads', {}).items(): conc['mem'].setdefault(a_, v_)
    words = {}; datab = {}; stackb = {}
    for a in sorted(conc['mem']):
        if inA(a): words.setdefault(a & ~3, 0)
        elif STACK_TOP - 0x10000 <= a < STACK_TOP + 0x10000: stackb[a - STACK_TOP] = conc['mem'][a]
        else: datab[a] = conc['mem'][a]
    for w in list(words):
        words[w] = 0
        for k in range(4): words[w] |= conc['mem'].get(w + k, 0) << (8 * (3 - k))
    bases = {v for k, v in conc['regs'].items() if inA(v)}
    for w_ in {a_ & ~3 for a_ in datab}:                         # a global data cell the model sets to an arena address: the spec builds a node there and the cell gets `gset NAME &TYPE` (cov8)
        v_ = 0
        for k_ in range(4): v_ |= (datab.get(w_ + k_) if datab.get(w_ + k_) is not None else (img.byte(w_ + k_) or 0)) << (8 * (3 - k_))
        if inA(v_): bases.add(v_ & ~3)
    bases |= {v for vl in rets.values() for v in vl if inA(v) and v & 3 == 0}      # a callee returning a model pointer: the spec builds a node there and the forced return becomes `*TYPE` (fnfuzz cov4)
    changed = True
    while changed:
        changed = False
        for w, v in words.items():
            if inA(v) and v not in bases and v & 3 == 0: bases.add(v); changed = True
    bl = sorted(bases); safe = re.sub(r'\W', '_', fn)[:40]
    ln = ['# %s block %x: solver model (solve_reach.py, stock-replay verified); arena 0x%x; one node per pointer target' % (fn, blk, ARENA_LO)]
    import zlib
    pre = 'SR_%s_%x' % (safe, blk)
    if len('%s_N%d' % (pre, len(bl))) > 31: pre = 'SR%08x' % zlib.crc32(pre.encode())      # fnfuzz type names must fit 31 chars (32-byte buffer, longer specs are REJECTED); same scheme as H's staging rename
    names = {b: '%s_N%d' % (pre, i) for i, b in enumerate(bl)}
    slots = {}; seen_k = {}; slot_fail = []                  # indirect calls: arena cell address -> (callback idx, return value); a cell serving several calls must want one value
    argslots = {}
    for pc_, A_, ak_ in conc.get('indirect', []):
        k_ = seen_k.get(pc_, 0); seen_k[pc_] = k_ + 1; rv_ = (rets.get(pc_) or [0])[k_] if k_ < len(rets.get(pc_) or []) else 0
        if ak_ is not None:
            if ak_ in argslots and argslots[ak_][1] != rv_: slot_fail.append((pc_, None))
            else: argslots.setdefault(ak_, (100 + ak_, rv_))
            continue
        if A_ is None or not inA(A_) or A_ & 3: slot_fail.append((pc_, A_)); continue
        if A_ in slots and slots[A_][1] != rv_: slot_fail.append((pc_, A_)); continue
        if A_ not in slots: slots[A_] = (len(slots), rv_)
    for ak_ in sorted(argslots): argslots[ak_] = (len(slots) + sorted(argslots).index(ak_), argslots[ak_][1])
    if len(slots) > 16: slot_fail += [(0, a) for a in list(slots)[16:]]; slots = dict(list(slots.items())[:16])
    emitted_ = set()
    for i, b in enumerate(bl):
        bb = b & ~3                                              # an unaligned base: the node is built at the aligned address and the ARGUMENT carries the delta (`arg N ptr TYPE 100 +D`, fnfuzz cov8)
        end = bl[i+1] if i + 1 < len(bl) else b + 0x400      # the LAST node may be accessed far beyond 0x40 bytes (it used to be cut at 0x40 and its pointer fields silently dropped)
        size = max(8, min(end - bb, 0x400)); fl = []
        for w in sorted(words):
            if bb <= w < bb + size:
                v = words[w]; off = w - bb
                if w in slots: emitted_.add(w); fl.append('  fnq 0x%x %d 0x%x' % (off, slots[w][0], slots[w][1]))     # the indirect call loads its target from this cell: point it at a recording stub that returns the model's value
                elif inA(v) and v in names: fl.append('  ptr 0x%x %s' % (off, names[v]))
                elif v: fl.append('  set 0x%x 0x%x' % (off, v))
        size = max(size, ((max([w - bb for w in words if bb <= w < bb + size], default=0) + 4 + 7) & ~7))
        ln.append('type %s 0x%x' % (names[b], size)); ln += fl
    slot_fail += [(0, a_) for a_ in slots if a_ not in emitted_]          # the cell is in no node the spec builds: it would silently stay 0
    ln += ['# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x%x cell %s' % (pc_, 'unknown' if a_ is None else '0x%x' % a_) for pc_, a_ in slot_fail]
    ln.append('func %s' % (rowname or fn))
    for k in range(3, 11):
        v = conc['regs'].get(k, 0)
        if (k - 3) in argslots: ln.append('  arg %d fnq %d 0x%x' % (k - 3, argslots[k - 3][0], argslots[k - 3][1]))      # the callee calls this argument: a recording stub that returns the model's value
        elif v in names: ln.append('  arg %d ptr %s%s' % (k - 3, names[v], (' 100 +%d' % (v & 3)) if v & 3 else ''))      # an unaligned base: node at the aligned address, +delta on the argument (cov8)
        elif v: ln.append('  arg %d pick 0x%x' % (k - 3, v))
        elif k in conc['regs'] and (k in conc.get('_homeargs', {}) or k - 3 < (conc.get('_arity') if conc.get('_arity') is not None else 0)): ln.append('  arg %d pick 0x0' % (k - 3))      # the model needs a ZERO here: without this line the harness draws a random argument
    data_lines = []; unresolved = []
    dw = {}
    for a in datab: dw.setdefault(a & ~3, None)
    for w in sorted(dw):
        val = 0; chg = False
        for k in range(4):
            bv = datab.get(w + k); ib = img.byte(w + k) or 0
            if bv is not None and bv != ib: chg = True
            val |= (bv if bv is not None else ib) << (8 * (3 - k))
        if not chg: continue
        ra = rebuilt_data_addr(img, nm, w)
        if ra is None: unresolved.append(w); ln.append('# NEEDS-DATA-MAP: stock 0x%x := 0x%08x (no rebuilt address found)' % (w, val)); continue
        nme = 'SRD_%x' % w; data_lines.append('%s\t%x\t%x' % (nme, w, ra)); ln.append(('gset %s &%s%s' % (nme, names[val & ~3], (' +%d' % (val & 3)) if val & 3 else '')) if inA(val) and (val & ~3) in names else 'gset %s 0x%x' % (nme, val))
    outs = {}; left = {}                                        # initial stack bytes the path reads: attribute each to the LAST earlier call that was passed a stack address covering it (an out-parameter the callee writes)
    for o_, b_ in sorted(stackb.items()):
        best = None
        for ci, (pc_, ca_) in enumerate(conc.get('callargs', [])):
            for k_, A_ in ca_.items():
                if A_ <= o_ < A_ + 0x80: best = (ci, pc_, k_, A_)
        if best: outs.setdefault(best, {})[o_ - best[3]] = b_
        else: left[o_] = b_
    homeargs = {}                                               # bytes in the register-parameter HOME words (+0x18..+0x37 above the entry SP): the callee's prologue stores the incoming r3..r10 there, so a poke would be overwritten; the model's bytes are really the ARGUMENT REGISTERS
    for o_ in sorted(left):
        if 0x18 <= o_ < 0x38:
            k_ = 3 + (o_ - 0x18) // 4; homeargs.setdefault(k_, {})[(o_ - 0x18) % 4] = left[o_]
    for k_, bm_ in homeargs.items():
        if len(bm_) == 4:
            w_ = int.from_bytes(bytes(bm_[i_] for i_ in range(4)), 'big')
            if conc['regs'].get(k_, 0) in (0, w_): conc['regs'][k_] = w_; conc.setdefault('_homeargs', {})[k_] = w_
    left = {o_: b_ for o_, b_ in left.items() if not (0x18 <= o_ < 0x38 and (3 + (o_ - 0x18) // 4) in conc.get('_homeargs', {}))}
    sprel = []                                                  # a 32-bit stack word that is an OFFSET from the entry SP to an arena node (add r9,r1,r0 ...; the callee adds its own displacement): word = argK + D - SP (fnfuzz STACKPOKE `+0xOFF:argK+0xD-sp`)
    for o_ in sorted(left):
        if o_ % 4 or any(o_ + i_ not in left for i_ in range(4)): continue
        w_ = int.from_bytes(bytes(left[o_ + i_] for i_ in range(4)), 'big'); a_ = (STACK_TOP + w_) & 0xffffffff
        if ARENA_LO - 0x100 <= a_ < ARENA_LO + ARENA_SZ:
            for k_ in range(3, 11):
                b_ = conc['regs'].get(k_)
                if b_ in bl and -0x100 <= a_ - b_ < 0x400: sprel.append((o_, k_ - 3, a_ - b_)); break
    for o_, k_, d_ in sprel:
        for i_ in range(4): left.pop(o_ + i_, None)
        ln.append('# STACKPOKE-SP +0x%x arg%d%s0x%x   (the word at entry-SP+0x%x is an offset from the SP to the node of argument %d: word = arg%d + D - SP)' % (o_, k_, '+' if d_ >= 0 else '-', abs(d_), o_, k_, k_))
    stkargs = {}                                                # bytes in the caller-stack parameter words (+0x38..+0x57 = the 9th..16th integer parameters): the harness owns these words, set them with `arg 8..15` (a poke would collide with the harness's own stack args)
    for o_ in sorted(left):
        if 0x38 <= o_ < 0x58: stkargs.setdefault(8 + (o_ - 0x38) // 4, {})[(o_ - 0x38) % 4] = left[o_]
    for n_, bm_ in stkargs.items():
        conc.setdefault('_stkargs', {})[n_] = int.from_bytes(bytes(bm_.get(i_, 0) for i_ in range(4)), 'big')
    left = {o_: b_ for o_, b_ in left.items() if not (0x38 <= o_ < 0x58)}
    if conc.get('_stkargs'):
        fi_ = max(i_ for i_, l_ in enumerate(ln) if l_.startswith('func ')); aj_ = fi_ + 1
        while aj_ < len(ln) and ln[aj_].startswith('  arg '): aj_ += 1
        for n_, w_ in sorted(conc['_stkargs'].items()): ln.insert(aj_, '  arg %d pick 0x%x' % (n_, w_)); aj_ += 1      # caller-stack parameter word N-8 (harness-owned: arg 8..15)
    stackb = left
    if stackb: ln.append('# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): %s - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec' % ' '.join('%+#x=%02x' % (o, b) for o, b in sorted(stackb.items())))
    for pc, vl in sorted(rets.items()): ln.append('# CALLRET at 0x%x returns %s (stubbed in the stock replay; the real callee decides in the differential)' % (pc, ','.join('0x%x' % v for v in vl)))
    conc['_names'] = names
    open(path, 'w').write('\n'.join(ln) + '\n')
    return data_lines, unresolved

def fault_plan(img, st, model):
    """callee returns the model NEEDS (constrained ret vars), as (FNFUZZ_FAULT items for import callees, notes for internal callees).  Nth = ordinal of the call among the calls to that import along the path."""
    stubs = import_stubs(img); vals = retvals(model); byname = {}; occ = {}
    for nme, v in vals.items():
        m = re.match(r'ret([0-9a-f]+)_r3_(\d+)$', nme); byname.setdefault(int(m.group(1), 16), []).append((int(m.group(2)), v))
    for pc in byname: byname[pc].sort()
    seen_pc = {}; ordn = {}; faults = []; internal = []; addrs = sorted(img.syms)
    defs = {}                                                   # names DEFINED in this image that are called through a bind stub: the real run executes them natively (they are not interposed imports): force them with STUBFN at their definition address
    for a_, n_ in img.syms.items(): defs.setdefault(n_, a_)
    for pc, t, kind in st.calls:
        k = seen_pc.get(pc, 0); seen_pc[pc] = k + 1
        nm = stubs.get(t) if t is not None else None
        if nm and nm in defs:                                   # intra-image function behind a stub
            da_ = defs[nm]
            need = byname.get(pc, [])
            v_ = need[seen_pc[pc] - 1][1] if seen_pc[pc] - 1 < len(need) else 0
            internal.append('0x%x %s returns 0x%x' % (da_, nm, v_)); continue
        if nm: ordn[nm] = ordn.get(nm, 0) + 1
        need = byname.get(pc, [])
        if k < len(need):
            v = need[k][1]
            if nm: faults.append('%s:%d:0x%x' % (nm[1:] if nm.startswith('_') else nm, ordn[nm], v))
            else:
                j = bisect.bisect_right(addrs, t) - 1 if t is not None else -1
                internal.append('0x%x %s returns 0x%x' % (t or 0, img.syms[addrs[j]] if j >= 0 and addrs[j] == t else 'indirect', v))
        elif t is not None and not nm:                                 # a direct internal call whose return the path does not constrain: the real run executes the REAL callee on the model's state (which may fault) unless it is stubbed; the replay stubbed it
            j = bisect.bisect_right(addrs, t) - 1
            internal.append('0x%x %s returns 0x0' % (t, img.syms[addrs[j]] if j >= 0 and addrs[j] == t else 'indirect'))
    return faults, internal

def solve_block(img, fn, blk, entry, end, maxs, alts=3):
    """adaptive loop bound 2,4,8,16 (stop at the first SAT or a budget/unsupported UNKNOWN); returns (kind, payload...)"""
    sv = Solver(img, entry, end); last = None
    for lb in (2, 4, 8, 16):
        r = sv.search(blk, max_states=maxs * (1 if lb <= 2 else 5), loop_bound=lb); last = (r, lb)
        if r[0] == 'SAT' or r[0] == 'UNKNOWN': break
    return sv, last

def retvals(model):
    return {d.name(): model[d].as_long() for d in model.decls() if re.match(r'ret[0-9a-f]+_r3_\d+$', d.name())}
def model_rets(model):
    """pc -> [r3 returns in call order along the path] (a call site in a loop is visited several times)"""
    tmp = {}
    for nme, v in retvals(model).items():
        m = re.match(r'ret([0-9a-f]+)_r3_(\d+)$', nme); tmp.setdefault(int(m.group(1), 16), []).append((int(m.group(2)), v))
    return {pc: [v for _, v in sorted(l)] for pc, l in tmp.items()}

def alt_models(sv, st, first_model, n):
    """up to n further models whose callee return values differ from all earlier ones (callee stub alternatives)"""
    out = []; seen = [retvals(first_model)]
    names = list(seen[0])
    if not names: return out
    for _ in range(n):
        o = z3.Optimize(); o.set('timeout', 15000); o.add(*st.cons)
        for rv in seen: o.add(z3.Or(*[z3.BitVec(nm, 32) != z3.BitVecVal(rv.get(nm, 0), 32) for nm in names]))
        if o.check() != z3.sat: break
        m = o.model(); out.append(m); seen.append(retvals(m))
    return out

def main():
    args = sys.argv[1:]
    if len(args) < 3: print(__doc__); sys.exit(2)
    macho, tsv, outd = args[:3]; funcs = set(); blocks = set(); maxs = 4000
    i = 3
    while i < len(args):
        if args[i] == '--func': funcs.add(args[i+1]); i += 2
        elif args[i] == '--block': blocks.add(int(args[i+1], 16)); i += 2
        elif args[i] == '--max-states': maxs = int(args[i+1]); i += 2
        else: i += 1
    os.makedirs(outd, exist_ok=True); img = Image(macho); rows = []
    for l in open(tsv):
        if l.startswith('#') or not l.strip(): continue
        rows.append(l.rstrip('\n').split('\t'))
    ledger = load_ledgers(); nm = load_nm(os.environ.get('SR_REBUILT_NM', ''))
    res = open(os.path.join(outd, 'results.tsv'), 'a'); cmds = open(os.path.join(outd, 'g5_cmds.tsv'), 'a')
    for p in rows:
        fn, blk, cls = p[0], int(p[1], 16), p[2]
        if funcs and fn not in funcs: continue
        if blocks and blk not in blocks: continue
        fe = img.func_of(blk)
        if not fe: res.write('%s\t%x\t%s\tUNKNOWN\tno function\t0\n' % (fn, blk, cls)); continue
        entry, end = fe; t0 = time.time()
        sv, (r, lb) = solve_block(img, fn, blk, entry, end, maxs)
        verdict = reason = None
        if r[0] == 'SAT':
            _, st, model = r; stub = ['%x' % pc for pc, t, k in st.calls]; attempts = [model] + alt_models(sv, st, model, 3 if st.calls else 0)
            hits = []; first = None
            for mi, mdl in enumerate(attempts):
                conc = concretize(sv, st, mdl); rets = model_rets(mdl); hit, why = replay(img, entry, blk, conc, rets); hits.append((hit, why, conc, rets, mdl))
            okm = [h for h in hits if h[0]]
            hit, why, conc, rets, mdl_ = (okm[0] if okm else hits[0])
            zero = dict(regs={k: 0 for k in conc['regs']}, mem={}, calls=conc['calls'])
            zhit, _w = replay(img, entry, blk, zero, {}) if hit else (None, '')
            lrows = ledger.get('%x' % entry, []); lt, lname = (lrows[0] if lrows else (None, None))
            faults, internal = fault_plan(img, st, mdl_)
            conc['_arity'] = arity_of(entry)
            dl, unres = emit_spec(fn, blk, conc, rets, os.path.join(outd, '%s_%x.spec' % (fn, blk)), lname, img, nm)
            nmz = conc.get('_names', {})
            def _ptr(v_): return '*' + nmz[v_] if v_ in nmz and ARENA_LO <= v_ < ARENA_LO + ARENA_SZ else '0x%x' % v_
            faults = [re.sub(r'0x([0-9a-f]+)$', lambda m_: _ptr(int(m_.group(1), 16)), f_) for f_ in faults]
            internal = [re.sub(r'returns 0x([0-9a-f]+)$', lambda m_: 'returns ' + _ptr(int(m_.group(1), 16)), t_) for t_ in internal]
            if faults or internal:
                with open(os.path.join(outd, '%s_%x.spec' % (fn, blk)), 'a') as sf:
                    if faults: sf.write('# FNFUZZ_FAULT=%s   (import callees: force these returns in an interposed (imp) run)\n' % ','.join(faults))
                    for t_ in internal: sf.write('# INTERNAL-CALLEE %s: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)\n' % t_)
            if dl: open(os.path.join(outd, '%s_%x.data' % (fn, blk)), 'w').write('\n'.join(dl) + '\n')
            json.dump(dict(func=fn, block='%x' % blk, regs={str(k): v for k, v in conc['regs'].items()}, mem={'%x' % a: b for a, b in sorted(conc['mem'].items())}, rets={'%x' % k: v for k, v in rets.items()}, trace=['%x' % a for a in st.trace], loop_bound=lb), open(os.path.join(outd, '%s_%x.json' % (fn, blk)), 'w'))
            verdict = 'REACHED' if hit else 'SOLVED-NOT-REPLAYED'
            reason = ('stubbed-callee:' + ','.join(stub) if stub else 'no-calls') + ('' if hit else '; replay: ' + why) + ('; control-zero-input-also-hits' if zhit else '') + ('; REPLAY-SKIPPED-INSN' if hit and 'REPLAY-SKIPPED-INSN' in why else '')
            if stub: reason += '; alt-callee-returns-reached=%d/%d' % (sum(1 for h in hits[1:] if h[0]), len(hits) - 1)
            if unres: reason += '; needs-data-map:%d' % len(unres)
            reason += '; loopbound=%d' % lb
            if hit and lname:
                envp = ("FNFUZZ_FAULT='%s' " % ','.join(faults)) if faults else ''
                stk = any(STACK_TOP - 0x10000 <= a_ < STACK_TOP + 0x10000 for a_ in conc['mem'])
                note = ','.join(x for x in (('imp-ledger-row-needed' if faults and lt != 'imp' else ''), ('internal-callee-stubfn' if internal else ''), ('stack-dependent' if stk else '')) if x) or '-'
                cmds.write('%s\t%x\t%s\t%s\t%ssh ~/rung3/fnf_F/solver_run.sh %s %s %s_%x.spec %s 20\t%s\n' % (fn, blk, lt, lname, envp, lname, lt, fn, blk, ('%s_%x.data' % (fn, blk)) if dl else '-', note)); cmds.flush()
        elif r[0] == 'UNSAT': verdict, reason = 'UNSAT-WITHIN-LOOPBOUND-%d' % lb, 'every CFG path to the block has an unsatisfiable condition (exhaustive up to loop bound %d, calls stubbed, FP compares free)' % lb
        elif r[0] == 'UNSAT-BOUNDED': verdict, reason = 'NO-PATH-WITHIN-LOOPBOUND-%d' % lb, 'no CFG path reaches the block within the loop bound (exhaustive up to %d)' % lb
        else: verdict, reason = 'UNKNOWN', r[1]
        res.write('%s\t%x\t%s\t%s\t%s\t%.1f\n' % (fn, blk, cls, verdict, reason, time.time() - t0)); res.flush()
        print('%s\t%x\t%s\t%s\t%s' % (fn, blk, cls, verdict, reason))
if __name__ == '__main__': main()
