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
