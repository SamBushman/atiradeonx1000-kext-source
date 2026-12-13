# #324: indirect tail calls (`bctr`) were invisible to r3_live_ret.py

Found Dec 12 by the GLDriver COVERAGE twin: `ThreadModel__vslot8` (stock `lwz r2,0(r4); mr r3,r4; lwz r12,0x28(r2); mtctr r12; bctr`) was written
`(**(code **)(*param_2 + 0x28))(param_2); return;`. The stock returns the callee's r3 to its caller; the C dropped it; the `__cyg_profile_func_exit` hook of the
COVERAGE build then clobbers r3 and `Scheduler::addOperandDependencyEdges` stored/dereferenced garbage (SIGSEGV `lwz r12,0x28(r2)`, r2=0x2f830000, in every shader compile).
`r3_live_ret.py` skipped every `bctr` ("jump-table or tail call, not distinguishable"), so no tail call through ctr was ever a candidate.

Detector fix (`Tools/userspace/r3_live_ret.py`): a `bctr` is an indirect TAIL CALL (the callee's r3 is returned to our caller, like the existing `b` tail call) when it is the last real
instruction of the function (`pc+4 >= start+size`, or only nops up to the INDEX size). A mid-function `bctr` (jump table) stays skipped. Import stubs / pic_jump / islands (`bctr` through a lazy pointer; the C never calls them as functions) are listed but not converted.

## New rows per corpus (rows the old detector did not list; names not in the old candidate list)
| corpus | old rows | new `bctr` rows | new, excluding import stubs/islands |
|---|---|---|---|
| GLDriver (parts + unowned_code scanned separately) | 1493 | 76 | 55 (+29 in unowned_code, applied) |
| GLEngine | 2070 | 30 | 28 |
| GA | 6 | 23 | 1 |
| VA | 31 | 23 | 0 |
| libGL | 25 | 831 | 828 (GL dispatch thunks and API entries: ctx function-pointer / vtable tail calls) |
| libGLProgrammability (the #324 candidate list) | 439 rows (125 after v18 left open) | 6 | 4: `TParseContext__error`, `__Unwind_DeleteException` (FIX), `_PPCRuntimeCompilerCompileNO/AV` (SKIP: call-looking token / lhs type wide, indirect callers not established) |

glprog: `r3_live_ret_candidates.tsv` regenerated with the fixed detector: 439 -> 443 rows (the four above appended, caller class from `identity_callers.py`: `TParseContext__error` NONE_READ+TAILCALLERS (38 direct calls, none reads r3), the other three INDIRECT_ONLY = indirect callers not established).

Applied (this commit and the previous): GLDriver parts 49+6, GLDriver unowned_code 29, GLEngine 27 (+1 SKIP OTHER-exit each in GLDriver `IREndMakeCall__acceptCallPseudo` and GLEngine `_gleSetEyeInterpFunc`), glprog 2. Lists: `applied_*.tsv`; per-row stock proof: `prove_*.tsv` (`prove_bctr.py`: stock words, final `bctr`, source of ctr, class, and whether any instruction between the `mtctr` and the `bctr` writes r3).
GA (1), libGL (828), VA (0) and the remaining GLEngine/GLDriver rows are not applied here: they belong to #333 (counts updated there).

## Why the conversion is correct (static, stock words)
A `bctr` that is the last instruction of a function reached after `mtctr` is a tail call: whatever the callee leaves in r3 is what OUR caller receives. The rebuilt C already passes exactly the same arguments (the conversion changes only `call; return;` into `return (int)call;`, never the call expression), so arguments are preserved by construction; the only question is the callee r3, which the stock returns. Three classes (every converted row has its class in `prove_*.tsv`):

* VTABLE (53+3 GLDriver rows): `ThreadModel__vslot8` @0x1d8824 (stock words):
  `lwz r2,0(r4)` / `mr r3,r4` / `lwz r12,0x28(r2)` / `mtctr r12` / `bctr`  -> slot 0x28 of the object in r4, called with this=r4. C now `return (int)(**(code **)(*param_2 + 0x28))(param_2);`.
* FNPTR (function pointer loaded from a data field; 20+22 rows): `gldEmitTclModeRegs` @0x90840 (size 264; the epilogue lies 12 bytes beyond the ledger size):
  `0x90930 lwz r0,0x275c(r30)` / `mtctr r0` / `addi r4,r4,0x10` / `mr r12,r0` / `stw r4,0x274c(r30)` / `lwz r0,8(r1)` / `lmw r30,-8(r1)` / `mtlr r0` / `0x90950 bctr`
  -> tail call of the hook at ctx+0x275c; nothing writes r3 between the `mtctr` and the `bctr`. C `return (int)(**(code **)(ctx + 0x275c))(ctx,...)`.
* IMPORT (ctr from a lazy-pointer load): the only stock exit of this form found is in glprog `_PPCRuntimeCompilerCompileNO` (`0x97bdda08 bl 0x97c22600` / `addis r12,r31,0xffa` / `stw r3,0xe2c(r27)` / `mr r4,r3` / `lwz r0,0x88(r1)` / `addi r1,r1,0x80` / `lwz r12,-0x59c(r12)` / `mr r3,r29` / `mtlr r0` / `lmw r20,-0x30(r1)` / `mtctr r12` / `0x97bdda34 bctr`): its row is SKIP (not converted). No converted row is of this class; import stubs themselves are not converted (their C is never called as a function).
* CTRREG (ctr from a register parameter, 3 GLDriver `printf_LDBLStub_*` islands and 4 GLEngine `_gleSetModelviewFunc*`/`_gleSetNormalFunc`): same argument; listed in `prove_*.tsv`.

## #324 criterion 2 evidence caveat
The fnfuzz identity rows (`nd_recount/F13/n21id`: VA 4, GLEngine 10, GLDriver 130 rz rows, stock-copy control) prove the PLAIN images only. The same rows on the COVERAGE twins fault standalone
(`st=11/4/10` on every row, 400/1000 trials differ): an instrumented image needs the hook state that only the real process initialises, so fnfuzz cannot drive it. The twin proof is the GL feature suite.
