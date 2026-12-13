# #324 — v18 gate results and the differing-row table (Dec 12 2026, ~15:55)

Images: baseline `us_54110ae8`; v17 `us_28da98c9`; **v18 `us_514feb7f`** (MD5 956ec778951b4e25521cdcfd7d5d0c17, built twice, same MD5) and its COVERAGE twin **`us_de573bc9`** (d666791c74c63bccb5f7342f26be77eb). Stock: `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib`.
Harness: `fnfuzz_n` (= committed `Tests/userspace/fnfuzz.c`, md5 18c548340b554cc7feb043c4f34919a3, includes the #327 guard fix). NOTE: the v17 plain/rz/ctx runs used the older `./fnfuzz` (Dec 11), which is why `___initialize_Cplusplus` differed there (harness artefact, section 3).

## 1. What changed v17 -> v18 (root causes, all in `fix_r3_returns.py` + corpus)

1. **Wrapped call statements were not tracked** (`NAME` on one line, `(args);` on the next; also `(**(code **)(p)) (args)` with the space): 11 functions (`resize`, `replace` x2, `erase`, `TIntermediate::outputTree`, `TSymbolTable::dump`, `TFunction` C4, `removeOrphanedCompilerTemp`, `LoadSource{AV,NO}`, `_ClearDestedOpRegisters`) + `TSymbolTableLevel::dump`, `eh_rest_world_r10`. Found late by fuzzing (imp: `__ZNSs6resizeEmc`, `__ZNSs7replaceEmmPKcm` new vs baseline).
2. **`rr_ was initialised after the first `return rr_;`** in 53 functions (v15-v17): the tool inserted `rr_ = <entry r3>;` "after the first blank line", which in a body with no declarations is after the `return`. `rr_` was returned uninitialised; at -O2 r3 survives by luck, so no fuzz run could see it, a COVERAGE image would. Fixed in the tool (insert before the first statement) and in the 53 corpus functions.
3. Calls in conditions: `TIntermUnary::traverse` (`visit = rr_ = call` in an `||` chain), `_fde_split` (`while` condition): now `rr_ = (int)call` inside the condition.
4. `__ZNSs4swapERSs`: the two `get_allocator` calls had their arguments dropped (stock passes the stack temporaries; the callee is a bare `blr`, so stock returns a stack address). Args restored.

Static closing of the class (coordinator 13:50): `Tools/userspace/audit_r3_tracking.py` (independent of the joiner: whole statements split at depth-0 `;{}`) now runs on every function `fix_r3_returns.py` rewrites (the function is SKIPped, not shipped, if a call statement is untracked or `rr_` is used before it is set) and as a standalone report:
* v17: 22 untracked call statements (the 11 + pointer calls + conditions) and 53 `rr_`-before-init.
* **v18: 0 untracked call statements, 0 `rr_`-before-init** (`audit_r3_tracking_v18.txt`): 205 functions carry `rr_`; 543 tracked statements, 178 nested calls (arguments of another call: run before it), 19 explained (f1 callee / Ghidra helper).
* Call-count vs stock (stock `bl`/tail-`b` per function vs calls in the fixed C): 153 fixed functions compared, 151 with C calls >= stock; 2 with fewer: `__ZNSs4_Rep10_M_destroyERKSaIcE` (stock extras = `__Unwind_Resume`, `___cxa_call_unexpected` landing pads, no C counterpart) and `_PPParserBuildErrorString` (same 6 real calls; the extra stock `b` is the shared tail).
* 4 tiny ENTRY rows are listed `SOURCE-NOT-TRACKED` by the audit (`_InterpreterTextureSamplerInitialise` etc.): stock asm has no call (`li; stw; stw; blr`), the row's TAILCALL tag is a candidates-file artefact; explained.

## 2. v18 gate (chain18.log; one chain, run 14:04-14:45, G5 load 3.2-4 until 14:36, kstress from 14:36)

| stage | result |
|---|---|
| image diff vs baseline (`otool -tV`, image_diff_classify) | 113 differing functions (v17: 116): MOVES 61, REGALLOC 30, FRAME 16, SEMANTIC 6 = the same 6 pre-existing rows as v15/v17 (TInfoSinkBase::append x4 width, `checkAllocList`, `_unlinkScope__body`) |
| image diff vs v17 | 19 functions: MOVES 15, REGALLOC 2, FRAME 2, **SEMANTIC 0** |
| glsl_prog newsh/141/403, head vs COVERAGE twin | 79/79, 141/141, 403/403 identical, 0 crashed (stock vs head: 75/79, 136/141, 216/403 identical = the intentional backport differences, identical to v17's numbers); stock/stock control 79/79 |
| glprog_test, interp_emulator, interp_noise | rc=0 (same as v17) |
| covlv L3..L0 (twin vs head) | all PASS (`covlv_v18/`) |
| prog_run | rc=0 |
| glprog_direct_test (new expected-diff version) head / twin | PASS / PASS |
| forced-r3 plain | 473 fn, 1 differ (v17: 2) |
| forced-r3 rz | 556 fn, 7 differ (v17: 8) |
| forced-r3 ctx | 320 fn, 11 differ (v17: 11): `___initialize_Cplusplus` gone, `ParseOperand::ClearSwizzles` new (section 4) |
| forced-r3 imp (canonical nargs: "argument counts for 2 of 2 imports", no WARNING; `check_nargs.py`: glprog/ga/va/libgl identical to canonical) | 337 fn, **8 differ** (baseline 9: `_PPParserCreate` fixed; v17 10: `resize`/`replace` gone) |

## 3. Per-row table: every row that differs in v18 (r3 only unless stated)

Control for every row: stock-copy self-control (same dylib both sides) 0 differ / 6300 trials (plain+rz+ctx, 300 trials per row); baseline (`us_54110ae8`) at 300 trials differs on the same rows, r3 only (123/422/684 differing trials). "callers" = static scan of the stock disassembly (stub calls included, tail `b` followed one level): the sites after which r3 is read.

| row (ledger) | what differs | stock r3 / rebuilt r3 | direct call sites; any reads r3? | disposition for criterion 1 |
|---|---|---|---|---|
| `_CheckRemoveAvailableCopyTable` (plain, rz) | r3 | stock reloads its entry r3 (`lwz r3,0x68(r1)`) or a `_GetStreamArray` result per exit; rebuilt -1 | 2 sites (one via `_RemoveFromAvailableCopyTable`): none read r3 | NOT met (OTHER exits); no reader found: void-by-evidence candidate |
| `_RemoveFromAvailableCopyTable` (rz) | r3 | tail result of Check | 1 site: none | as above |
| `_PPEmulatorVariableSwizzleFromMask` (rz) | r3 (+4) | `addi r3,r3,1` word pointer arithmetic | 1 site: none | NOT met; no reader found |
| `TIntermAggregate::~D0`, `TIntermSymbol::~D0/~D1`, `basic_string::reserve` (rz) | r3 | callee result: stock `_Rep::_M_destroy` (void callee); rebuilt another call | **0 direct** (virtual / library) | NOT met; **indirect callers not established** |
| `_PPEmulatorProgramInitialiseHandleBanks`, `_glpDisassemble1Op` (ctx) | r3 | stock `memset` / `sprintf` result; rebuilt another call | 1 + 1 sites: none | NOT met; no reader found |
| `_BlockAddSuccessor` (ctx) | r3 | `add r3,r3,r0` vs call | 3: `no(b)`, returns (caller `_Blockify` ignores), tail to `_BlockAddPredecessor` (0 direct callers) | NOT met; **indirect callers not established** for the tail path |
| `TIntermBranch::traverse` (ctx) | r3 | constant vs data pointer | **0 direct** (virtual) | NOT met; **indirect callers not established**; stock r3 is a constant |
| `TPoolAllocator::push` (ctx, imp) | r3 = this+0x20 vs this | `addi r3,r3,0x20` | 3: tail from `InitializeGlobalPools` (its caller ignores), none, none | NOT met; no reader found |
| `Binding::CatName`, `ParseSymbol::CatName/SetName` (ctx, imp) | r3 | stock `r28` / `strncpy` result vs `this+c` | 3 / 4 / 6: none read | NOT met; no reader found |
| `ParseSymbol::ChangeArrayNameForArrayIndex` (ctx) | r3 | stock = whatever `free` leaves | **0 direct** | NOT met; **indirect callers not established** |
| `ConstantAllocationList::addConstant` (ctx, imp) | r3 | stock = `free` leftover | 2: none | NOT met; no reader found (stock r3 is junk, not computed) |
| `TGenericLinker::RemoveUnreachableFunctions`, `OptimizeFunctionIO` (imp) | r3 | | (imp only, same in baseline) | NOT met (OTHER exits); pre-existing |
| `_PPCConstantsAndScratchInitialise` (imp) | **f1 only** (stock = last divisor `f30`; rebuilt returns the quotient) | | both callers (97b7bd00, 97be56e0) ignore f1 | pre-existing, same in baseline; no reader |

Fixed in v18 (no longer differ): `__ZNSs4swapERSs`, `_PPParserCreate` (baseline: "reads uninitialised stack"), `__ZNSs6resizeEmc`/`__ZNSs7replaceEmmPKcm` (v17 regression).

### `___initialize_Cplusplus` (v17 ctx 12/12, st 0 vs 31): HARNESS ARTEFACT
The v17 runs used the pre-#327 `./fnfuzz`: its guard rejected the dyld branch target (0x8fe01008) in the rebuilt image only (the stock text cannot be mprotected, so it ran unguarded). `fnfuzz_n` (guard accepts dyld): 12/12 agree; `FNFUZZ_GUARD=0`: 12/12 agree. Both images' slot at `base+off` holds the mach header (`slotprobe`).

## 4. Rows that are NOT evidence yet (reruns owed)

* `ParseOperand::ClearSwizzles` (ctx v18, 14:28-14:34, **before** kstress at 14:36, load ~3.7): one trial, "REBUILT READS UNINITIALISED STACK, st 14/0". **Cause not established.** 300/300 agree on baseline, v18 and the stock-copy control (alarm 0.3 s and alarm 600 s, single-row ledger); 5 x 12-trial reruns agree. SKIP row (OTHER exits), source identical in v17 and v18. A full-ledger rerun with a long alarm is in progress (section 5).
* `std::type_info::~type_info` (`__ZNSt9type_infoD4Ev`): one status-14 trial in each of baseline rz (trial 69) and v15 plain (trial 63) at 300 trials, both during kstress: **watchdog under kstress load**, rerun at kstress end.
* The earlier "baseline 300 trials: ___frame_state_for 300/300, string constructor 299/300 ..." run (mini6) is **void**: its ledger carried another image's offsets (`_BitSetOrTest` at `aa450`, baseline has `a95a0`), so it called the wrong code (st 4/10). With correct offsets (`gleng_ledger_retarget.py` against each image's `nm`): `___frame_state_for`, `__ZNSsC4EPKcRKSaIcE`, `_BitSetOrTest`, `__ZNSt9type_infoD4Ev` at 300 trials: baseline 0 (plain) / 0 differ + 1 watchdog (rz); v15 plain 0 + 1 watchdog, v15 rz 0; **v18 0 / 0**. So no gdb trace is possible for them on v18 or baseline (nothing differs).

## 5. Long-alarm rerun of the full ctx ledger (coordinator 14:50)
* First attempt `FNFUZZ_ALARM_US=600000000` was 600 s per trial: row 145 `TPoolAllocator::~TPoolAllocator` has a data-dependent endless loop in BOTH images (stock disassembly: `addi r3,r3,8; cmpw r3,r0; bne`; the stuck rebuilt child had begin 0x6fab82d0, end 0x25: different alignment, never equal). Real long-running path, same in stock: the run never finishes. Killed by PID; output kept as `ctxalarm/ctx600s_killed.out`.
* Rerun with `FNFUZZ_ALARM_US=5000000` (5 s, 16x the default): 15:50-16:29 (`ctxalarm/ctx5s.out`, 39 min under kstress): **320 functions, 3840 trials, 10 differ, 153 uninformative (same signal on both sides), 0 nondeterministic, 0 status-14 lines; RESULT: FAIL** (the failing rows are exactly the 10 r3-only ctx rows of section 3).
  `ParseOperand::ClearSwizzles` **agrees** in the full-ledger context with the 5 s alarm (its status 14 at 0.3 s did not recur; still "cause not established": not reproduced in 5 x 12, 300, 300 (600 s alarm) and this run).
  `TPoolAllocator::~TPoolAllocator` (id 145) is not a DIFF row: both images take the same endless-loop path (uninformative = same signal), as the 600 s attempt showed.

## 6. Exported entry points (criterion 1 wording: void-by-evidence needs "no stock caller reads r3 AND not an exported entry point, or the exported function's stock r3 shown incidental")

Of the 19 differing rows, 14 are exported from the stock `libGLProgrammability.dylib` (`stock_glprog_exports.txt`, 1024 `T` symbols): `_PPEmulatorVariableSwizzleFromMask`, `_PPEmulatorProgramInitialiseHandleBanks`, `_glpDisassemble1Op`, `_BlockAddSuccessor`, `TIntermBranch::traverse`, `TPoolAllocator::push`, `Binding::CatName`, `ParseSymbol::CatName/SetName/ChangeArrayNameForArrayIndex`, `ConstantAllocationList::addConstant`, `TGenericLinker::RemoveUnreachableFunctions/OptimizeFunctionIO`, `_PPCConstantsAndScratchInitialise`. The other 5 (`_CheckRemoveAvailableCopyTable`, `_RemoveFromAvailableCopyTable`, the `TIntermAggregate/TIntermSymbol` D0/D1, `basic_string::reserve`) are local.

External-caller scan (`otool -arch ppc -tV` of the stock GLEngine, GLDriver, GA, VA, libGL; every `bl`/`b` to the symbol or its `symbol stub`; r3 read before r3 is rewritten / `blr` / next call):
* **13 of the 14 exported rows are not imported by any of the five stock images**: no call site, and the name is not even in their string tables (`grep` of each binary) - so there is no external caller (static or by name) to read r3.
* `_PPEmulatorProgramInitialiseHandleBanks`: one external site (GLEngine 0x25274), r3 not read.
Consequence: for the exported rows the "stock r3 incidental" evidence is the absence of any importer in the userspace set (the only consumers of this private library) plus the internal scan of section 3. This is static evidence only; rows with 0 internal direct callers (virtual / table calls) remain "indirect callers not established" in section 3, and criterion 1 is NOT claimed met for any OTHER-exit row.
