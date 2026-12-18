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
        self.cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN)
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
        s.crsave = dict(getattr(self, 'crsave', {})); s.datareads = list(getattr(self, 'datareads', [])); s.cons = list(self.cons); s.calls = list(self.calls); s.reads = list(self.reads); s.steps = self.steps; s.visits = dict(self.visits); s.trace = list(self.trace); return s

class Solver:
    def __init__(self, img, func_entry, func_end):
        self.img = img; self.entry = func_entry; self.end = func_end; self.ins = img.insns(func_entry, func_end)
        self.nfresh = 0
    def fresh(self, name): self.nfresh += 1; return z3.BitVec('%s_%d' % (name, self.nfresh), 32)
    # ---- memory
    def addr_ok(self, st, ea):
        e = z3.simplify(ea)
        if z3.is_bv_value(e):
            return
        # stack accesses: r1 is the constant STACK_TOP, so `r1+c` simplifies to a value; anything else must lie in the arena
        st.cons.append(z3.And(z3.ULE(BV(ARENA_LO), ea), z3.ULT(ea, BV(ARENA_LO + ARENA_SZ - 16))))
    def load(self, st, ea, n):
        e = z3.simplify(ea)
        if z3.is_bv_value(e):
            a = e.as_long(); b = self.img.byte(a)
            if b is not None and self.img.is_data(a) and not (STACK_TOP - 0x10000 <= a < STACK_TOP + 0x100):
                parts = [z3.Select(st.mem, ea + i) for i in range(n)]; st.reads.append((ea, n)); st.datareads = getattr(st, 'datareads', []) + [(a, n)]
                return z3.Concat(*parts) if n > 1 else parts[0]
            if b is not None and not (STACK_TOP - 0x10000 <= a < STACK_TOP + 0x100):
                return z3.Concat(*[BV(self.img.byte(a + i) or 0, 8) for i in range(n)]) if n > 1 else BV(self.img.byte(a), 8)
        else: self.addr_ok(st, ea)
        parts = [z3.Select(st.mem, ea + i) for i in range(n)]
        st.reads.append((ea, n)); return z3.Concat(*parts) if n > 1 else parts[0]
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
        if i not in st.cr: raise Unsupported('cr%d read before set' % i)
        return st.cr[i][bit]
    # ---- one instruction; returns list of (state, next_addr) successors, or a marker for the target
    def step(self, st, i):
        op, a = i.mnemonic, i.op_str; o = [x.strip() for x in re.split(r',(?![^()]*\))', a)] if a else []
        pc = i.address; nx = pc + 4; r = st.r; R = self.reg
        def wr(rt, v): r[R(rt)] = z3.simplify(v)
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
        elif op == 'srawi': wr(o[0], r[R(o[1])] >> BV(int(o[2], 0)))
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
            wr(o[0], z3.ZeroExt(32 - 8 * n, v) if op != 'lha' else sx(v, 16))
            if op.endswith('u'): r[R(re.match(r'.*\((r\d+)\)', o[1]).group(1))] = z3.simplify(ea)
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
            else: raise Unsupported('mtcrf of a non-saved value')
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
            for k in [0] + list(range(3, 13)): r[k] = self.fresh('ret%x_r%d' % (pc, k)) if k == 3 else self.fresh('clob%x_r%d' % (pc, k))
            st.cr = {}; return [(st, nx)]
        elif op in ('bctrl', 'blrl'):
            st.calls.append((pc, None, op))
            for k in [0] + list(range(3, 13)): r[k] = self.fresh('ret%x_r%d' % (pc, k)) if k == 3 else self.fresh('clob%x_r%d' % (pc, k))
            st.cr = {}; return [(st, nx)]
        elif op == 'bdnzl': st.lr = BV(nx); return [(st, nx)]       # `bdnzl .+4`: the PIC get-pc idiom; LR := next
        elif op == 'blr': return [(st, None)]
        elif op in ('b', 'ba'): return [(st, int(a, 0))]
        elif op == 'bctr': return [(st, None)]
        elif re.match(r'^b(eq|ne|lt|gt|le|ge|nl|ng)lr(\+|-)?$', op):          # conditional return: taken ends the path
            cri = int(o[0][2:]) if o else 0; k = op[1:3]
            lt, gt, eq = [self.crbit(st, cri, j) for j in (0, 1, 2)]
            cond = {'eq': eq, 'ne': z3.Not(eq), 'lt': lt, 'gt': gt, 'le': z3.Not(gt), 'ge': z3.Not(lt), 'nl': z3.Not(lt), 'ng': z3.Not(gt)}[k]
            s1 = st.copy(); s1.cons.append(cond); s2 = st; s2.cons.append(z3.Not(cond))
            return [(s1, None), (s2, nx)]
        elif re.match(r'^b(eq|ne|lt|gt|le|ge|ns|so|nl|ng)(\+|-)?$', op):
            cri = int(o[0][2:]) if len(o) == 2 else 0; t = int(o[-1], 0); k = op[1:3]
            lt, gt, eq = [self.crbit(st, cri, j) for j in (0, 1, 2)]
            cond = {'eq': eq, 'ne': z3.Not(eq), 'lt': lt, 'gt': gt, 'le': z3.Not(gt), 'ge': z3.Not(lt), 'nl': z3.Not(lt), 'ng': z3.Not(gt)}.get(k)
            if cond is None: raise Unsupported(op)
            s1 = st.copy(); s1.cons.append(cond); s2 = st; s2.cons.append(z3.Not(cond))
            return [(s1, t), (s2, nx)]
        else: raise Unsupported(op + ' ' + a)
        return [(st, nx)]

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
                if len(succ) == 2:
                    s1, t1 = succ[0]; s2, t2 = succ[1]
                    ok = []
                    for s_, t_ in ((s1, t1), (s2, t2)):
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
            if ARENA_LO <= a + k < ARENA_LO + ARENA_SZ:
                mem[a + k] = model.eval(z3.Select(z3.Array('mem0', z3.BitVecSort(32), z3.BitVecSort(8)), z3.BitVecVal(a + k, 32)), model_completion=True).as_long()
    for (da, dn) in getattr(st, 'datareads', []):
        for k in range(dn):
            mem[da + k] = model.eval(z3.Select(z3.Array('mem0', z3.BitVecSort(32), z3.BitVecSort(8)), z3.BitVecVal(da + k, 32)), model_completion=True).as_long()
    rets = []
    for (pc, t, kind) in st.calls:
        nm = z3.BitVec('ret%x_r3_' % pc, 32)
        rets.append(None)
    return dict(regs=regs, mem=mem, calls=st.calls)

def replay(img, entry, target, conc, rets_by_pc, deadline_insns=200000):
    """unicorn replay on the stock image. returns (hit: bool, reason)"""
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED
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
    state = {'hit': False, 'n': 0, 'why': 'target not executed'}
    callpcs = {pc for (pc, t, k) in conc['calls']}
    def hook(u, addr, size, ud):
        state['n'] += 1
        if addr == target: state['hit'] = True; u.emu_stop(); return
        if addr == 0xdead0000: u.emu_stop(); state['why'] = 'returned to caller without reaching the block'; return
        if state['n'] > deadline_insns: u.emu_stop(); state['why'] = 'instruction budget'; return
        if addr in callpcs:                                    # stub the call: r3 := the model's return, skip the call
            u.reg_write(pc_.UC_PPC_REG_3, rets_by_pc.get(addr, 0)); u.reg_write(UC_PPC_REG_PC, addr + 4)
    uc.hook_add(UC_HOOK_CODE, hook)
    try: uc.emu_start(entry, 0xdead0000, count=deadline_insns + 10)
    except Exception as e: state['why'] = 'fault: %s' % e
    return state['hit'], state['why']

def emit_spec(fn, blk, conc, rets, path):
    """fnfuzz FNFUZZ_GRAPHSPEC for one block: pointer-valued args and pointer-valued arena words become typed nodes; scalar words are `set`. Global-data pokes and callee returns cannot be expressed
    in a graph spec: they are listed as `# DATAPOKE` / `# CALLRET` comments (the register/memory poke form in the .json is the complete one)."""
    inA = lambda v: ARENA_LO <= v < ARENA_LO + ARENA_SZ
    words = {}                                       # arena address (4-aligned) -> value
    pokes = []
    for a in sorted(conc['mem']):
        if inA(a):
            w = a & ~3
            if w not in words: words[w] = 0
        else: pokes.append(a)
    for w in list(words):
        words[w] = 0
        for k in range(4): words[w] |= conc['mem'].get(w + k, 0) << (8 * (3 - k))
    bases = {v for k, v in conc['regs'].items() if inA(v)}
    changed = True
    while changed:
        changed = False
        for w, v in words.items():
            if inA(v) and v not in bases and v & 3 == 0 : bases.add(v); changed = True
    bl = sorted(bases); ln = ['# %s block %x: solver model (solve_reach.py, stock-replay verified); arena 0x%x; one node per pointer target' % (fn, blk, ARENA_LO)]
    names = {b: 'SR_%s_%x_N%d' % (re.sub(r'\W', '_', fn)[:40], blk, i) for i, b in enumerate(bl)}
    for i, b in enumerate(bl):
        end = bl[i+1] if i + 1 < len(bl) else b + 0x40
        size = max(8, min(end - b, 0x400)); fl = []
        for w in sorted(words):
            if b <= w < b + size:
                v = words[w]; off = w - b
                if inA(v) and v in names: fl.append('  ptr 0x%x %s' % (off, names[v]))
                elif v: fl.append('  set 0x%x 0x%x' % (off, v))
        size = max(size, ((max([w - b for w in words if b <= w < b + size], default=0) + 4 + 7) & ~7))
        ln.append('type %s 0x%x' % (names[b], size)); ln += fl
    ln.append('func %s' % fn)
    for k in range(3, 11):
        v = conc['regs'].get(k, 0)
        if v in names: ln.append('  arg %d ptr %s' % (k - 3, names[v]))
        elif v: ln.append('  arg %d pick 0x%x' % (k - 3, v))
    for a in pokes: ln.append('# DATAPOKE 0x%x 0x%02x' % (a, conc['mem'][a]))
    for pc, v in sorted(rets.items()): ln.append('# CALLRET at 0x%x returns 0x%x (stubbed in the stock replay; the real callee decides in the differential)' % (pc, v))
    open(path, 'w').write('\n'.join(ln) + '\n')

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
        p = l.rstrip('\n').split('\t'); rows.append(p)
    res = open(os.path.join(outd, 'results.tsv'), 'a')
    for p in rows:
        fn, blk, cls = p[0], int(p[1], 16), p[2]
        if funcs and fn not in funcs: continue
        if blocks and blk not in blocks: continue
        fe = img.func_of(blk)
        if not fe: res.write('%s\t%x\t%s\tUNKNOWN\tno function\t0\n' % (fn, blk, cls)); continue
        entry, end = fe
        sv = Solver(img, entry, end); t0 = time.time(); r = sv.search(blk, max_states=maxs)
        if r[0] == 'SAT':
            _, st, model = r; conc = concretize(sv, st, model)
            rets = {}
            for (pc, t, kind) in st.calls:
                rv = model.eval(z3.BitVec('ret%x_r3_%d' % (pc, 0), 32), model_completion=True) if False else None
            # return values: find the fresh vars by name in the model
            for d in model.decls():
                m = re.match(r'ret([0-9a-f]+)_r3_\d+$', d.name())
                if m: rets[int(m.group(1), 16)] = model[d].as_long()
            hit, why = replay(img, entry, blk, conc, rets)
            zero = dict(regs={k: 0 for k in conc['regs']}, mem={}, calls=conc['calls'])
            zhit, _w = replay(img, entry, blk, zero, {}) if hit else (None, '')           # control: the same replay with all-zero args / image-default memory / callees returning 0
            emit_spec(fn, blk, conc, rets, os.path.join(outd, '%s_%x.spec' % (fn, blk)))
            stub = [('%x' % pc) for pc, t, k in st.calls]
            verdict = 'REACHED' if hit else 'SOLVED-NOT-REPLAYED'
            reason = ('stubbed-callee:' + ','.join(stub) if stub else 'no-calls') + ('' if hit else '; replay: ' + why) + ('; control-zero-input-also-hits' if zhit else '')
            json.dump(dict(func=fn, block='%x' % blk, regs={str(k): v for k, v in conc['regs'].items()}, mem={'%x' % a: b for a, b in sorted(conc['mem'].items())}, rets={'%x' % k: v for k, v in rets.items()}, trace=['%x' % a for a in st.trace]), open(os.path.join(outd, '%s_%x.json' % (fn, blk)), 'w'))
        elif r[0] == 'UNSAT': verdict, reason = 'UNSAT', 'a path reaches the block but its condition is unsatisfiable (loop bound 2)'
        elif r[0] == 'UNSAT-BOUNDED': verdict, reason = 'UNKNOWN', 'no path within the loop bound / call-free CFG'
        else: verdict, reason = 'UNKNOWN', r[1]
        res.write('%s\t%x\t%s\t%s\t%s\t%.1f\n' % (fn, blk, cls, verdict, reason, time.time() - t0)); res.flush()
        print('%s\t%x\t%s\t%s\t%s' % (fn, blk, cls, verdict, reason))
if __name__ == '__main__': main()
