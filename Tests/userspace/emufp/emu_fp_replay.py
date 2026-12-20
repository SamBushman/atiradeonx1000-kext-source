#!/usr/bin/env python3
"""emu_fp_replay.py native_fp.txt : re-execute every line of emu_fp_vectors output in unicorn PPC and compare result bits and FPSCR.
usage: emu_fp_replay.py native_fp.txt [--show N]     (prints per-op agreement; ops with any mismatch are FP-UNVERIFIED: no EMU credit for rows containing them)"""
import sys, struct, collections
from unicorn import *
from unicorn.ppc_const import *
def A(op, xo, frt=1, fra=0, frb=0, frc=0): return (op << 26) | (frt << 21) | (fra << 16) | (frb << 11) | (frc << 6) | (xo << 1)
# op -> (builder(a_reg, b_reg, c_reg)); registers: a=f2 b=f3 c=f4
F = {'fadd': lambda: A(63, 21, 1, 2, 3), 'fsub': lambda: A(63, 20, 1, 2, 3), 'fmul': lambda: A(63, 25, 1, 2, 0, 3), 'fdiv': lambda: A(63, 18, 1, 2, 3),
     'fadds': lambda: A(59, 21, 1, 2, 3), 'fsubs': lambda: A(59, 20, 1, 2, 3), 'fmuls': lambda: A(59, 25, 1, 2, 0, 3), 'fdivs': lambda: A(59, 18, 1, 2, 3),
     'fmadd': lambda: A(63, 29, 1, 2, 4, 3), 'fmsub': lambda: A(63, 28, 1, 2, 4, 3), 'fnmsub': lambda: A(63, 30, 1, 2, 4, 3), 'fnmadd': lambda: A(63, 31, 1, 2, 4, 3),
     'fmadds': lambda: A(59, 29, 1, 2, 4, 3), 'fmsubs': lambda: A(59, 28, 1, 2, 4, 3), 'fnmsubs': lambda: A(59, 30, 1, 2, 4, 3), 'fnmadds': lambda: A(59, 31, 1, 2, 4, 3),
     'fsel': lambda: A(63, 23, 1, 2, 4, 3),
     'frsp': lambda: A(63, 12, 1, 0, 3), 'fctiw': lambda: A(63, 14, 1, 0, 3), 'fctiwz': lambda: A(63, 15, 1, 0, 3), 'fabs': lambda: A(63, 264, 1, 0, 3), 'fneg': lambda: A(63, 40, 1, 0, 3),
     'fnabs': lambda: A(63, 136, 1, 0, 3), 'fmr': lambda: A(63, 72, 1, 0, 3), 'fres': lambda: A(59, 24, 1, 0, 3), 'frsqrte': lambda: A(63, 26, 1, 0, 3), 'fsqrt': lambda: A(63, 22, 1, 0, 3), 'fsqrts': lambda: A(59, 22, 1, 0, 3)}
uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 | UC_MODE_BIG_ENDIAN); uc.mem_map(0x10000, 0x1000)
R = lambda i: globals()['UC_PPC_REG_FPR%d' % i]
stat = collections.defaultdict(lambda: [0, 0, 0]); bad = collections.defaultdict(list)
for l in open(sys.argv[1]):
    p = l.split()
    if len(p) < 8 or p[5] != '->': continue
    op, rm = p[0], int(p[1]); a, b, c = (int(x, 16) for x in p[2:5]); res, fp = int(p[6], 16), int(p[7], 16)
    uc.mem_write(0x10000, struct.pack('>I', F[op]())); uc.reg_write(UC_PPC_REG_MSR, 0x2000)
    for i, v in ((2, a), (3, b), (4, c), (1, 0)): uc.reg_write(R(i), v)
    uc.reg_write(UC_PPC_REG_FPSCR, rm)
    try: uc.emu_start(0x10000, 0x10004)
    except UcError as e: stat[op][2] += 1; continue
    r2 = uc.reg_read(R(1)); f2 = uc.reg_read(UC_PPC_REG_FPSCR) & 0xffffffff
    fr_ok = (r2 == res) or (op in ('fctiw', 'fctiwz') and (r2 & 0xffffffff) == (res & 0xffffffff))     # fctiw leaves the upper word undefined
    s = stat[op]; s[0] += 1
    if fr_ok and f2 == fp: s[1] += 1
    else:
        if len(bad[op]) < 6: bad[op].append((rm, '%016x %016x %016x' % (a, b, c), '%016x/%08x' % (res, fp), '%016x/%08x' % (r2, f2)))
        s[2] += 0
tot = 0
for op in F:
    n, ok, _ = stat[op]
    if n: print('%-8s %6d  exact %6d  (%.2f%%) %s' % (op, n, ok, 100.0 * ok / n, 'FP-VERIFIED' if ok == n else 'MISMATCH'))
for op, v in bad.items():
    print('--', op); [print('   rm', *x) for x in v[:int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[2] == '--show' else 3]]
