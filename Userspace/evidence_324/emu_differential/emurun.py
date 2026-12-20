#!/usr/bin/env python3
"""emurun.py - EMU-DIFFERENTIAL runner (Fork G, Dec 20): the plain-ledger fnfuzz trial semantics (Tests/userspace/fnfuzz.c / proof_h/cov/fnfuzz_cov3.c) executed in unicorn PPC32 BE.
usage: emurun.py LEDGER.tsv STOCK_MACHO HEAD_MACHO [trials] [name-substring|@first,count] [--out FILE] [--jobs N]
Each trial = stock run (stack fill 0), stock run 2 (fill 0x5a5a5a5a), head run (fill 0) with the SAME seed-derived arguments and arena as the native harness.  Result per run:
status (0 ok, 11 fault, 14 hang/instruction limit, 99 EMU-UNSUPPORTED = unicorn/model could not execute: NEVER credited), r3, f1 and the FNV arena digest (words that point into either image
or the stack are replaced by a marker, as native).  Output lines: AT/DT per trial (like FNFUZZ_LISTDIFFS=2) and one DIFF/ND/SAME summary per row."""
import fpexact
import sys, os, struct, math, re, collections, time
import numpy as np, zlib
from unicorn import *
from unicorn.ppc_const import *
M32 = 0xffffffff
ARENA_BASE = 0x50000000; ARENA_PTR_LO = 0x1000
RET = 0xdead0000
STACK_LO = 0xbffa0000; STACK_SZ = 0x60000; SP0 = 0xbfff0000 - 0x1000
TRAMP = 0x7d000000; IMPDATA = 0x7e000000; HEAP = 0x60000000; HEAPSZ = 0x400000
SLIDE = {'C': 0x05240000, 'S': 0x01d1d000, 'R': 0x02808000}   # native dyld load addresses of the stock copy and the h7/head3xx7 GLEngine in the fnfuzz process (FNFUZZ_RANGES, identical across runs)
R_ = [globals()['UC_PPC_REG_%d' % i] for i in range(32)]
F_ = [globals()['UC_PPC_REG_FPR%d' % i] for i in range(32)]
class Unsupported(Exception): pass

# ---------------------------------------------------------------- Mach-O image
class Img:
    def __init__(self, path, slide):
        b = open(path, 'rb').read()
        if struct.unpack('>I', b[:4])[0] == 0xcafebabe:   # fat: take the ppc (cputype 18) slice
            for q in range(struct.unpack('>I', b[4:8])[0]):
                ct, cs_, off, sz_, al = struct.unpack('>5I', b[8 + 20 * q:28 + 20 * q])
                if ct == 18: b = b[off:off + sz_]; break
        self.b = b; self.slide = slide
        magic, ct, cs, ft, nc, sz, fl = struct.unpack('>7I', b[:28]); assert magic == 0xfeedface
        o = 28; self.segs = []; self.sects = []; self.symtab = None; self.dysym = None
        for _ in range(nc):
            c, s = struct.unpack('>II', b[o:o + 8])
            if c == 1:
                name = b[o + 8:o + 24].rstrip(b'\0').decode(); va, vs, fo, fs, mp, ip, ns, fg = struct.unpack('>8I', b[o + 24:o + 56])
                self.segs.append((name, va, vs, fo, fs, ip)); p = o + 56
                for k in range(ns):
                    sn = b[p:p + 16].rstrip(b'\0').decode(); a, sz_, off, al, ro, nr, flg, r1, r2 = struct.unpack('>9I', b[p + 32:p + 68]); self.sects.append((sn, a, sz_, flg, r1)); p += 68
            elif c == 2: self.symtab = struct.unpack('>4I', b[o + 8:o + 24])
            elif c == 0xb: self.dysym = dict(zip('ilocalsym nlocalsym iextdefsym nextdefsym iundefsym nundefsym tocoff ntoc modtaboff nmodtab extrefsymoff nextrefsyms indirectsymoff nindirectsyms extreloff nextrel locreloff nlocrel'.split(), struct.unpack('>18I', b[o + 8:o + 80])))
            o += s
        self.end = max(va + vs for n, va, vs, fo, fs, ip in self.segs if n != '__LINKEDIT' and n != '__PAGEZERO')
        self.mem = bytearray(self.end)
        for n, va, vs, fo, fs, ip in self.segs:
            if n in ('__LINKEDIT', '__PAGEZERO'): continue
            self.mem[va:va + fs] = b[fo:fo + fs]
        self.syms = self._syms()
        self.imports = {}   # slot va (unslid) -> name
        self.own = {n: v for n, t, v in self.syms if (t & 0xe) == 0xe and (t & 1)}
        self.stubslots = []   # (slot, name) in section/slot order, import-class only (native collect_slots order)
        self._relocs(); self._bind()
        self.ranges = [(va + slide, va + slide + vs) for n, va, vs, fo, fs, ip in self.segs if n != '__PAGEZERO']   # native image_ranges(): every segment incl. __LINKEDIT
        self.text = [(va + slide, va + slide + vs) for n, va, vs, fo, fs, ip in self.segs if n == '__TEXT']
        self.datasegs = [(va, vs, fs) for n, va, vs, fo, fs, ip in self.segs if n == '__DATA']
    def _syms(self):
        so, ns, sto, ssz = self.symtab; out = []
        for i in range(ns):
            strx, ty, sect, desc, val = struct.unpack('>IBBhI', self.b[so + 12 * i:so + 12 * i + 12])
            e = self.b.index(b'\0', sto + strx); out.append((self.b[sto + strx:e].decode('latin1'), ty, val))
        return out
    def _relocs(self):
        d = self.dysym; b = self.b; m = self.mem; sl = self.slide
        def word(a): return struct.unpack('>I', m[a:a + 4])[0]
        def setw(a, v): m[a:a + 4] = struct.pack('>I', v & M32)
        ents = []
        for lo, n in ((d['locreloff'], d['nlocrel']), (d['extreloff'], d['nextrel'])):
            for i in range(n):
                w0, w1 = struct.unpack('>II', b[lo + 8 * i:lo + 8 * i + 8])
                if w0 & 0x80000000:   # scattered: r_address 24 bits, type 4 bits, length 2 bits, value = link-time target (the in-place immediates already hold target+addend, so the slide is added exactly as for the unscattered forms)
                    sty = (w0 >> 24) & 0xf
                    if sty in (8, 9, 10, 11, 12, 14): ents.append((w0 & 0xffffff, 0, 0, 2, 0, 1)); continue   # SECTDIFF family / PB_LA_PTR: differences of two link-time addresses, slide-invariant
                    if sty > 6: raise Unsupported('scattered reloc type %d' % sty)
                    ents.append((w0 & 0xffffff, 0, (w0 >> 30) & 1, (w0 >> 28) & 3, 0, sty)); continue
                ents.append((w0, w1 >> 8, (w1 >> 7) & 1, (w1 >> 5) & 3, (w1 >> 4) & 1, w1 & 0xf))
        k = 0
        while k < len(ents):
            addr, sym, pc, ln, ext, ty = ents[k]
            if ty == 0 and ln == 2:
                if ext: self.imports[addr] = ('X', self.syms[sym][0])
                else: setw(addr, word(addr) + sl)
            elif ty in (4, 5, 6) and k + 1 < len(ents) and ents[k + 1][5] == 1:   # HI16 / LO16 / HA16 followed by its PAIR (r_address = the other half of the target)
                ins = word(addr); imm = ins & 0xffff; other = ents[k + 1][0] & 0xffff
                if ty == 4: v = (imm << 16) | other
                elif ty == 5: v = (other << 16) | imm
                else: v = (imm << 16) + (other - 0x10000 if other & 0x8000 else other)
                nv = (v + sl) & M32
                imm2 = (nv >> 16) if ty == 4 else (nv & 0xffff) if ty == 5 else (((nv + 0x8000) >> 16) & 0xffff)
                setw(addr, (ins & 0xffff0000) | (imm2 & 0xffff)); k += 1
            elif ty in (4, 5, 6, 7): raise Unsupported('unpaired reloc type %d' % ty)
            elif ty == 1: pass
            else: raise Unsupported('reloc type %d' % ty)
            k += 1
        # local relocs applied at unslid offsets; external ones are bound in _bind
    def _bind(self):
        d = self.dysym; b = self.b; so, ns, sto, ssz = self.symtab
        ind = struct.unpack('>%dI' % d['nindirectsyms'], b[d['indirectsymoff']:d['indirectsymoff'] + 4 * d['nindirectsyms']])
        for sn, a, sz_, flg, r1 in self.sects:
            t = flg & 0xff
            if t in (6, 7):   # non-lazy / lazy symbol pointers
                for i in range(sz_ // 4):
                    ix = ind[r1 + i]
                    if ix & 0x40000000: continue            # INDIRECT_SYMBOL_ABS
                    if ix & 0x80000000:                      # INDIRECT_SYMBOL_LOCAL: dyld adds the slide to the link-time value of a non-lazy pointer
                        if t == 6:
                            q = a + 4 * i; self.mem[q:q + 4] = struct.pack('>I', (struct.unpack('>I', self.mem[q:q + 4])[0] + self.slide) & M32)
                        continue
                    nm_ = self.syms[ix][0]; self.imports[a + 4 * i] = ('L' if t == 7 else 'N', nm_); self.stubslots.append((a + 4 * i, nm_))
    def rebased(self):
        return self.mem

# ---------------------------------------------------------------- import models
def build_models():
    M = {}
    return M
class Heap:
    def __init__(s): s.next = HEAP + 16; s.sizes = {}
    def alloc(s, n): n = (n + 15) & ~15 or 16; p = s.next; s.next += n + 16; s.sizes[p] = n; return p if s.next < HEAP + HEAPSZ else 0
MATH1 = {'sqrt': math.sqrt, 'floor': math.floor, 'ceil': math.ceil, 'fabs': math.fabs, 'exp': math.exp, 'log': math.log, 'log10': math.log10, 'log2': math.log2, 'sin': math.sin, 'cos': math.cos, 'tan': math.tan,
         'atan': math.atan, 'asin': math.asin, 'acos': math.acos, 'exp2': lambda x: 2.0 ** x}
MATH2 = {'pow': math.pow, 'fmod': math.fmod, 'atan2': math.atan2}
def fget(uc, k): return struct.unpack('>d', struct.pack('>Q', uc.reg_read(F_[k])))[0]
def fset(uc, k, v): uc.reg_write(F_[k], struct.unpack('>Q', struct.pack('>d', v))[0])
def cstr(uc, p, lim=1 << 16):
    out = bytearray()
    while len(out) < lim:
        c = uc.mem_read(p + len(out), 1)[0]
        if c == 0: break
        out.append(c)
    return bytes(out)

class Interp:
    active = False; names = []; nargs = {}; ret_state = 0; ncalls = 0; trace = 0; mask = [0] * 5
RETBLK = 0x7a000000
def stub_class(n):
    if n.startswith('_'): n = n[1:]
    if n and n[-1] == '_': return False
    for sk in (os.environ.get('FNFUZZ_INTERPOSE_SKIP') or '').split(','):
        if sk and n.startswith(sk): return False
    for p in ('NSIsSymbol', 'NSLookup', 'NSAddressOf', 'NSModule', 'NSLink', 'NSUnLink', 'NSCreateObjectFile', 'NSDestroyObjectFile'):
        if n.startswith(p): return False
    if spawn_import(n): return True
    return n.startswith(('Sh', 'PP', 'glg', 'glp', 'NS', 'CF', 'IO', 'host_', 'mach_', 'sysctl', 'scandir', 'pthread_mutex_'))
def spawn_import(n):
    if n.startswith('_'): n = n[1:]
    return n in ('popen', 'pclose', 'system', 'fork', 'vfork', 'execve', 'execv', 'execvp', 'execl', 'execlp', 'execle', 'posix_spawn', 'posix_spawnp', 'kill', 'killpg', 'wait', 'wait3', 'wait4', 'waitpid')
def interp_setup(imgs, nargs_file=None):
    """stock slots first, then the rebuilt ones (native collect_slots order); idx = order of first sight of the NAME (leading underscore stripped)"""
    Interp.names = []; seen = {}
    for im in imgs:
        for slot, nm in im.stubslots:
            if nm in im.own or not stub_class(nm): continue
            b = nm[1:] if nm.startswith('_') else nm
            if b not in seen: seen[b] = len(Interp.names); Interp.names.append(b)
    Interp.nargs = {i: 8 for i in range(len(Interp.names))}
    if nargs_file:
        for l in open(nargs_file):
            p = l.split()
            if len(p) >= 2 and p[0] in seen:
                try: Interp.nargs[seen[p[0]]] = min(int(p[1]), 8)
                except ValueError: pass
    for nm, k in (('malloc', 1), ('free', 1), ('calloc', 2), ('realloc', 2)):
        if nm in seen: Interp.nargs[seen[nm]] = k
    Interp.idx = seen
def retblk_init():
    x = 88172645463325252; w = []
    for i in range(0x2000 // 4):
        x ^= (x << 13) & (2 ** 64 - 1); x ^= x >> 7; x ^= (x << 17) & (2 ** 64 - 1)
        k = ((x >> 32) & M32) % 8
        w.append(0 if k < 2 else ((x >> 40) & M32) % 64 if k < 6 else (RETBLK + ((((x >> 36) & M32) % 0x1ff0) & ~3)) & M32)
    return struct.pack('>%dI' % len(w), *w)
RETBLK_INIT = None
def stub_run(mach, name):
    uc = mach.uc; b = name[1:] if name.startswith('_') else name; idx = Interp.idx[b]
    a = [uc.reg_read(R_[3 + i]) for i in range(8)]
    FNV32 = 16777619
    h = Interp.trace or 2166136261; h = ((h ^ idx) * FNV32) & M32
    Interp.ncalls += 1; Interp.mask[idx >> 5] |= 1 << (idx & 31)
    for i in range(Interp.nargs[idx]):
        v = a[i]
        if ARENA_BASE <= v <= ARENA_BASE + Cfg.arena - 16:
            h = ((h ^ 0xA7E4A000) * FNV32) & M32
            blk = bytes(uc.mem_read(v, 16))
            if v & 3 == 0:
                for k in range(4):
                    w4 = struct.unpack('>I', blk[4 * k:4 * k + 4])[0]
                    if mach.in_image(w4): w4 = 0x1A6E0001
                    for kb in range(4): h = ((h ^ ((w4 >> (8 * kb)) & 0xff)) * FNV32) & M32
            else:
                for byte in blk: h = ((h ^ byte) * FNV32) & M32
        else:
            if mach.in_image(v): v = 0x1A6E0001
            elif 0xbf000000 <= v < 0xc0000000: v = 0x57AC0001
            h = ((h ^ v) * FNV32) & M32
    Interp.trace = h
    Interp.ret_state = (Interp.ret_state * 6364136223846793005 + 1442695040888963407 + (idx * 2654435761 & M32) + Interp.ncalls) & (2 ** 64 - 1)
    rs = Interp.ret_state; k = ((rs >> 40) & M32) % 20
    if k < 5: r = 0
    elif k < 7: r = 1
    elif k < 9: r = 2 + ((rs >> 20) & M32) % 15
    elif k < 10: r = M32
    else: r = (RETBLK + ((((rs >> 16) & M32) % 0x1000) & ~3)) & M32
    if 'InfoLog' in b: r = (RETBLK + ((((rs >> 16) & M32) % 0x1000) & ~3)) & M32
    if spawn_import(b): r = 0 if b == 'popen' else M32; uc.reg_write(R_[3], r); return
    for i in range(Interp.nargs[idx]):
        v = a[i]
        if v & 3 == 0 and ((0xbf000000 <= v < 0xbffffff0) or (ARENA_BASE <= v <= ARENA_BASE + Cfg.arena - 4)):
            Interp.ret_state = (Interp.ret_state * 6364136223846793005 + 1442695040888963407) & (2 ** 64 - 1)
            w = ((Interp.ret_state >> 44) & M32) % 12; uc.mem_write(v, struct.pack('>I', w))
    uc.reg_write(R_[3], r)

def call_model(run, name):
    if name.startswith('gs_'): return host_cb(run, name)
    if Interp.active and name in run.stubset: return stub_run(run, name)
    uc = run.uc; r = lambda k: uc.reg_read(R_[k]); n = name.lstrip('_')
    def ret(v): uc.reg_write(R_[3], v & M32)
    if n in ('memcpy', 'memmove', 'bcopy'):
        if n == 'bcopy': src, dst, ln = r(3), r(4), r(5)
        else: dst, src, ln = r(3), r(4), r(5)
        if ln: uc.mem_write(dst, bytes(uc.mem_read(src, ln)))
        ret(dst if n != 'bcopy' else 0)
    elif n in ('memset',):
        d, c, ln = r(3), r(4) & 0xff, r(5)
        if ln: uc.mem_write(d, bytes([c]) * ln)
        ret(d)
    elif n == 'bzero':
        d, ln = r(3), r(4)
        if ln: uc.mem_write(d, bytes(ln))
    elif n == 'memcmp':
        a, b_, ln = r(3), r(4), r(5); x = bytes(uc.mem_read(a, ln)) if ln else b''; y = bytes(uc.mem_read(b_, ln)) if ln else b''
        ret(0 if x == y else (-1 if x < y else 1))
    elif n == 'strlen': ret(len(cstr(uc, r(3))))
    elif n in ('strcmp', 'strncmp'):
        a, b_ = cstr(uc, r(3)), cstr(uc, r(4))
        if n == 'strncmp': a, b_ = a[:r(5)], b_[:r(5)]
        ret(0 if a == b_ else (-1 if a < b_ else 1))
    elif n in ('strcpy', 'strncpy', 'strcat'):
        d = r(3); s = cstr(uc, r(4))
        if n == 'strcpy': uc.mem_write(d, s + b'\0')
        elif n == 'strcat': e = len(cstr(uc, d)); uc.mem_write(d + e, s + b'\0')
        else: ln = r(5); t = (s + b'\0' * ln)[:ln]; uc.mem_write(d, t) if ln else None
        ret(d)
    elif n in ('strchr', 'strrchr'):
        p = r(3); s = cstr(uc, p); c = r(4) & 0xff
        if c == 0: ret(p + len(s))
        else:
            i = s.find(bytes([c])) if n == 'strchr' else s.rfind(bytes([c])); ret(0 if i < 0 else p + i)
    elif n == 'malloc': ret(run.heap.alloc(r(3)))
    elif n == 'calloc': ret(run.heap.alloc(r(3) * r(4)))
    elif n == 'realloc':
        p, ln = r(3), r(4)
        if p and p not in run.heap.sizes: ret(0); return   # Tiger libc: `pointer being reallocated was not allocated` -> NULL (native fam1: the ctx list buffer is an arena pointer)
        q = run.heap.alloc(ln)
        if p and q: old = run.heap.sizes.get(p, 0); uc.mem_write(q, bytes(uc.mem_read(p, min(old, ln))) if min(old, ln) else b'')
        ret(q)
    elif n == 'free': pass
    elif n in ('abs', 'labs'): v = r(3); v = v - (1 << 32) if v & 0x80000000 else v; ret(abs(v))
    elif n in MATH1 or n in ('sqrtf',):
        f = MATH1.get(n) or math.sqrt
        x = fget(uc, 1)
        try: y = float(f(x))
        except (ValueError, OverflowError): y = float('nan')
        fset(uc, 1, y)
    elif n in MATH2 or n == 'powf':
        f = MATH2.get(n) or math.pow
        try: y = float(f(fget(uc, 1), fget(uc, 2)))
        except (ValueError, OverflowError, ZeroDivisionError): y = float('nan')
        fset(uc, 1, y)
    elif n == 'exit' or n == '_exit': raise Unsupported('exit')
    else: raise Unsupported('import ' + name)

# ---------------------------------------------------------------- one emulated machine per image (reused)
HOST_NAMES = ['gs_q%d' % i for i in range(16)] + ['gs_nop', 'gs_nopd', 'gs_rec', 'gs_recv', 'gs_recw', 'gs_recp', 'gs_rec1', 'gs_rec3', 'gs_rec3a', 'gs_reca', 'gs_out3']
HOSTADDR = {nm: 0x7d008000 + 16 * i for i, nm in enumerate(HOST_NAMES)}
def rec_c(v): return 0x1A6E0004 if 0xb0000000 <= v < 0xc0000000 else v
def host_cb(run, name):
    uc = run.uc; r = lambda k: uc.reg_read(R_[k]); st = run.gs
    def fold(v): st['h'] = ((st['h'] * 1000003) & M32) ^ (rec_c(v & M32) & M32)
    def foldraw(v): st['h'] = ((st['h'] * 1000003) & M32) ^ (v & M32)
    a, b, c = r(3), r(4), r(5)
    if name.startswith('gs_q') and name[4:].isdigit():
        fold(a); fold(0); st['n'] += 1; uc.reg_write(R_[3], run.qv[int(name[4:])] & M32); return
    if name == 'gs_nop': return
    if name == 'gs_nopd': return
    if name in ('gs_recv', 'gs_recw'):
        fold(a); fold(0 if name == 'gs_recw' else b)
        for k in (1, 2, 3, 4):
            u = uc.reg_read(F_[k])
            if (u & 0x7ff0000000000000) == 0x7ff0000000000000 and (u & 0xfffffffffffff) and Cfg.nancanon: u = 0x7ff8000000000000
            foldraw(u >> 32); foldraw(u & M32)
        st['n'] += 1; uc.reg_write(R_[3], 0); return
    if name in ('gs_recp', 'gs_rec1', 'gs_out3'):
        fold(a); fold(b if name == 'gs_recp' else 0); st['n'] += 1; uc.reg_write(R_[3], 0 if name != 'gs_out3' else a); return
    if name in ('gs_rec3', 'gs_rec3a'):
        fold(a); fold(b); fold(c); st['n'] += 1; uc.reg_write(R_[3], 0 if name == 'gs_rec3' else a); return
    if name in ('gs_rec', 'gs_reca'):
        fold(a); fold(b); fold(c); fold(r(6)); st['n'] += 1; uc.reg_write(R_[3], 0 if name == 'gs_rec' else a); return
FPX_OPS = {(59, 18): 'fdivs', (59, 20): 'fsubs', (59, 21): 'fadds', (59, 22): 'fsqrts', (59, 25): 'fmuls', (59, 28): 'fmsubs', (59, 29): 'fmadds', (59, 30): 'fnmsubs', (59, 31): 'fnmadds', (59, 24): 'fres', (63, 26): 'frsqrte',
           (63, 18): 'fdiv', (63, 20): 'fsub', (63, 21): 'fadd', (63, 22): 'fsqrt', (63, 25): 'fmul', (63, 28): 'fmsub', (63, 29): 'fmadd', (63, 30): 'fnmsub', (63, 31): 'fnmadd'}
def rd_raw(uc, r): return uc.reg_read(F_[r])
def fctiw_result(bits_b, rn, trunc):
    import math
    d = struct.unpack('>d', struct.pack('>Q', bits_b))[0]
    if d != d or d in (float('inf'), float('-inf')): v = -2 ** 31 if (d != d or d < 0) else 2 ** 31 - 1
    else:
        mode = 1 if trunc else rn
        f = math.floor(d); fr = d - f
        if mode == 1: v = int(d)
        elif mode == 0: v = f + (1 if fr > 0.5 or (fr == 0.5 and f % 2 == 1) else 0)
        elif mode == 2: v = math.ceil(d)
        else: v = f
        v = max(-2 ** 31, min(2 ** 31 - 1, v))
    return 0xfff8000000000000 | (v & 0xffffffff)
class Machine:
    def _fpx(self, uc, ent):
        _, op, d_, a_, b_, c_ = ent
        def rd(r):
            raw = uc.reg_read(F_[r]); return raw if isinstance(raw, int) else struct.unpack('>Q', struct.pack('>d', raw))[0]
        rn = uc.reg_read(UC_PPC_REG_FPSCR) & 3
        A, B, C = rd(a_), rd(b_), rd(c_)
        if op in ('fadd', 'fsub', 'fadds', 'fsubs', 'fdiv', 'fdivs'): ops = [A, B, 0]
        elif op in ('fmul', 'fmuls'): ops = [A, C, 0]
        elif op in ('fsqrt', 'fsqrts', 'frsp', 'fres', 'frsqrte'): ops = [0, B, 0]
        else: ops = [A, C, B]      # fmadd family: A*C +/- B
        r = fpexact.model(op, rn, ops)
        if r is None: return
        uc.reg_write(F_[d_], r if isinstance(rd_raw(uc, d_), int) else struct.unpack('>d', struct.pack('>Q', r))[0])
    def _ctiw_intr(self, uc, no, ud):
        addr = uc.reg_read(UC_PPC_REG_PC) - 4
        if addr not in self.ctiw: return
        ent = self.ctiw[addr]
        if ent[0] == 'X': return self._fpx(uc, ent)
        d_, b_, tr = ent
        bb = struct.unpack('>Q', struct.pack('>d', uc.reg_read(F_[b_]) if False else 0))[0] if False else None
        raw = uc.reg_read(F_[b_])
        bits = raw if isinstance(raw, int) else struct.unpack('>Q', struct.pack('>d', raw))[0]
        rn = uc.reg_read(UC_PPC_REG_FPSCR) & 3
        r = fctiw_result(bits, rn, tr)
        uc.reg_write(F_[d_], r if isinstance(raw, int) else struct.unpack('>d', struct.pack('>Q', r))[0])
    def __init__(self, which, imgpath, otherpath=None, otherwhich=None):
        self.which = which; self.img = Img(imgpath, SLIDE[which]); self.uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 | UC_MODE_BIG_ENDIAN)
        uc = self.uc; im = self.img; sl = im.slide
        # trampolines
        names = sorted(set(nm for k, nm in im.imports.values()))
        self.tramp = {}; uc.mem_map(TRAMP, 0x10000)
        blob = bytearray(0x10000)
        for i, nm in enumerate(names): blob[16 * i:16 * i + 4] = b'\x4e\x80\x00\x20'; self.tramp[TRAMP + 16 * i] = nm
        for i, nm in enumerate(HOST_NAMES):   # graph-spec host callbacks: the same address in every machine (native: one harness function address)
            blob[0x8000 + 16 * i:0x8000 + 16 * i + 4] = b'\x4e\x80\x00\x20'; self.tramp[TRAMP + 0x8000 + 16 * i] = nm
        uc.mem_write(TRAMP, bytes(blob)); self.tidx = {nm: TRAMP + 16 * i for i, nm in enumerate(names)}
        uc.mem_map(IMPDATA, 0x10000); self.impdata = {}
        mem = im.mem
        for slot, (kind, nm) in im.imports.items():
            if kind == 'X' or (kind == 'N' and nm.lstrip('_') in ('stderrp', 'stdoutp', 'stdinp', 'DefaultRuneLocale', 'mach_task_self_', 'environ', 'NXArgv', 'errno', '_DefaultRuneLocale', 'mach_task_self')):
                a = self.impdata.setdefault(nm, IMPDATA + 0x100 * len(self.impdata)); v = a
            elif nm in im.own: v = (im.own[nm] + sl) & M32   # the image defines it itself (stock calls its own exports through lazy stubs)
            else: v = self.tidx[nm]
            if kind == 'X': v = (v + struct.unpack('>I', mem[slot:slot + 4])[0]) & M32 if False else v
            mem[slot:slot + 4] = struct.pack('>I', v)
        # map segments
        for n, va, vs, fo, fs, ip in im.segs:
            if n in ('__LINKEDIT', '__PAGEZERO'): continue
            a = (va + sl) & ~0xfff; e = (va + sl + vs + 0xfff) & ~0xfff
            try: uc.mem_map(a, e - a)
            except UcError: pass
        # fctiw/fctiwz: unicorn's result word differs from the G5 (upper word 0xfff80000, saturation/NaN word): replace each by `fmr frD,frD` and compute the G5 result in a per-address hook
        self.ctiw = {}
        for lo, hi in im.ranges[:1]:
            for a in range(lo - sl, hi - sl, 4):
                w = struct.unpack('>I', mem[a:a + 4])[0]
                if Cfg.fpexact and (w >> 26) in (59, 63) and not (w & 1):
                    op = FPX_OPS.get((w >> 26, (w >> 1) & 0x1f)) if not ((w >> 26) == 63 and ((w >> 1) & 0x3ff) == 12) else 'frsp'
                    if op:
                        self.ctiw[a + sl] = ('X', op, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31)
                        mem[a:a + 4] = struct.pack('>I', 0x44000002); continue
                if w >> 26 == 63 and ((w >> 1) & 0x3ff) in (14, 15):
                    d_ = (w >> 21) & 31; b_ = (w >> 11) & 31; self.ctiw[a + sl] = (d_, b_, ((w >> 1) & 0x3ff) == 15)
                    mem[a:a + 4] = struct.pack('>I', 0x44000002)   # sc: UC_HOOK_INTR computes the G5 result (one hook, no per-instruction cost)
        uc.mem_write(sl, bytes(mem))
        if self.ctiw: uc.hook_add(UC_HOOK_INTR, self._ctiw_intr)
        if otherpath:   # native process has BOTH images loaded: make the other one readable (its imports bound to the same trampolines is irrelevant: never executed as code from here)
            oi = Img(otherpath, SLIDE[otherwhich])
            for n, va, vs, fo, fs, ip in oi.segs:
                if n in ('__LINKEDIT', '__PAGEZERO'): continue
                a = (va + oi.slide) & ~0xfff; e = (va + oi.slide + vs + 0xfff) & ~0xfff
                try: uc.mem_map(a, e - a)
                except UcError: pass
            uc.mem_write(oi.slide, bytes(oi.mem))
        self.data0 = {}
        for va, vs, fs in im.datasegs: self.data0[va] = (bytes(mem[va:va + fs]), vs)
        uc.mem_map(ARENA_BASE, (Cfg.arena + 0xfff) & ~0xfff); uc.mem_map(STACK_LO, STACK_SZ); uc.mem_map(HEAP, HEAPSZ)
        self.hits = 0; self.cur_name = None; self.err = None
        self.stubset = set(nm for slot, nm in im.stubslots if nm not in im.own and stub_class(nm))
        uc.mem_map(RETBLK, 0x2000)
        if Cfg.lowmem:   # native: the harness image sits at 0x1000: low reads succeed (same bytes in both images); calibration aid, such rows stay ASU for credit
            uc.mem_map(0x1000, 0x100000)   # zero-filled (native dumps show the matrix payload read from 0x1700 is zero)
        uc.hook_add(UC_HOOK_CODE, self._tramp_hook, begin=TRAMP, end=TRAMP + 0xffff)
        self.guard = None
        if not Cfg.noguard:   # native FNFUZZ guard (GUARD_STATUS 31): a taken bcctr/bcctrl to a non-code target ends the trial
            for lo, hi in im.text:
                for a in range(lo - sl, hi - sl, 4):
                    x = struct.unpack('>I', mem[a:a + 4])[0]
                    if (x & 0xfc0007fe) == 0x4c000420: uc.hook_add(UC_HOOK_CODE, self._guard_hook, begin=a + sl, end=a + sl, user_data=x)
        self.heap = Heap(); self.insns = 0; self.faddr = None; self.hits = set(); self.ranges_world = None
        uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED | UC_HOOK_MEM_FETCH_UNMAPPED, self._unm)
    def _guard_hook(self, uc, addr, size, w):
        bo = (w >> 21) & 31; bi = (w >> 16) & 31; cr = uc.reg_read(UC_PPC_REG_CR)
        if not ((bo & 0x10) or (((cr >> (31 - bi)) & 1) == ((bo >> 3) & 1))): return
        t = uc.reg_read(UC_PPC_REG_CTR) & ~3
        if (TRAMP <= t < TRAMP + 0x8000 or TRAMP + 0x8000 <= t < TRAMP + 0x8000 + 16 * 16 or t >= 0xffff8000) or any(lo <= t < hi for lo, hi in self.img.text): return
        if any(lo <= t < hi for lo, hi in (self.ranges_world or SLRANGES)): return
        self.guard = t; uc.emu_stop()
    def _unm(self, uc, acc, addr, sz, val, ud):
        if self.faddr is None: self.faddr = addr
        return False
    def _tramp_hook(self, uc, addr, size, ud):
        nm = self.tramp.get(addr)
        if nm is None: return
        try: call_model(self, nm)
        except Unsupported as e: self.err = 'UNSUP ' + str(e); uc.emu_stop()
        except UcError as e: self.err = 'MEMFAULT'; uc.emu_stop()
    def in_image(self, v): return 0xbf000000 <= v < 0xc0000000 or any(lo <= v < hi for lo, hi in (self.ranges_world or SLRANGES))

SLRANGES = []

# ---------------------------------------------------------------- native argument generation (port of fnfuzz.c child())
class Rng:
    def __init__(s, seed, cid): s.s = (seed * 2862933555777941757 + cid) & (2 ** 64 - 1)
    def r32(s): s.s = (s.s * 6364136223846793005 + 1442695040888963407) & (2 ** 64 - 1); return s.s >> 32
NAN_DBL = [0x7ff8000000000000, 0xfff8000000000000, 0x7ff0000000000000, 0xfff0000000000000, 0x8000000000000000, 1, 0x000fffffffffffff, 0x47efffffe0000000, 0xc7efffffe0000000, 0x7e37e43c8800759c, 0xfe37e43c8800759c]
NAN_WRD = [0x7fc00000, 0xffc00000, 0x7f800000, 0xff800000, 0x80000000, 1, 0x007fffff, 0x7f7fffff, 0xff7fffff, 0x7fa00000]
_GS = [None]
def gspec_get():
    if _GS[0] is None:
        import gspec
        gspec.HOSTADDR.update(HOSTADDR); _GS[0] = gspec.GSpec(Cfg.gspec)
    return _GS[0]
class Cfg:
    fpexact = False; _qv = [0] * 16; gspec = None; graph = False; lowmem = False
    interpose = False; nargs_file = None
    nativedg = False
    leaders_s = None; leaders_h = None; atlines = False; full = False
    fills3 = False
    fill1 = 0; fill2 = 0   # FNFUZZ_STACKFILL / STACKFILL2: unset natively in the plain27 runs => no fill (stack residue modelled as zero)
    noguard = False; fpexact = False; nanmode = False; floatargs = False; tiny = False; narrow = False; listctx = False; nancanon = False; seedoff = 0; arena = 0x20000
def f2u(d): return struct.unpack('>Q', struct.pack('>d', d))[0]
def s32(v): return v - (1 << 32) if v & 0x80000000 else v
def arena_ptr(R): return ARENA_BASE + ARENA_PTR_LO + ((R.r32() % (Cfg.arena - 2 * ARENA_PTR_LO)) & ~3)
def gen_int(R):
    k = R.r32() % 20
    if Cfg.tiny:
        if k < 5: return 0
        if k < 14: return 1 + R.r32() % 15
        if k < 17: return arena_ptr(R)
        return (-(1 + R.r32() % 3)) & M32
    if Cfg.narrow:
        if k < 5: return 0
        if k < 10: return 1 + R.r32() % 16
        if k < 12: return (1 << (R.r32() % 16)) & M32
        if k < 14: return ((1 << (R.r32() % 16)) - 1) & M32
        if k < 17: return arena_ptr(R)
        if k < 19: return (-(1 + R.r32() % 8)) & M32
        return R.r32() % 256
    if k < 5: return 0
    if k < 9: return 1 + R.r32() % 16
    if k < 11: return (1 << (R.r32() % 32)) & M32
    if k < 12: return ((1 << (R.r32() % 32)) - 1) & M32
    if k < 15: return R.r32()
    if k < 17: return arena_ptr(R)
    if k < 19: return (-(1 + R.r32() % 16)) & M32
    return R.r32() % 4096
def to_single(v): return struct.unpack('>f', struct.pack('>f', v))[0] if abs(v) < 3.4e38 or v != v else v
def gen_double(R, single):
    k = R.r32() % 16
    if Cfg.nanmode and (R.r32() & 1):
        b = NAN_DBL[R.r32() % len(NAN_DBL)]; v = struct.unpack('>d', struct.pack('>Q', b))[0]
        if single:
            try: v = struct.unpack('>f', struct.pack('>f', v))[0]
            except OverflowError: v = math.copysign(float('inf'), v)
        return v
    if k < 3: v = 0.0
    elif k < 5: v = 1.0
    elif k < 6: v = -1.0
    elif k < 9: v = (int(R.r32() % 2001) - 1000) / 64.0
    elif k < 11: v = (int(R.r32() % 200001) - 100000) / 7.0
    elif k < 13: v = 0.5
    elif k < 14: v = 1e-6 * (R.r32() % 1000)
    else: v = (int(R.r32() % 65) - 32) * 0.25
    if single:
        try: v = struct.unpack('>f', struct.pack('>f', v))[0]
        except OverflowError: v = math.copysign(float('inf'), v)
    return v
def build_trial(cand, seed):
    cid, name, saddr, roff, size, pc, rc = cand
    R = Rng(seed, cid); n = Cfg.arena // 4; w = [0] * n
    for i in range(n):
        k = R.r32() % 10
        if Cfg.tiny: v = 0 if k < 6 else (R.r32() % 16 if k < 9 else arena_ptr(R))
        elif Cfg.graph: v = 0 if k < 2 else (R.r32() % 64 if k < 4 else arena_ptr(R))
        else:
            if k < 3: v = 0
            elif k < 6: v = R.r32() % 64
            elif k < 7: v = (R.r32() % 256) if Cfg.narrow else R.r32()
            else: v = arena_ptr(R)
        w[i] = v
    if Cfg.nanmode:
        for i in range(n):
            if R.r32() % 24 == 0: w[i] = NAN_WRD[R.r32() % len(NAN_WRD)]
    ia = [0] * 8; da = [0.0] * 13; k = 0; j = 0
    for ch in pc:
        if ch == '-': break
        if ch == 'p':
            if k < 8: ia[k] = arena_ptr(R)
            k += 1
        elif ch == 'i':
            if k < 8: ia[k] = arena_ptr(R) if (k == 0 and R.r32() % 3 == 0) else gen_int(R)
            k += 1
        elif ch == 'n':
            if k < 8:
                while True:
                    v = gen_int(R)
                    if not (ARENA_BASE <= v < ARENA_BASE + Cfg.arena): break
                ia[k] = v
            k += 1
        elif ch == 'L':
            if k < 8: ia[k] = gen_int(R)
            if k + 1 < 8: ia[k + 1] = gen_int(R)
            k += 2
        elif ch == 'f':
            if j < 13: da[j] = gen_double(R, True)
            j += 1; k += 1
        elif ch == 'd':
            if j < 13: da[j] = gen_double(R, Cfg.floatargs)
            j += 1; k += 2
    for q in range(min(k, 8), 8): ia[q] = gen_int(R)
    for q in range(min(j, 13), 13): da[q] = gen_double(R, False)
    sa = []
    for q in range(16):
        k4 = R.r32() % 4; sa.append(0 if k4 == 0 else (arena_ptr(R) if k4 < 3 else gen_int(R)))
    if Cfg.gspec:
        GS = gspec_get(); GS.apply(name, R, ia, sa, w, ARENA_BASE, Cfg.arena, Cfg._qv)
    pre = list(ia)
    if Cfg.listctx:
        ctx = ARENA_BASE + 0x1000; H = ARENA_BASE + 0xa000; T = ARENA_BASE + 0x12000
        def zero(a, ln):
            for o in range(0, ln, 4): w[(a - ARENA_BASE + o) // 4] = 0
        zero(ctx, 0x8000); zero(H, 0x8000); zero(T, 0x1000)
        w[(ctx + 0x53e8 - ARENA_BASE) // 4] = H; w[(ctx + 0x53fc - ARENA_BASE) // 4] = 0x8000; w[(ctx + 0x5400 - ARENA_BASE) // 4] = 0x1c
        w[(H + 0x10 - ARENA_BASE) // 4] = 0; w[(H + 0x14 - ARENA_BASE) // 4] = T; w[(H + 0x18 - ARENA_BASE) // 4] = 0x400
        ia[0] = ctx
    return w, ia, da, sa, pre

FNV = 0xcbf29ce484222325
def fnv_words(vals, h):
    for v in vals:
        for sh in (0, 8, 16, 24):   # fnv() is fed the 4 bytes in MEMORY order: big-endian image of `unsigned v` read as bytes on a BE host
            h ^= (v >> (24 - sh)) & 0xff; h = (h * 1099511628211) & (2 ** 64 - 1)
    return h
HINIT = 1469598103934665603
def digest_fast(arena_bytes, mach):
    a = np.frombuffer(arena_bytes[:Cfg.arena], dtype='>u4').astype(np.uint32)
    rest = arena_bytes[Cfg.arena:]
    m = (a >= 0xbf000000) & (a < 0xc0000000)
    for lo, hi in (mach.ranges_world or SLRANGES): m |= (a >= lo) & (a < hi)
    a[m] = 0x1A6E0001
    if Cfg.nancanon: a[((a & 0x7f800000) == 0x7f800000) & ((a & 0x7fffff) != 0)] = 0x7fc00000
    return zlib.crc32(a.astype('>u4').tobytes() + rest) & M32
def digest(arena_words, inimg):
    h = HINIT; out = []
    for v in arena_words:
        if inimg(v): v = 0x1A6E0001
        if Cfg.nancanon and (v & 0x7f800000) == 0x7f800000 and (v & 0x7fffff): v = 0x7fc00000
        out.append(v)
    h = fnv_words(out, h); return (h ^ (h >> 32)) & M32

_BT = (None, None)
def _bt_make(cand, seed):
    Cfg._qv = [0] * 16
    try: r = build_trial(cand, seed)
    except Exception as ex:
        if type(ex).__name__ == 'PoolExhausted': return ((cand[0], seed), None)   # native: the graph pool overflows -> child _exit(9) before the call (st=99 in the ledger output)
        raise
    return ((cand[0], seed), r + (struct.pack('>%dI' % (Cfg.arena // 4), *r[0]), list(Cfg._qv)))
def run_one(mach, fnaddr, cand, trial, seed, mode, fill):
    uc = mach.uc; cid, name, saddr, roff, size, pc, rc = cand
    global _BT
    if _BT[0] != (cand[0], seed): _BT = _bt_make(cand, seed)
    if _BT[1] is None:
        return dict(ic=None, hits=frozenset(), unc=False, status=9, r3=0, f1=0.0, dg=0, args=[0] * 8, err=None, faddr=None)
    w, ia, da, sa, pre, wbytes, qv = _BT[1]; mach.qv = qv
    uc.mem_write(ARENA_BASE, wbytes)
    for va, (dat, vs) in mach.data0.items():
        uc.mem_write(va + mach.img.slide, dat)
        if vs > len(dat): uc.mem_write(va + mach.img.slide + len(dat), bytes(vs - len(dat)))
    uc.mem_write(STACK_LO, bytes(STACK_SZ)); uc.mem_write(SP0 - 0x8000, struct.pack('>I', fill) * (0x8000 // 4))   # native: 32 KB below the harness frame only
    mach.guard = None; mach.heap = Heap(); mach.err = None; mach.faddr = None; mach.hits = set(); mach.gs = {'h': 0, 'n': 0}
    if Interp.active:
        global RETBLK_INIT
        if RETBLK_INIT is None: RETBLK_INIT = retblk_init()
        uc.mem_write(RETBLK, RETBLK_INIT); Interp.ncalls = 0; Interp.trace = 0; Interp.mask = [0] * 5; Interp.ret_state = (seed * 0x9E3779B97F4A7C15 + cid) & (2 ** 64 - 1)
    sp = SP0
    uc.mem_write(sp + 0x38, struct.pack('>16I', *sa))
    for i in range(32): uc.reg_write(R_[i], 0)
    for i in range(32): uc.reg_write(F_[i], 0)
    for i in range(8): uc.reg_write(R_[3 + i], ia[i])
    for i in range(13): uc.reg_write(F_[1 + i], f2u(da[i]))
    uc.reg_write(R_[1], sp); uc.reg_write(UC_PPC_REG_LR, RET); uc.reg_write(UC_PPC_REG_CR, 0); uc.reg_write(UC_PPC_REG_XER, 0); uc.reg_write(UC_PPC_REG_CTR, 0)
    uc.reg_write(UC_PPC_REG_MSR, 0x2000 | 0x2000000 | 0x8000)
    status = 0
    try: uc.emu_start(fnaddr, RET, 0, 20_000_000)
    except UcError as e:
        pcnow = uc.reg_read(UC_PPC_REG_PC); en = e.errno; mach.finfo = (en, pcnow)
        if en in (UC_ERR_READ_UNMAPPED, UC_ERR_WRITE_UNMAPPED, UC_ERR_FETCH_UNMAPPED, UC_ERR_READ_PROT, UC_ERR_WRITE_PROT, UC_ERR_FETCH_PROT, UC_ERR_READ_UNALIGNED, UC_ERR_WRITE_UNALIGNED): status = 11
        else:
            intext = any(lo <= pcnow < hi for lo, hi in mach.img.text)
            status = 99 if intext or en not in (UC_ERR_INSN_INVALID,) else 4
            mach.err = 'UC_ERR %d at %08x' % (en, pcnow)
    else:
        pcnow = uc.reg_read(UC_PPC_REG_PC)
        if mach.guard is not None: status = 31
        elif mach.err: status = 99
        elif pcnow != RET: status = 14
    arena_b = bytes(uc.mem_read(ARENA_BASE, Cfg.arena)); mach.last_arena = None
    if Interp.active:
        rb = np.frombuffer(bytes(uc.mem_read(RETBLK, 0x2000)), dtype='>u4').astype(np.uint32); rb[(rb >= RETBLK) & (rb < RETBLK + 0x2000)] = 0x1A6E0003; arena_b = arena_b + rb.astype('>u4').tobytes()
    if mach.gs['n']: arena_b = arena_b + struct.pack('>II', mach.gs['h'], mach.gs['n'])
    dg = digest_fast(arena_b, mach) if not Cfg.nativedg else digest(struct.unpack('>%dI' % (Cfg.arena // 4), arena_b), mach.in_image)
    r3 = uc.reg_read(R_[3]); r4 = uc.reg_read(R_[4]); f1 = f2u(fget(uc, 1)) if False else uc.reg_read(F_[1])
    if mach.in_image(r3): r3 = 0x1A6E0002
    if Cfg.nancanon and (f1 & 0x7ff0000000000000) == 0x7ff0000000000000 and (f1 & 0xfffffffffffff): f1 = 0x7ff8000000000000
    if status or mode == 1: r3 = 0
    if status: f1 = 0
    unc = status == 11 and mach.faddr is not None and 0x1000 <= mach.faddr < 0xfffff000   # native: page zero and the top page are certainly unmapped; anything else may be the harness image/heap/libSystem/dyld
    ic = (Interp.ncalls, Interp.trace, tuple(Interp.mask)) if Interp.active else None
    return dict(ic=ic, hits=frozenset(mach.hits), unc=unc, status=status, r3=r3, f1=f1, dg=dg, args=pre, err=mach.err, fpc=(mach.finfo[1] if status in (11, 4, 99) and getattr(mach, 'finfo', None) else None), faddr=mach.faddr if status == 11 else None)
def same(a, b, rc):
    if (a['status'] != 0) != (b['status'] != 0): return False
    if a['status']: return True
    if a.get('ic') != b.get('ic'): return False
    if a['dg'] != b['dg']: return False
    if rc == 'i': return a['r3'] == b['r3']
    if rc == 'd':
        x = struct.unpack('>d', struct.pack('>Q', a['f1']))[0]; y = struct.unpack('>d', struct.pack('>Q', b['f1']))[0]
        return a['f1'] == b['f1'] or (x != x and y != y) or abs(x - y) <= 1e-5 * max(1.0, abs(x), abs(y))
    return True
def read_ledger(path):
    cs = []; anchor = None
    for l in open(path):
        if l.startswith('#anchor'): p = l.rstrip('\n').split('\t'); anchor = (p[1], int(p[2], 16), int(p[3], 16)); continue
        p = l.rstrip('\n').split('\t')
        if len(p) >= 7 and p[0].isdigit(): cs.append((int(p[0]), p[1], int(p[2], 16), int(p[3], 16), int(p[4]), p[5], p[6][0]))
    return anchor, cs
_ANCHOR_OK = {}
def anchor_check(anchor, S, R):
    """The ledger's #anchor line pairs one function's stock and head addresses. The two images' code at those addresses must begin alike (same first word, same opcode class of the second); a ledger built for another head image (different layout) fails here instead of silently executing the wrong function (deref-audit mistake, Dec 20)."""
    if anchor is None or anchor in _ANCHOR_OK: return
    nm, sa, ra = anchor
    a = struct.unpack('>2I', bytes(S.uc.mem_read(SLIDE['S'] + sa, 8))); b = struct.unpack('>2I', bytes(R.uc.mem_read(SLIDE['R'] + ra, 8)))
    if a[0] != b[0] or (a[1] >> 26) != (b[1] >> 26): raise Unsupported('LEDGER/IMAGE MISMATCH: anchor %s stock %x head %x: code differs (%08x %08x vs %08x %08x)' % (nm, sa, ra, a[0], a[1], b[0], b[1]))
    _ANCHOR_OK[anchor] = 1
def run_row(S, R, cand, anchor, trials, out):
    anchor_check(anchor, S, R)
    cid, name, saddr, roff, size, pc, rc = cand
    fs = SLIDE['S'] + saddr; fr = SLIDE['R'] + roff
    res = dict(name=name, diffs=0, good=0, nd=0, unsup=0, trials=0, lines=[], first=None, uninf=0)
    for t in range(trials):
        seed = (0x9e3779b1 * (t + 1 + Cfg.seedoff) + cid * 7919) & M32
        for mode in range(2 if rc == 'd' else 1):
            if Cfg.fills3:
                F = (0, 0x5a5a5a5a, 0xa5a5a5a5); sa_ = [run_one(S, fs, cand, t, seed, mode, f) for f in F]; rb_ = [run_one(R, fr, cand, t, seed, mode, f) for f in F]
                if any(x['status'] == 99 for x in sa_ + rb_): res['trials'] += 1; res['unsup'] += 1; res['lines'].append('UNSUP %s trial %d: %s' % (name, t, [x['err'] for x in sa_ + rb_ if x['err']][:1])); continue
                if any(x['unc'] for x in sa_ + rb_): res['trials'] += 1; res['asu'] = res.get('asu', 0) + 1; res['lines'].append('ASU %-40s trial %d mode %d' % (name, t, mode)); continue
                rcc0 = 'v' if (rc == 'd' and mode == 0) else ('d' if mode else rc)
                dep_s = not all(same(sa_[0], x, rcc0) for x in sa_[1:]); dep_r = not all(same(rb_[0], x, rcc0) for x in rb_[1:])
                res['trials'] += 1
                if dep_s or dep_r: res['ud'] = res.get('ud', 0) + 1; res['lines'].append('UD %-40s trial %d mode %d: fill-dependent stock=%s rebuilt=%s' % (name, t, mode, dep_s, dep_r)); continue
                a, a2, b = sa_[0], sa_[1], rb_[0]; res['trials'] -= 1
            else:
              a = run_one(S, fs, cand, t, seed, mode, Cfg.fill1); a2 = run_one(S, fs, cand, t, seed, mode, Cfg.fill2); b = run_one(R, fr, cand, t, seed, mode, Cfg.fill1)
            rcc = rc if mode == 0 else 'd'
            res['trials'] += 1
            if a['unc'] or b['unc']: res['asu'] = res.get('asu', 0) + 1; res['lines'].append('ASU %-40s trial %d mode %d: stock st=%d fault@%s | rebuilt st=%d (address-space-dependent: native may map the faulting address; NOT CREDITED)' % (name, t, mode, a['status'], hex(S.faddr or 0), b['status'])); continue
            if 99 in (a['status'], a2['status'], b['status']): res['unsup'] += 1; res['lines'].append('UNSUP %s trial %d: %s %s %s' % (name, t, a['err'], a2['err'], b['err'])); continue
            if not same(a, a2, rc): res['nd'] += 1; continue
            if a['status'] and b['status']: res['uninf'] += 1
            d = not same(a, b, 'v' if rc == 'd' and mode == 0 else rcc)
            res['lines'].append('%s %-40s trial %d mode %d: stock st=%d r3=%08x dg=%08x | rebuilt st=%d r3=%08x dg=%08x | args %x %x %x %x %x' % ('DT' if d else 'AT', name, t, mode, a['status'], a['r3'], a['dg'], b['status'], b['r3'], b['dg'], *a['args'][:5]))
            if d: res['diffs'] += 1
            else: res['good'] += 1
    return res

def run_row2(cand, partner, anchor, trials):
    """full EMU-DIFFERENTIAL row: head leg (3 stack fills in both images), same-copy leg, rotated-partner leg, block coverage of the stock-reachable leaders"""
    S, R, S2, C = MS, MR, MS2, MC
    anchor_check(anchor, S, R)
    cid, name, saddr, roff, size, pc, rc = cand
    fs = SLIDE['S'] + saddr; fr = SLIDE['R'] + roff; fc = SLIDE['C'] + saddr; frot = SLIDE['R'] + partner[3]
    res = dict(name=name, diffs=0, good=0, nd=0, unsup=0, trials=0, lines=[], uninf=0, ud=0, asu=0, inf=0, same_dt=0, same_n=0, rot_dt=0, rot_bn=0, rot_dtb=0, stock_normal=0, partner=partner[1])
    ls = LEAD_S.get(name, set()); lh = LEAD_H.get(name, set())
    ext = lambda L, sl: (sl + min(L), sl + max(L) + 64) if L else (1, 0)
    hS = S.uc.hook_add(UC_HOOK_CODE, lambda uc_, a, sz, ud: S.hits.add(a), begin=ext(ls, SLIDE['S'])[0], end=ext(ls, SLIDE['S'])[1])
    hR = R.uc.hook_add(UC_HOOK_CODE, lambda uc_, a, sz, ud: R.hits.add(a), begin=ext(lh, SLIDE['R'])[0], end=ext(lh, SLIDE['R'])[1])
    hit_s = set(); hit_h = set(); hit_all = set(); hit_raw = set()
    F = (0, 0x5a5a5a5a, 0xa5a5a5a5)
    for t in range(trials):
        seed = (0x9e3779b1 * (t + 1 + Cfg.seedoff) + cid * 7919) & M32
        for mode in range(2 if rc == 'd' else 1):
            rcm = 'v' if (rc == 'd' and mode == 0) else ('d' if mode else rc)
            sa_ = [run_one(S, fs, cand, t, seed, mode, f) for f in F]; rb_ = [run_one(R, fr, cand, t, seed, mode, f) for f in F]
            res['trials'] += 1
            if 'ff' not in res and sa_[0]['status'] == 11 and sa_[0].get('fpc'):   # first stock fault per row (spec-dev aid): pc (image offset), address, instruction
                _pc = sa_[0]['fpc']
                try: _w = struct.unpack('>I', bytes(S.uc.mem_read(_pc, 4)))[0]
                except Exception: _w = None
                try:
                    from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
                    _i = next(Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN).disasm(struct.pack('>I', _w), _pc)); _t = '%s %s' % (_i.mnemonic, _i.op_str)
                except Exception: _t = 'unmapped pc (fetch fault)' if _w is None else '%08x' % _w
                res['ff'] = 1; res['lines'].append('FAULT %s trial %d pc_off %x addr %s insn %s' % (name, t, _pc - SLIDE['S'], 'None' if sa_[0].get('faddr') is None else '%x' % sa_[0]['faddr'], _t))
            hit_raw |= (sa_[0]['hits'] & {SLIDE['S'] + l for l in ls})
            if any(x['status'] == 99 for x in sa_ + rb_): res['unsup'] += 1; res['lines'].append('UNSUP %s trial %d mode %d: %s' % (name, t, mode, [x['err'] for x in sa_ + rb_ if x['err']][:1])); continue
            if any(x['unc'] for x in sa_ + rb_): res['asu'] += 1; res['lines'].append('ASU %-40s trial %d mode %d' % (name, t, mode)); continue
            if not all(same(sa_[0], x, rcm) for x in sa_[1:]) or not all(same(rb_[0], x, rcm) for x in rb_[1:]): res['ud'] += 1; res['lines'].append('UD %-40s trial %d mode %d' % (name, t, mode)); continue
            a, b = sa_[0], rb_[0]
            hit_all |= (a['hits'] & {SLIDE['S'] + l for l in ls})
            if a['status'] == 0: res['stock_normal'] += 1
            # same-copy leg
            x = run_one(S2, fs, cand, t, seed, mode, 0); y = run_one(C, fc, cand, t, seed, mode, 0)
            if x['status'] != 99 and y['status'] != 99 and not x['unc'] and not y['unc']:
                res['same_n'] += 1
                if not same(x, y, rcm): res['same_dt'] += 1; res['lines'].append('SAMEDT %-40s trial %d mode %d' % (name, t, mode))
            # rotated-partner leg: stock vs the next row's rebuilt function with this row's arguments
            z = run_one(R, frot, cand, t, seed, mode, 0)
            if z['status'] != 99 and not z['unc']:
                if not same(a, z, rcm): res['rot_dt'] += 1
                if a['status'] == 0 and z['status'] == 0: res['rot_bn'] += 1
                if a['status'] == 0 and z['status'] == 0 and not same(a, z, rcm): res['rot_dtb'] += 1   # H's 'rotboth': rot DT trials where both sides are normal
            d = not same(a, b, rcm)
            if a['status'] == 0 and b['status'] == 0 and not d: res['inf'] += 1; hit_s |= (a['hits'] & {SLIDE['S'] + l for l in ls}); hit_h |= (b['hits'] & {SLIDE['R'] + l for l in lh})
            if a['status'] and b['status']: res['uninf'] += 1
            if d: res['diffs'] += 1; res['lines'].append('DT %-40s trial %d mode %d: stock st=%d r3=%08x dg=%08x | rebuilt st=%d r3=%08x dg=%08x | args %x %x %x %x %x' % (name, t, mode, a['status'], a['r3'], a['dg'], b['status'], b['r3'], b['dg'], *a['args'][:5]))
            else:
                res['good'] += 1
                if Cfg.atlines: res['lines'].append('AT %-40s trial %d mode %d: stock st=%d r3=%08x dg=%08x | rebuilt st=%d r3=%08x dg=%08x | args %x %x %x %x %x' % (name, t, mode, a['status'], a['r3'], a['dg'], b['status'], b['r3'], b['dg'], *a['args'][:5]))
    S.uc.hook_del(hS); R.uc.hook_del(hR)
    res['cov_raw'] = (len(hit_raw), len(ls)); res['cov_all'] = (len(hit_all), len(ls)); res['cov_s'] = (len(hit_s), len(ls)); res['cov_h'] = (len(hit_h), len(lh))
    res['uncov_s'] = sorted(hex(l) for l in ls if SLIDE['S'] + l not in hit_s)
    return res
def work2(args):
    cand, partner, anchor, trials = args
    try: return run_row2(cand, partner, anchor, trials)
    except Exception as e: return dict(name=cand[1], diffs=0, good=0, nd=0, unsup=1, trials=0, lines=['EMUERR %s %r' % (cand[1], e)], ud=0, asu=0, inf=0, same_dt=0, same_n=0, rot_dt=0, rot_bn=0, rot_dtb=0, stock_normal=0, cov_s=(0, 0), cov_h=(0, 0), uncov_s=[], partner='-')
def row_verdict(r):
    if r['unsup'] or r['trials'] == 0: return 'UNSUPPORTED'
    if r['ud']: return 'UNINIT-DEP'
    if r['diffs']: return 'DIFF'
    if r['inf'] < 50: return 'LOW-INFORMATIVE'
    if r['same_dt']: return 'SAMECOPY-DT'
    cs, ls = r['cov_s']
    if ls == 0: return 'NO-LEADERS'
    if cs < ls: return 'COVERAGE-GAP'
    if r['rot_dt'] < 1 or r['rot_bn'] < 20: return 'ROT-WEAK'
    if r.get('rot_dtb', 99) * 100 < 20 * r['trials'] and r['trials']: return 'ROT-WEAK-DTB'   # H gate: >=20 both-normal rot DT per 100 trials
    return 'EMU-CREDITABLE' + ('' if not r['asu'] else '+ASU-DROPPED')
def init_worker(spath, hpath, cfg=None):
    try: _init_worker(spath, hpath, cfg)
    except BaseException:
        import traceback; traceback.print_exc(); sys.stderr.flush(); os._exit(3)
def _init_worker(spath, hpath, cfg=None):
    if cfg:
        for k, v in cfg.items(): setattr(Cfg, k, v)
    global MS, MR
    MS = Machine('S', spath, hpath, 'R'); MR = Machine('R', hpath, spath, 'S')
    global SLRANGES
    SLRANGES[:] = MS.img.ranges + MR.img.ranges
    MS.ranges_world = MR.ranges_world = list(SLRANGES)
    if Cfg.interpose: Interp.active = True; interp_setup([MS.img, MR.img], Cfg.nargs_file)
    global MS2, MC, LEAD_S, LEAD_H
    MS2 = Machine('S', spath, spath, 'C'); MC = Machine('C', spath, spath, 'S')
    MS2.ranges_world = MC.ranges_world = MS2.img.ranges + MC.img.ranges
    LEAD_S, LEAD_H = {}, {}
    for var, f in ((LEAD_S, Cfg.leaders_s), (LEAD_H, Cfg.leaders_h)):
        if f:
            for l in open(f):
                p = l.rstrip('\n').split('\t')
                if len(p) >= 5 and p[4]: var[p[1]] = set(int(x, 16) for x in p[4].split(','))
def work(args):
    cand, anchor, trials = args
    try: return run_row(MS, MR, cand, anchor, trials, None)
    except Exception as e: return dict(name=cand[1], diffs=0, good=0, nd=0, unsup=1, trials=0, lines=['EMUERR %s %r' % (cand[1], e)], uninf=0)
def main():
    import argparse, multiprocessing as mp
    ap = argparse.ArgumentParser(); ap.add_argument('ledger'); ap.add_argument('stock'); ap.add_argument('head'); ap.add_argument('trials', nargs='?', type=int, default=12)
    ap.add_argument('flt', nargs='?', default=None); ap.add_argument('--out'); ap.add_argument('--jobs', type=int, default=1); ap.add_argument('--full', action='store_true'); ap.add_argument('--leaders-s'); ap.add_argument('--leaders-h'); ap.add_argument('--atlines', action='store_true')
    ap.add_argument('--env', default='', help='FNFUZZ_* env words: NANMODE FLOATARGS LISTCTX NANCANON PROFILE=narrow|tiny SEEDOFF=n')
    a = ap.parse_args()
    for e in a.env.split():
        k, _, v = e.partition('=')
        if k == 'NANMODE': Cfg.nanmode = True
        elif k == 'FLOATARGS': Cfg.floatargs = True
        elif k == 'LISTCTX': Cfg.listctx = True
        elif k == 'NANCANON': Cfg.nancanon = True
        elif k == 'FILLS3': Cfg.fills3 = True
        elif k == 'NATIVEDG': Cfg.nativedg = True
        elif k == 'INTERPOSE': Cfg.interpose = True
        elif k == 'GRAPHSPEC': Cfg.gspec = v
        elif k == 'PROFILE_GRAPH': Cfg.graph = True
        elif k == 'LOWMEM': Cfg.lowmem = True
        elif k == 'NOGUARD': Cfg.noguard = False if False else True
        elif k == 'IMPORT_NARGS': Cfg.nargs_file = v
        elif k == 'PROFILE': Cfg.narrow = v in ('narrow', 'tiny'); Cfg.tiny = v == 'tiny'
        elif k == 'SEEDOFF': Cfg.seedoff = int(v)
        elif k == 'FPEXACT': Cfg.fpexact = True
        elif k == 'ARENA_KB': Cfg.arena = int(v) * 1024
        elif k == 'STACKFILL': Cfg.fill1 = int(v, 16)
        elif k == 'STACKFILL2': Cfg.fill2 = int(v, 16)
    Cfg.leaders_s = a.leaders_s; Cfg.leaders_h = a.leaders_h; Cfg.atlines = a.atlines; Cfg.full = a.full
    anchor, cs = read_ledger(a.ledger)
    allrows = list(cs)
    if a.flt and a.flt.startswith('@'): f0, cnt = map(int, a.flt[1:].split(',')); cs = cs[f0:f0 + cnt]
    elif a.flt: cs = [c for c in cs if a.flt in c[1]]
    out = open(a.out, 'w') if a.out else sys.stdout
    if a.full:
        import multiprocessing as mp
        cfg = {k: getattr(Cfg, k) for k in ('fpexact', 'nanmode', 'floatargs', 'tiny', 'narrow', 'listctx', 'nancanon', 'seedoff', 'arena', 'fill1', 'fill2', 'fills3', 'leaders_s', 'leaders_h', 'atlines', 'full', 'nativedg', 'interpose', 'nargs_file', 'gspec', 'graph', 'lowmem')}
        idx = {c[0]: i for i, c in enumerate(allrows)}
        jobs = [(c, allrows[(idx[c[0]] + 1) % len(allrows)], anchor, a.trials) for c in cs]
        t0 = time.time()
        with mp.get_context('spawn').Pool(max(a.jobs, 1), initializer=init_worker, initargs=(a.stock, a.head, cfg)) as pool:
            results = list(pool.imap(work2, jobs, chunksize=1))
        for r in results:
            for l in r['lines']: out.write(l + '\n')
            out.write('ROW %s %s trials %d inf %d diffs %d same_dt %d/%d rot_dt %d rot_bn %d stock_normal %d ud %d asu %d unsup %d cov_s %d/%d cov_all %d/%d cov_raw %d/%d cov_h %d/%d partner %s uncov %s rotdtb %d\n' % (r['name'], row_verdict(r), r['trials'], r['inf'], r['diffs'], r['same_dt'], r['same_n'], r['rot_dt'], r['rot_bn'], r['stock_normal'], r['ud'], r['asu'], r['unsup'], r['cov_s'][0], r['cov_s'][1], r.get('cov_all', (0, 0))[0], r.get('cov_all', (0, 0))[1], r.get('cov_raw', (0, 0))[0], r.get('cov_raw', (0, 0))[1], r['cov_h'][0], r['cov_h'][1], r.get('partner', '-'), ','.join(r['uncov_s'][:12]) or '-', r.get('rot_dtb', 0)))
        out.write('EMU rows %d time %.1fs\n' % (len(results), time.time() - t0)); return
    t0 = time.time()
    if a.jobs > 1:
        cfg = {k: getattr(Cfg, k) for k in ('fpexact', 'nanmode', 'floatargs', 'tiny', 'narrow', 'listctx', 'nancanon', 'seedoff', 'arena', 'fill1', 'fill2', 'fills3', 'leaders_s', 'leaders_h', 'atlines', 'full', 'nativedg', 'interpose', 'nargs_file', 'gspec', 'graph', 'lowmem')}
        with mp.get_context('spawn').Pool(a.jobs, initializer=init_worker, initargs=(a.stock, a.head, cfg)) as pool:
            results = pool.imap(work, [(c, anchor, a.trials) for c in cs], chunksize=2)
            results = list(results)
    else:
        init_worker(a.stock, a.head); results = [work((c, anchor, a.trials)) for c in cs]
    nd = 0
    for r in results:
        for l in r['lines']: out.write(l + '\n')
        v = 'UNINIT-DEP' if r.get('ud') else 'UNSUP' if r['unsup'] and not r['good'] + r['diffs'] else ('DIFF' if r['diffs'] else ('UNINF' if r['uninf'] and r['uninf'] == r['good'] + r['diffs'] else 'SAME'))
        out.write('ROW %s %s trials %d diffs %d good %d nd %d unsup %d\n' % (r['name'], v, r['trials'], r['diffs'], r['good'], r['nd'], r['unsup']))
    out.write('EMU rows %d time %.1fs\n' % (len(results), time.time() - t0))
if __name__ == '__main__': main()
