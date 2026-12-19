#!/usr/bin/env python3
# TIntermBinary::traverse (stock 97b97d68, 324 B) and TIntermUnary::traverse (97b97eac, 240 B) graph specs (fork F, Dec 19).
# Binary: traverser callback +8 (visit; r3 = 1 preVisit / 0 postVisit), children node+0x34 (left) / +0x38 (right), both null-checked; Unary: callback +0xc, child node+0x34 (never null-checked).
# Same traverser conventions as gen_trv.py (+0x20 depth watched, +0x24 preVisit, +0x28 postVisit, +0x2c rightToLeft; fnq callbacks return 0/1 per trial).
import itertools
HDR = "# %s traverse (stock %s) %s (fork F, Dec 19): %s\n"
def trv2(pre, post, rtl):
    return ("type TRV 0x40 share\n  fnq 0x0 0 0 1\n  fnq 0x4 1 0 1\n  fnq 0x8 5 0 1\n  fnq 0xc 6 0 1\n  fnq 0x10 2 0 1\n  fnq 0x18 3 0 1\n  fnq 0x1c 4 0 1\n  set 0x20 0x0\n  set 0x24 0x%x\n  set 0x28 0x%x\n  set 0x2c 0x%x\n" % (pre, post, rtl))
LEAVES = ("type SYMVT 0x10 share\n  fnaddr 0x8 TIntermSymbol__traverse\ntype CUVT 0x10 share\n  fnaddr 0x8 TIntermConstantUnion__traverse\ntype BRVT 0x10 share\n  fnaddr 0x8 TIntermBranch__traverse\n"
          "type SYMN 0x40\n  ptr 0x0 SYMVT\ntype CUN 0x40\n  ptr 0x0 CUVT\ntype BRN 0x40\n  ptr 0x0 BRVT\n  ptr 0xc SYMN 60\n")
FN = {'bin': ('TIntermBinary__traverse', '97b97d68'), 'un': ('TIntermUnary__traverse', '97b97eac')}
def root(k):
    fn = FN[k][0]
    s = "type ROOTVT 0x10 share\n  fnaddr 0x8 %s\n" % fn + "type ROOT 0x40\n  ptr 0x0 ROOTVT\n"
    if k == 'bin': s += "  ptr 0x34 CUN 60\n  ptr 0x38 SYMN 60\n"      # left/right each null in ~40% of trials
    else: s += "  ptr 0x34 BRN\n"                                       # Unary never null-checks the operand
    return s
for k, (fn, addr) in FN.items():
    for pre, post, rtl in itertools.product((0, 1), repeat=3):
        nm = '%s_%d%d%d' % (k, pre, post, rtl)
        s = HDR % (fn, addr, nm, 'preVisit=%d postVisit=%d rightToLeft=%d, callback returns 0/1 per trial' % (pre, post, rtl)) + trv2(pre, post, rtl) + LEAVES + root(k)
        s += "func %s\n  gptr @T TRV 100\n  gwatchp @T - 0x20 1\n  arg 0 ptr ROOT\n  arg 1 ptr TRV\n" % fn
        open('fr_trv2_%s.spec' % nm, 'w').write(s)
ROT = {'bin': 'TIntermUnary__traverse', 'un': 'TIntermBinary__traverse'}   # same signature, completes on the same graph, reaches the other callback slot (+0xc vs +8)
import glob
for tag, helpers, script in (('head355', 'helpers_pct_h355.tsv', 'solver_run_gcall_h355.sh'), ('f360', 'helpers_pct_f360.tsv', 'solver_run_gcall_f360.sh')):
    rows = []
    for f in sorted(glob.glob('fr_trv2_*.spec')):
        k = f.split('_')[2]; fn, addr = FN[k]
        for mode in ('real', 'sc', 'rot'):
            rn = ('ROTNAME=%s ' % ROT[k]) if mode == 'rot' else ''
            rows.append("%s\t%s\timp\t%s\t%sHELPERS=$HOME/rung3/fnf_F/d_solver/specs/%s FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov17 sh ~/rung3/fnf_F/d_solver/specs/%s %s imp %s - 100 %s\t%s" % (fn, addr, fn, rn, helpers, script, fn, f, mode, f[:-5]))
    open('trv2_cmds_%s.tsv' % tag, 'w').write('\n'.join(rows) + '\n')
