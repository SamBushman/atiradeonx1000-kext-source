#!/usr/bin/env python3
# TIntermNode::traverse virtuals (stock glprog 97b97d40 Symbol, 97b97d54 ConstantUnion, 97b980c0 Selection, 97b98244 Loop, 97b983c8 Branch) graph specs (fork F, Dec 19).
# traverser object (share): +0 symbol cb, +4 constant-union cb, +0x10 selection cb, +0x18 loop cb, +0x1c branch cb (all `fnq`: record r3 = the visit flag / this, return value 0 or 1 chosen per trial),
# +0x20 depth (watched, must return to its entry value), +0x24 preVisit, +0x28 postVisit, +0x2c rightToLeft.  Child nodes are leaf/one-level nodes whose vtable +8 is a REAL traverse function (fnaddr).
import itertools
HDR = "# %s traverse (stock %s) %s (fork F, Dec 19): %s\n"
def trv(pre, post, rtl, cbvals='0 1'):
    return ("type TRV 0x40 share\n  fnq 0x0 0 %s\n  fnq 0x4 1 %s\n  fnq 0x10 2 %s\n  fnq 0x18 3 %s\n  fnq 0x1c 4 %s\n  set 0x20 0x0\n  set 0x24 0x%x\n  set 0x28 0x%x\n  set 0x2c 0x%x\n"
            % (cbvals, cbvals, cbvals, cbvals, cbvals, pre, post, rtl))
LEAVES = ("type SYMVT 0x10 share\n  fnaddr 0x8 TIntermSymbol__traverse\n"
          "type CUVT 0x10 share\n  fnaddr 0x8 TIntermConstantUnion__traverse\n"
          "type BRVT 0x10 share\n  fnaddr 0x8 TIntermBranch__traverse\n"
          "type SYMN 0x40\n  ptr 0x0 SYMVT\n"
          "type CUN 0x40\n  ptr 0x0 CUVT\n"
          "type BRN 0x40\n  ptr 0x0 BRVT\n  ptr 0xc SYMN 60\n")
def root(vt, full=True):
    # every child slot of every node kind is populated (so a partner traverse run on the same graph completes): selection +0x30 cond (never null) +0x34/+0x38,
    # loop +0x8/+0xc/+0x10, branch +0xc.  Types are mixed so every child type is exercised; 60% non-null for the optional ones (the 100 trials cover the null combinations).
    return ("type ROOTVT 0x10 share\n  fnaddr 0x8 %s\n" % vt +
            "type ROOT 0x40\n  ptr 0x0 ROOTVT\n  ptr 0x8 CUN 60\n  ptr 0xc BRN 60\n  ptr 0x10 SYMN 60\n  ptr 0x30 SYMN\n  ptr 0x34 CUN 60\n  ptr 0x38 BRN 60\n")
KINDS = {'sel': ('TIntermSelection__traverse', '97b980c0'), 'loop': ('TIntermLoop__traverse', '97b98244'), 'br': ('TIntermBranch__traverse', '97b983c8')}
def write(name, fn, addr, doc, body):
    s = HDR % (fn, addr, name, doc) + body
    s += "func %s\n  gptr @T TRV 100\n  gwatchp @T - 0x20 1\n  arg 0 ptr ROOT\n  arg 1 ptr TRV\n" % fn
    open('fr_trv_%s.spec' % name, 'w').write(s)
for k, (fn, addr) in KINDS.items():
    for pre, post, rtl in itertools.product((0, 1), repeat=3):
        write('%s_%d%d%d' % (k, pre, post, rtl), fn, addr, 'preVisit=%d postVisit=%d rightToLeft=%d, callback returns 0/1 per trial, children SYMN/CUN/BRN' % (pre, post, rtl),
              trv(pre, post, rtl) + LEAVES + root(fn))
# Symbol / ConstantUnion: 20-byte functions: one callback call with (this, traverser); Symbol returns this, ConstantUnion returns the callback's value
for k, fn, addr in (('sym', 'TIntermSymbol__traverse', '97b97d40'), ('cu', 'TIntermConstantUnion__traverse', '97b97d54')):
    write(k + '_a', fn, addr, 'callback present (+0 for symbol, +4 for constant union)', trv(1, 1, 0) + LEAVES + root(fn))
# Symbol with a NULL +0 callback (the only null-check among the two; the constant-union code has none)
s = HDR % ('TIntermSymbol__traverse', '97b97d40', 'sym_null', 'callback +0 NULL: returns without calling') + trv(1, 1, 0).replace("  fnq 0x0 0 0 1\n", "  set 0x0 0x0\n") + LEAVES + root('TIntermSymbol__traverse') + "func TIntermSymbol__traverse\n  gptr @T TRV 100\n  gwatchp @T - 0x20 1\n  arg 0 ptr ROOT\n  arg 1 ptr TRV\n"
open('fr_trv_sym_null.spec', 'w').write(s)

# ---- command rows (real/sc/rot) for head355b and f360; rot partners: a traverse with the SAME signature that completes normally on the same graph (all child slots of all kinds are populated)
# and reaches a DIFFERENT callback slot / return value: sym<->cu (cb +0 vs +4, return this vs callback value), sel<->loop (+0x10 vs +0x18), br->loop (+0x1c vs +0x18)
import glob, os
ROT = {'sym': 'TIntermConstantUnion__traverse', 'cu': 'TIntermSymbol__traverse', 'sel': 'TIntermLoop__traverse', 'loop': 'TIntermSelection__traverse', 'br': 'TIntermLoop__traverse'}
FN = {'sym': ('TIntermSymbol__traverse', '97b97d40'), 'cu': ('TIntermConstantUnion__traverse', '97b97d54'), 'sel': ('TIntermSelection__traverse', '97b980c0'), 'loop': ('TIntermLoop__traverse', '97b98244'), 'br': ('TIntermBranch__traverse', '97b983c8')}
for tag, helpers, script in (('head355', 'helpers_pct_h355.tsv', 'solver_run_gcall_h355.sh'), ('f360', 'helpers_pct_f360.tsv', 'solver_run_gcall_f360.sh')):
    rows = []
    for f in sorted(glob.glob('fr_trv_*.spec')):
        k = f.split('_')[2]; fn, addr = FN[k]
        for mode in ('real', 'sc', 'rot'):
            rn = ('ROTNAME=%s ' % ROT[k]) if mode == 'rot' else ''
            rows.append("%s\t%s\timp\t%s\t%sHELPERS=$HOME/rung3/fnf_F/d_solver/specs/%s FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/d_solver/specs/%s %s imp %s - 100 %s\t%s" % (fn, addr, fn, rn, helpers, script, fn, f, mode, f[:-5]))
    open('trv_cmds_%s.tsv' % tag, 'w').write('\n'.join(rows) + '\n')
