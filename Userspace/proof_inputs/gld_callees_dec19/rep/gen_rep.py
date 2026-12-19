#!/usr/bin/env python3
"""#360 _RepifyConstantLoopSimple (stock glprog 0x97c10548, imp ledger row 393) loop-to-REP specs (fork F, Dec 19).
Valid compileContext so _AddConstantParam COMPLETES in both images (H: plain row 393 had 0/200 normal completions; calls faulted inside _AddConstantParam on a random context).
 compileContext (arg0, share RPCC): +0x04 RPREG (temp chunk list; +8 = 0x40 -> hash set size 3), +0x10 RPLB (param-binding chunk list: head,tail,count), +0x2c RPLC (constant chunk list).
 loopStart (arg1 RPLS): +8 body chain, +0x1c word (bank bits 0x1c0000<<..), +0x22 ushort register; loopEnd (arg2 RPEND, share).
 Observables: gwatchp on the first constant chunk (stock stores float(count): 4 -> 0x40800000; the unfixed head stores the high word of the double, 0x40100000), on the first param-binding chunk, and on loopStart +0x1c/+0x20 (bank=1 constant / returned register index).
 Variants: A* empty body, B* body op 0x57/0x48 on an unknown register (loop not constant: returns 0, AddConstantParam NOT called), C* body op1 (opcode 2, source bank 2 reg 5 = known constant param) then op 0x57/0x48 on the known register -> constant loop.
Counts: 1 2 3 4 8 16 255 0 -1 0x80000001 (negative via the ^0x80000000 path)."""
import sys
HDR = """type RPEND 0x40 share
type RPREG 0x40
  set 0x8 0x40
type RPLB 0x10 share
%s
type RPLC 0x10 share
%s
type RPCC 0x40 share
  ptr 0x4 RPREG
  ptr 0x10 RPLB
  ptr 0x2c RPLC
  ptr 0x20 RPLOPS
type RPLOPS 0x10 share
  ptr 0x0 RPLAB
type RPLAB 0x20 share
%s
%s
type RPLS 0x40 share
  ptr 0x8 %s
  set 0x1c 0x0
  set 0x20 0x0000beef
func _RepifyConstantLoopSimple
  gptr @CL RPLC 100
  gptr @CB RPLB 100
  gptr @LS RPLS 100
  gwatchp @CL 0 0xc 4
  gwatchp @CB 0 0xc 4
  gwatchp @LS - 0x1c 1
  gwatchp @LS - 0x20 1
  arg 0 ptr RPCC
  arg 1 ptr RPLS
  arg 2 ptr RPEND
  arg 3 pick %s
"""
def op(name, opcode, nsrc, nxt, reg=5):
    return "type %s 0x40 share\n  ptr 0x8 %s\n  set 0xc 0x%x\n  set 0x1c 0x1000000\n  set 0x20 0x%x\n" % (name, nxt, (nsrc << 29) | (opcode << 18), reg)
EMPTY_LB = "  set 0x0 0x0"
EMPTY_LC = "  set 0x0 0x0"
# known constant param: binding chunk (kind 3, word 0x04110000 = precision 0, type 1, vecSize 0, class 0x11, const idx 0; +0x12 = register 5) + constant chunk (kind 10) holding 4.0
def known_lists(constbits):
    lb = "  ptr 0x0 RPBND\n  ptr 0x4 RPBND\n  set 0x8 0x1"
    lc = "  ptr 0x0 RPCONST\n  ptr 0x4 RPCONST\n  set 0x8 0x1"
    ex = ("type RPBND 0x20 share\n  set 0x0 0x3000000\n  set 0xc 0x4110000\n  set 0x10 0x5\n"
          "type RPCONST 0x20 share\n  set 0x0 0xa000000\n  set 0xc 0x%x\n" % constbits)
    return lb, lc, ex
COUNTS = [1, 2, 3, 4, 8, 16, 255, 0, 0xffffffff, 0x80000001]
specs = {}
for n in COUNTS:
    specs['a_n%x' % n] = ('empty body, count %#x' % n, HDR % (EMPTY_LB, EMPTY_LC, '', '', 'RPEND', '0x%x' % n))
for code in (0x57, 0x48):
    body = op('RPOP', code, 0, 'RPEND', reg=7)
    specs['b_%x' % code] = ('body op %#x on unknown register -> not a constant loop (returns 0)' % code, HDR % (EMPTY_LB, EMPTY_LC, '', body, 'RPOP', '0x4'))
for code in (0x57, 0x48):
    for n, cb in ((4, 0x40800000), (8, 0x41000000), (3, 0x3f800000)):
        lb, lc, ex = known_lists(cb)
        body = op('RPOP1', 2, 1, 'RPOP2') + op('RPOP2', code, 0, 'RPEND')
        specs['c_%x_n%x%s' % (code, n, 'r' if cb != {4: 0x40800000, 8: 0x41000000, 3: 0}.get(n) else 'e')] = (
            'body op1 (ABS, known const bank-2 reg 5) then op %#x on reg 5, count %d; constant chunk %#x %s' % (code, n, cb, 'equals float(count): _AddConstantParam REUSES the binding' if cb == {4: 0x40800000, 8: 0x41000000}.get(n) else 'differs: new constant+binding appended'),
            HDR % (lb, lc, ('  ptr 0x4 RPOP2' if code == 0x57 else ''), ex + body, 'RPOP1', '0x%x' % n))
# second constant / binding chunk (appended when the constant differs) for the c *r variants
for k in list(specs):
    if k.startswith('c_') and k.endswith('r'):
        n, t = specs[k]; specs[k] = (n, t.replace('  gwatchp @CB 0 0xc 4\n', '  gwatchp @CB 0 0xc 4\n  gwatchp @CL 0,8 0xc 4\n  gwatchp @CB 0,8 0xc 4\n'))
import os
for k, (note, txt) in specs.items():
    open('fr_rep_%s.spec' % k, 'w').write('# _RepifyConstantLoopSimple (stock 0x97c10548) %s (fork F, Dec 19): %s\n%s' % (k, note, txt))
print(len(specs), 'specs')
open('SPECS.txt', 'w').write('\n'.join(sorted(specs)) + '\n')

import re
rows = {'head355': 'solver_run_h355.sh', 'f360': 'solver_run_f360.sh'}
for hd, runner in rows.items():
    with open('rep_cmds_%s.tsv' % hd, 'w') as f:
        for k in sorted(specs):
            for mode in ('real', 'sc', 'rot'):
                pre = 'ROTNAME=TIntermediate__makeAggregate ' if mode == 'rot' else ''
                f.write('_RepifyConstantLoopSimple\t97c10548\timp\t_RepifyConstantLoopSimple\t%sFNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/%s _RepifyConstantLoopSimple imp fr_rep_%s.spec - 100 %s\t%s\n' % (pre, runner, k, mode, specs[k][0]))
