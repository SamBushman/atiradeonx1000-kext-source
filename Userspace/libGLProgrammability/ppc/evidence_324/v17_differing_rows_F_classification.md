# #324 — classification of every differing row in the v17 forced-r3 runs (F standard)

Dec 12 2026, ~13:45. Images: baseline `us_54110ae8`, v17 `us_28da98c9`; stock `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib`.
Ledgers: `led_{plain,rz,ctx,imp}.r3.28da98c9.tsv`. Harness: `fnfuzz_n` (= committed fnfuzz.c, md5 18c548340b554cc7feb043c4f34919a3), 12 trials/row.

## 1. `___initialize_Cplusplus` (ctx, 12/12, st 0 vs 31) — HARNESS ARTEFACT, not a code difference

* The plain/rz/ctx v17 runs were made with the old `./fnfuzz` binary (Dec 11 00:06), which predates #327 (54110ae8):
  its indirect-branch guard did not accept dyld's text, so the rebuilt image's `bctrl` to `__dyld_call_module_initializers_for_dylib`
  (`_dyld_func_lookup` = 0x8fe01008) ended with status 31 while the stock (its text cannot be mprotected, so unguarded) ran it.
* Proof: breadcrumb of the old binary: `W wild branch to 8fe01008 ... (cur_img 1)`; same row with `fnfuzz_n` (guard on): 12/12 agree, 0 differ;
  with `FNFUZZ_GUARD=0`: 12/12 agree. Stock slot (`base+0x100010a0`) and rebuilt slot (`base+0xe8008`) both hold the image's own mach header (`slotprobe`).
* Static: both images load the same string `__dyld_call_module_initializers_for_dylib`, call `__dyld_func_lookup`, test the result, `bctrl` with the header.
* The 12-trial `fnfuzz_n` rerun of every other differing row (below) is the authoritative one (`tr17/n12_*.out`).

## 2. v17-only rows found by the imp run (REAL #324 REGRESSION — fixed in v18)

`__ZNSs6resizeEmc`, `__ZNSs7replaceEmmPKcm` differ in v17 and not in baseline (r3 = 1a6e0002 (stack) vs stock `this`; digests equal).
Cause: the same class as the string constructor — a wrapped *bare call statement* `NAME` / `(args);` (name and argument list on two lines) was not joined by
`fix_r3_returns.py` (`join_stmts` joined only wrapped assignments), so the call was untracked and `rr_` kept a stale value.
Fix (tool, not a guard): the joiner also joins wrapped bare calls (da9e90b7). Old tool vs new tool on identical input: exactly 11 functions change
(TIntermediate::outputTree, TSymbolTable::dump, TFunction C4, removeOrphanedCompilerTemp, PPCRuntimeCompilerLoadSource{AV,NO}, ClearDestedOpRegisters,
string erase/resize/replace(iter)/replace(pos)); v17 == old-tool output on all 11 (so v18 = v17 + those 11 blocks). v18 = 824942e7 (+ swap, below).

## 3. Rows that differ, all pre-existing (code identical to baseline), all r3-only

Every row: status equal, digest equal, f1 equal, only r3 differs (`tr17/n12_*.out`). Callers: static scan of the stock disassembly
(`/tmp/rdr.py`-style: next instructions after each `bl`, symbol-stub calls included, tail-`b` followed into the containing function's callers).

| row (ledger) | what differs | stock r3 source / rebuilt r3 source | direct callers read r3? | disposition |
|---|---|---|---|---|
| `__ZNSs4swapERSs` (plain,rz) | r3 on some trials | stock: address of the stack temp passed to `get_allocator` (callee = bare `blr`); rebuilt called `get_allocator()` with the args dropped | none found (no direct call site) | **real dropped-args defect, harmless**; fixed in v18 (pass the temporaries) |
| `_CheckRemoveAvailableCopyTable` (plain,rz) | r3 (stock entry arg / loop value, rebuilt -1) | stock reloads `lwz r3,0x68(r1)` (its own entry r3) on some exits, a `_GetStreamArray` result on others | 2 sites: `no`, `no` (one via Remove) | void-by-evidence (OTHER exits; no reader) |
| `_RemoveFromAvailableCopyTable` (rz) | r3 | tail result of Check | 1 site: `no` | void-by-evidence |
| `_PPEmulatorVariableSwizzleFromMask` (rz) | r3 (+4) | stock `addi r3,r3,1` word index vs rebuilt | 1 site: `no` | void-by-evidence (OTHER) |
| `TIntermAggregate::~D0`, `TIntermSymbol::~D0/~D1`, `basic_string::reserve` (rz) | r3 = callee result | stock exit r3 = result of `basic_string::_Rep::_M_destroy` (a void function: whatever it left in r3); rebuilt returns the result of another call | none direct (virtual dtors / library) | void in C++ (destructor, reserve): void-by-evidence; indirect callers not enumerable statically |
| `_PPEmulatorProgramInitialiseHandleBanks`, `_glpDisassemble1Op` (ctx) | r3 = callee result | stock exit r3 = `memset` / `sprintf` result; rebuilt = a different call's result | 1 site each: `no` | void-by-evidence |
| `_BlockAddSuccessor` (ctx) | r3 (`add r3,r3,r0` vs call result) | computed pointer vs callee | 3 sites: no / returns / tail->BlockAddPredecessor (callers: `no`) | void-by-evidence |
| `TIntermBranch::traverse` (ctx) | r3 (constant vs data pointer) | stock `li r3` constant, rebuilt `li r3,mh` data | none (virtual) | void-by-evidence (virtual void) |
| `TPoolAllocator::push` (ctx) | r3 = this+0x20 vs this | stock `addi r3,r3,0x20` then `_M_insert_aux`/stays | 3 sites: tail from InitializeGlobalPools (callers `no`), `no`, `no` | void-by-evidence (OTHER exits) |
| `Binding::CatName`, `ParseSymbol::CatName/SetName` (ctx) | r3 = returned pointer | stock CatName exit r3 = `r28` (a saved arg/copy), SetName = `strncpy` result; rebuilt = `this`-relative address | 3 / 4 / 6 sites, all `no` | void-by-evidence |
| `ParseSymbol::ChangeArrayNameForArrayIndex` (ctx) | r3 | stock exit r3 = whatever `free` left (void callee); rebuilt = `rr_` local | none direct (address in data at 0xd0a64: table) | void-by-evidence for direct callers; indirect callers not established |
| `ConstantAllocationList::addConstant` (ctx) | r3 | stock exit r3 = whatever `free` left (void callee); rebuilt = `lwz` of a member | 2 sites: `no`, `no(b)` | void-by-evidence |

## 4. imp ledger (canonical nargs verified: "argument counts for 2 of 2 imports", no WARNING)

Baseline 9 rows / v17 10 rows (v17 = baseline minus `_PPParserCreate` plus resize/replace, which v18 removes).
* `_PPParserCreate` (baseline only): "REBUILT READS UNINITIALISED STACK" — the baseline rebuilt returned r3 from uninitialised stack (st 14/0); in v17 it equals stock: a #324 *fix* confirmed.
* `_PPCConstantsAndScratchInitialise`: f1 only (stock = last divisor `f30` = log2 e, rebuilt returns the quotient `f31`), memory digest equal; both callers (97b7bd00, 97be56e0) ignore f1: void-by-evidence (pre-existing, same in baseline).
* `TGenericLinker::RemoveUnreachableFunctions`, `OptimizeFunctionIO`, `TPoolAllocator::push`, `ConstantAllocationList::addConstant`, `Binding::CatName`, `ParseSymbol::CatName/SetName`: r3 only, same counts in baseline and v17 (pre-existing OTHER-exit rows).

## 5. Rows NOT meeting criterion 1 stay listed in the blocker table (OTHER exits): the "void-by-evidence" above is a static no-reader finding, not a proof for indirect callers.

## 6. 300-trial controls (Dec 12 13:35-13:51, `fnfuzz_n`, one process, mini ledgers of the 19 rows; `tr17/*300_*.out`)

| run | plain (2 rows, 600 trials) | rz (8 rows, 2400) | ctx (11 rows, 3300) |
|---|---|---|---|
| stock-copy self-control (same dylib both sides, ledger col4 = col3) | 0 differ | 0 differ | 0 differ |
| baseline `us_54110ae8` vs stock | 2 differ (123 trials) | 8 differ (422 trials) | 10 differ (684 trials) |

* Every differing baseline trial differs in r3 ONLY (status, digest, f1 equal): the 18 rows are pre-existing and are not caused by #324; the harness is noise-free (self-control 0/6300).
* Per-row baseline trial counts (of 300): CheckRemoveAvailableCopyTable 101 (plain)/104 (rz), swap 22/26, SwizzleFromMask 114, RemoveFromAvailableCopyTable 25, AggregateD0 20, SymbolD1 55, SymbolD0 59, reserve 19, InitialiseHandleBanks 4, glpDisassemble1Op 6, BlockAddSuccessor 2, Branch::traverse 38, TPoolAllocator::push 172, Binding::CatName 102, ParseSymbol::CatName 105, SetName 118, ChangeArrayNameForArrayIndex 53, addConstant 85.
* `___initialize_Cplusplus` is the only row that differs in v17 and not in baseline: harness artefact (section 1), absent with `fnfuzz_n`.
