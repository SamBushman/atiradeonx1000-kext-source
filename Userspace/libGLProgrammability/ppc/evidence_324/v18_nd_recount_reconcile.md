# #324 v18 recount with the ND-aware harness (fnfuzz_F12, F's b9a8b1dc counting) - counts of record

Run: `nd_recount/run_v18.sh` (coordinator), one parent, same env as r3run4.sh/r3imp.sh, load 4-7. Extracts in `nd_recount/v18_*.summary.txt`; full outputs (up to 27 MB) stay on the G5 in `~/rung3/g181/nd_recount/v18/`.

| ledger | functions / trials | differ | ndtrials discarded | NDSUM rows | earlier gate (fnfuzz_n) |
|---|---|---|---|---|---|
| plain | 473 / 5676 | 1 | 0 | 0 | 1 |
| rz | 556 / 6672 | 7 | 0 | 0 | 7 (the coordinator's "8" is not in r3_v18_rz.out: 7 DIFF lines, identical name set) |
| ctx | 320 / 3840 | 10 | 0 | 0 | 11 |
| imp | 337 / 4056 | 8 | 0 | 0 | 8 (identical name set) |

All v18 ledgers: 0 trials discarded, so no row PASSed with hidden trials.

## ctx: rows that dropped out / appeared (name sets of the DIFF lines, old r3_v18_ctx.out vs nd_recount/v18/ctx.out)

| row | old run (fnfuzz_n, 14:28-14:34) | recount (F12) | reconciliation (single-function reruns, `recon_ctx_rows.txt`, 3 runs each binary, load 5.9-6.5) |
|---|---|---|---|
| `_BlockAddSuccessor` (OTHER-exit row) | DIFF trial 0: stock r3=02500314, rebuilt 02500310 (heap pointers 4 apart), digests equal | agrees, 0 differ | **harness-version dependent, not load**: fnfuzz_n reproduces the DIFF 3/3 (r3 025002d4 vs 025002d0), fnfuzz_F12 shows 0 differ 3/3. Cause of the difference between the two binaries NOT established (F12 is built from a later fnfuzz.c with slot-recorder/mask changes). The row stays a criterion-1 NOT met row either way: its r3 is a heap pointer. |
| `ParseOperand::ClearSwizzles` | status 14 in one trial ("rebuilt reads uninitialised stack") | agrees | 0 differ in 3+3 reruns; the status-14 trial does not reproduce; cause stays "not established" |
| `_mem_Alloc` (new) | agreed | DIFF trial 8: rebuilt st=14, stock st=0, r3/digest equal; the RUNINIT rerun (DT line) agrees: st=0 both, r3=0, dg=8916514f | **watchdog (status 14 = SIGALRM at 0.3 s), not a code difference**: the second (RUNINIT) run of the same trial agrees; 0 differ in 3+3 single-function reruns |

## baseline (54110ae8) plain: 4 differ, 1 ndtrial discarded

`NDSUM __ZNSs6assignEmc 1 of 12 trials discarded` - trial 0 mode 0, args `5007dbb8 4000000 0 2000000 dcd1445d` (n = 0x4000000 = 64 MiB):

```
stock run1 st=14 r3=00000000 dg=0762262f | stock run2 st=0 r3=5007dbb8 dg=0762262f | rebuilt st=0 r3=5007dbb8 dg=0762262f
```
Classification: stock run 1 hit the 0.3 s watchdog (status 14) filling 64 MiB; the second stock run completed and equals the rebuilt run in status, r3 and arena digest, and run 1's digest equals both. No hidden difference on this trial. (The 4 baseline DIFF rows: `_PPCRuntimeCompilerBuildTransferSwizzle`, `_clearFuncInfoList`, `_CheckRemoveAvailableCopyTable`, `__ZNSs4swapERSs` - all known baseline rows.) rz/ctx/imp baseline and v17/v15 recounts are queued behind this (nd_recount/chain_tags.sh).

## Addendum 19:25 - `_BlockAddSuccessor`: why fnfuzz_n and fnfuzz_F12 disagree (layout, not r3 logic)

`nd_recount/fnfuzz_n_vs_F12.diff` (55 lines, fnfuzz_n.c md5 18c54834... vs fnfuzz_F12.c): no change to r3 comparison, heap-pointer handling, ARENA_KB, trial seeding or LAZYSTOCK2. The changes are the import-name print, MASKWORDS (inactive unless the env var is set), the ND/NDSUM printing, and one line that adds a **static array `saved_a[ARENA_MAX/4]`** (the FNFUZZ_VERBOSE ND arena dump). Experiments (G5, same ledger row, same env, gcc-7 -O1, rebuilt from the sources):

| binary | `_BlockAddSuccessor` ctx row |
|---|---|
| fnfuzz_n, `./` or absolute path | 1 differ (trial 0 r3 stock ...2d4 / rebuilt ...2d0) 3/3 |
| fnfuzz_F12 (prebuilt, and rebuilt from fnfuzz_F12.c) | 0 differ |
| n.c rebuilt here (`n_O1`) | 1 differ (r3 02500304 vs ...30x) |
| F12.c rebuilt here (`f_O1`) | 0 differ |
| **F12.c with only the `saved_a` static array removed** (`f_nosave`) | **1 differ again** |

So the only change that turns the difference into agreement is the extra static array, i.e. a different process memory layout: the row's r3 is a pointer (stock/rebuilt 4 bytes apart) whose value depends on layout. F12 does not normalise heap pointers by default. The row is a layout-sensitive r3 difference, present in the old layout, hidden in F12's: it stays a criterion-1 NOT-met row, and F12's smaller ctx count (10) is not a count of record by itself. **ctx counts of record = both sets: fnfuzz_n 11 / F12 10 (union 11 names: the 10 F12 rows plus `_BlockAddSuccessor`; `ClearSwizzles` is the status-14 row that did not reproduce).** Open item for F: make `saved_a` heap-allocated only under FNFUZZ_VERBOSE so the standard layout is unchanged (`f_nosave` reproduces n's behaviour). Any other row that PASSed only under F12's layout is not excluded by this evidence; the v17/v15/baseline recounts (running with fnfuzz_F12 as instructed) should be read with this caveat.

## Addendum: baseline `__ZNSs6assignEmc` long-alarm rerun (`assign_long_alarm.txt`)
Single-function run with the baseline plain ledger: ALARM_US=300000 (load 7.7): 0 differ, 0 ndtrials; ALARM_US=5000000 twice: 0 differ, 0 ndtrials. The discarded trial of the full run does not recur in isolation, and with a 5 s alarm trial 0 (n=64 MiB) agrees stock vs rebuilt: no hidden difference.

## Addendum: F13 v18 plain, second differing row `_pow_10` (F13 plain: 473f/5676t, 2 differ, 0 ndtrials)

Row 2 = `_pow_10` (i->v): trial 2 args `5005ec84 0 5001bdf4 a227323c 312`: "REBUILT READS UNINITIALISED STACK ... st 14/0 r3 00000000/00000004 dg 196239be/196239be", stock st=14. Digest and the arena are equal; the only difference is status 14 (SIGALRM, the 0.3 s watchdog) in ONE of the runs. F12 recount and the original gate: not a DIFF row (the status-14 trial happens at random). Runs (F13, G5 load 6.7-8.7; `pow10_classification_runs.txt`):

| run | result |
|---|---|
| 12 trials, default alarm, 3 runs | run1: 1 differ (trial 2 as above) + 1 ndtrial; run2: 0 differ; run3: 1 differ (trial 11, stock st=14, rebuilt st=0). The failing trial changes from run to run |
| 12 trials, ALARM_US=5000000, 2 runs | 0 differ, 0 ndtrials both |
| stock-copy control (stock vs a byte copy of stock, col4=col3), 12 trials | 1 differ (trial 1: stock st=14, "rebuilt" st=0): the same signature with identical code on both sides |
| 300 trials rebuilt, default alarm | 1 function differs (26 of 300 trials), 21 ndtrials discarded; every ND/DIFF trial is st=14 against st=0 with equal r3 and digest on the completed side, in either image, in either run order |
| 300 trials stock-copy control, default alarm | 1 differs (16 of 300), 20 ndtrials, identical pattern |
| 300 trials rebuilt, ALARM_US=5000000 | **0 differ, 0 ndtrials** |

Classification: **0.3 s watchdog under load, not a rebuilt difference and not a layout-dependent pointer.** The stock-vs-stock control reproduces the row at the same layout; with a 5 s alarm 300/300 trials agree and no trial is discarded. (Side effect worth noting for every recount: at load 7-8 `_pow_10` has a ~7% chance per trial of exceeding 0.3 s, so rows flagged only by status 14 under this load need the control/long-alarm pair before they count.)

## TABLE OF RECORD, v18 (514feb7f) = fnfuzz_F13 (original layout); F12 sets kept as the pairing

| ledger | F13 (record) | F12 (pairing) | names F13 vs F12 |
|---|---|---|---|
| plain | 473f/5676t, 2 differ, 0 ndtrials | 1 differ | + `_pow_10`: watchdog artefact (stock-copy control + 5 s alarm, section above) |
| rz | 556f/6672t, 7 differ, 0 ndtrials | 7 | identical names |
| ctx | 320f/3840t, 11 differ, **4 ndtrials in 2 NDSUM functions** | 10 differ, 0 ndtrials | F13 = 9 common + `_BlockAddSuccessor` (layout-sensitive r3 pointer, hidden by F12's layout) + `_PPParserCreate` (watchdog, below); F12 had `_mem_Alloc` (watchdog) instead |
| imp | 337f/4056t, 8 differ, 0 ndtrials | 8 | identical names |

F13 ctx 11 differing names: `_BlockAddSuccessor` `_glpDisassemble1Op` `_PPEmulatorProgramInitialiseHandleBanks` `_PPParserCreate` `ParseSymbol::ChangeArrayNameForArrayIndex` `ParseSymbol::CatName` `ParseSymbol::SetName` `TIntermBranch::traverse` `TPoolAllocator::push` `ConstantAllocationList::addConstant` `Binding::CatName`.

### ctx NDSUM rows (F13 run 19:2x; reruns 19:5x at load 4.0-5.1, `ctx_ndsum_classification_runs.txt`; "stock-copy" = stock vs byte copy of stock at the same layout)
| function | discarded trials (stock run1 / run2 / rebuilt) | long-alarm / control |
|---|---|---|
| `_PPParserScopeCreate` (3 of 12) | trial 6: st=14 / st=0 r3=02300330 / rebuilt st=14; trial 9: st=14 / st=0 r3=02300330 / rebuilt st=0 r3=02300330; trial 10: st=14 / st=0 / rebuilt st=14. dg equal in all (status and r3 differ only, no arena word differs) | default alarm reruns still show 1 ND trial per run (status 14, and once r3 023002f0 vs 02300330 with both stock runs st=0, rebuilt = run1 value: heap pointer 0x40 apart between the two stock runs); stock-copy default also has a ND trial (st=14). **ALARM_US=5 s: 0 differ, 0 ndtrials in 2 runs of the rebuilt image and in the stock-copy control** |
| `BindingTable::BindingTable(unsigned)` (1 of 12) | trial 5: stock run1 st=14 dg=8fea76ae / run2 st=0 r3=041a4000 dg=a54fb968 / rebuilt st=0 r3=041a4000 dg=a54fb968 (run1 was cut off by the alarm so its digest is partial; rebuilt equals the completed stock run2) | 6 reruns (default x2, 5 s x2, stock-copy x2): 0 differ, 0 ndtrials |
Classification: watchdog (status 14) trials; in every ND trial the completed stock run and the rebuilt run agree in status, r3 and digest, so nothing real is hidden; the 5 s alarm removes all of them. One open detail: the single `_PPParserScopeCreate` trial where both stock runs completed but returned heap pointers 0x40 apart (r3 023002f0 vs 02300330, equal digest) is a stock self-disagreement of a heap-pointer r3 that did not recur under the 5 s alarm; the rebuilt image returns the first value, and the same pointer-layout caveat as `_BlockAddSuccessor` applies (criterion-1 status of that row is unaffected: it is a DIFF/ND-only row).

`_PPParserCreate` (F13 ctx DIFF, new vs F12): trial 8 "st 0/14", r3 02801600, equal digest; default-alarm reruns alternate between DIFF/ND on that trial, **the stock-copy control reproduces the same DIFF on trial 8**, and the 5 s alarm gives 0 differ in 2 rebuilt runs and in the stock-copy control: watchdog artefact (note: the plain-ledger row was a known "baseline reads uninitialised stack" fix).

## Baseline (54110ae8) F13 recount and v18-vs-baseline name sets (both fnfuzz_F13, same ledgers retargeted per image)

| ledger | baseline | v18 | baseline-only names (rows #324 v18 fixed: now agree with stock) | v18-only names |
|---|---|---|---|---|
| plain | 473f/5676t, 4 differ, 1 ndtrial | 2 differ, 0 | `_clearFuncInfoList` `_PPCRuntimeCompilerBuildTransferSwizzle` `Std::string swap` (`__ZNSs4swapERSs`) | `_pow_10` (watchdog artefact, see above) |
| rz | 556f/6672t, 16 differ, 0 | 7 differ, 0 | `_clearFuncInfoList` `_PPCRuntimeCompilerBuildTransferSwizzle` `_PPCRuntimeCompilerSwizzleRegisterAV` `_PPEmulatorVariableMaskFromSwizzle` `ParseSymbol::TrimNameToBase` `BindingTable::AddSingleUniformReference` `ParseOperand::PopDirectIndex` `TAllocation::checkAllocList` `swap` (9 rows) | none |
| ctx | 320f/3840t, 10 differ, 0 | 11 differ, 4 ndtrials (classified above) | none | `_PPParserCreate` (watchdog artefact: stock-copy control reproduces it, 5 s alarm 0 differ) |
| imp | 337f/4056t, 8 differ, 0 | 8 differ, 0 | none | none |

Baseline plain NDSUM row: `__ZNSs6assignEmc` trial 0 (n = 0x4000000): stock run1 st=14, run2 st=0 r3=5007dbb8, rebuilt st=0 r3=5007dbb8, digests equal in all three: the 0.3 s alarm on the 64 MiB fill; classified as a watchdog artefact (long-alarm rerun, section above: 0 differ/0 ndtrials at 0.3 s and 5 s). Nothing is hidden. All other baseline rows remain differing in v18 (r3-only rows with no stock reader, OTHER-exit rows); the ctx/imp sets are unchanged by v18 apart from the artefact. Net effect of v18 on the forced-r3 ledgers: 3 plain + 9 rz rows removed, no row added except harness artefacts.
