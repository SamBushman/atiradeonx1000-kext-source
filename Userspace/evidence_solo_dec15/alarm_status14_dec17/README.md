# glprog b7: alarm-stub (ctx 6, imp 5), status14 (ctx 2, imp 1), control-differs (rz 1, ctx 1), mismatch-no-effect (rz 1, ctx 1)  (Dec 17)

## 1. alarm-stub / status14 rows: what they are, what can be said
All functions are in the statically linked libstdc++/libgcc part of libGLProgrammability. The ledger rows are identical by name in ctx and imp (same addresses).

| ctx id / imp id | function | what it does (stock disassembly) | harness outcome |
|---|---|---|---|
| 408,409,410 / 405,406,407 | std::__throw_bad_exception / __throw_bad_cast / __throw_bad_typeid (68 B) | `__cxa_allocate_exception(4)`, stores the class vtable+8 into it, `__cxa_throw(obj, typeinfo, dtor)` (both in-image) -> unwinder -> terminate/abort. Never returns. | all 150 trials st=14 (3 s alarm) in both images: the in-image unwinder/terminate path runs to the alarm. UNCOVERED-alarm-stub |
| 463 / 458 | ___cxa_throw (216 B) | the real throw: raises the exception through the in-image unwinder, no handler -> terminate. | skipped (skip list): alarm |
| 467 / - | __cxxabiv1::__unexpected (28 B) | calls the unexpected handler (`bctrl` r3), then terminate. | skipped (alarm) |
| 468 / 464 | std::unexpected (56 B) | `set_unexpected`-style call, stores the handler in a global, calls __unexpected. | skipped (alarm) |
| 361 / - | _LocalCopyPropagator (236 B) | pass over a basic-block list; random pointer arguments make it walk garbage lists. | all trials st=14 (loop bound by the alarm) |
| 412 / 409 | std::string::assign(const char*, size_t) (252 B) | allocates a rep for n characters and copies; random n/pointers = huge allocation / copy. | all trials st=14 |

### PROVEN-STATIC is NOT applicable (shown, not assumed)
`static_cmp.py` (this directory) disassembles each row's byte range in the stock image (split-seg prebound dylib, addresses from the ledger) and in the rebuilt b7 image and compares instruction by instruction, normalising only branch targets (out-of-function targets compared by symbol name, in-function by offset). Result for all 14 rows (`static_cmp_out_ctx.txt`, `static_cmp_out_imp.txt`): the residual after normalisation is NOT empty: raw-identical words are 2-6 of 7-63 (only the first mflr/stwu words), residual 5-57 instructions per row. Reason: the rebuilt functions are a recompilation (different register allocation and scheduling, `stmw` prologues, different PIC sequences), not a byte-for-byte rebuild, so a byte comparison cannot show equivalence. No row is claimed PROVEN-STATIC.

### What was established instead (simulated tier of the evidence ladder, NOT hardware-run)
`Tools/userspace/emu/trace_diff.py` (unicorn, same tool as Nov 15) on stock vs rebuilt b7, 150 trials per row, TD_HEAP=1, import arities from nargs_glprog.tsv plus `__keymgr_get_per_thread_data 1` (without that arity the unused argument registers differ and look like EFFECTS: a tool-input gap, not a code difference), full output in `td_alarm_rows.txt`:
* std::__throw_bad_exception / _cast / _typeid (ctx and imp): REORDERED 150/150 (same calls, call arguments, reads and writes, in a different order), the WHOLE 17-instruction body is executed in both images (coverage 17/17); the run then ends in both images at the same fault inside the unwinder emulation (no keymgr data). 
* __cxxabiv1::__unexpected (ctx): IDENTICAL 150/150, coverage 7/7.
* std::unexpected (ctx, imp): REORDERED 150/150, coverage 14/14.
* ___cxa_throw (ctx, imp): IDENTICAL 87 + REORDERED 63 (ctx), IDENTICAL 82 + LAYOUT_DEP 1 + REORDERED 67 (imp) of 150; coverage stock 30 / rebuilt 33 of ~54: the emulation ends at the same keymgr read fault in both images, the part of the function after the first `__keymgr_get_per_thread_data` is NOT exercised.
* std::string::assign(const char*,size_t) (ctx 412, imp 409): REORDERED 150/150, coverage 16 of ~63: only the entry path before the first allocation fault is exercised.
* _LocalCopyPropagator (ctx): IDENTICAL 97, REORDERED 42, LAYOUT_DEP 11 of 150, coverage stock 39 / rebuilt 36 of ~59.
No FAIL/EFFECTS/FAULT_MISMATCH in any row once arities are right. This is simulation evidence: it is NOT the fnfuzz verdict, so the ledger verdicts stay UNCOVERED.

### Proposal to close each honestly
* The 11 straight-line / terminating rows (throw_bad_* x6, std::unexpected x2, __unexpected x1, + __cxa_throw x2): full-body simulated coverage exists for 9 of them (throw_bad_* 17/17, unexpected 14/14, __unexpected 7/7); mark these SIMULATED-IDENTICAL (a separate tier, H decides whether it counts). __cxa_throw: needs keymgr per-thread data emulation in trace_diff to get past the first read: not done, "not established" beyond the 30/33 instructions seen.
* std::string::assign and _LocalCopyPropagator need a DIRECTED live run: a graph spec giving assign a valid string rep and small n (arg model) and _LocalCopyPropagator a valid block list, so the harness runs to completion without the 3 s alarm. Not done in this pass (a graph spec per row to write and verify by static reading of the callee first; not established that they would finish below the alarm).

## 2. control-differs rows
rz 467 `std::string::_S_copy_chars` and ctx 366 `_BitSetAndNotEquals`: the control differs in exactly ONE trial, trial 117, in both rows, with status SIGBUS (10) in both images and a different arena digest. The same trial is the only differing trial in the real run. Re-run of that trial through ONERUN (stock image vs its own byte copy, no rebuilt code involved): fault_pc 0, digests b2d4c78c vs 4210894b (ctx366) and bfb0fef8 vs d650d730 (rz467), different again from the digests of the earlier sc run (25e15a0f/87e3c06a, 02a01aa8/df1f7cf7): the digest of this trial is NOT reproducible even for stock vs its own copy; the trial ends in a fault with pc 0 (a call through a null/garbage pointer) and residue-dependent state is in the digest. Classification: harness/nondeterministic trial (not established WHICH residue; not a rebuilt-code difference because no rebuilt code is involved in the sc run). Rows are listed with verdict AGREE-EXCL-CONTROL-TRIAL (all other trials agree: rz 467 149/150 informative, ctx 366 121/122 informative; mismatch control differs: rz 134/150 with rot1, ctx 366 150/150 with rot43 (m43b)). It is NOT plain AGREE: H/main decide whether the exclusion is accepted.

## 3. mismatch-no-effect
* ctx 149 QualifierWritten: rot1 0, rot17 0, rot31 0; fourth rotation rot43 (N=150): differs 97/150 -> AGREE.
* rz 649 (std::_Rb_tree<string,pair<string,TSymbol>,...>::find, a 98+ character name, renamed N649_...): rotations inside the 30-row subset gave 0; partner offsets of four unrelated rows (100, 250, 400, 550) at N=150: differ 32, 37, 12, 150 -> AGREE (p649.sh).
Both rows: control 0, real differences 0, informative 150/150.

## Result
rz AGREE 681/707 (+1 AGREE-EXCL-CONTROL-TRIAL), ctx AGREE 424/479 (+1 AGREE-EXCL-CONTROL-TRIAL). imp unchanged 439/487.
