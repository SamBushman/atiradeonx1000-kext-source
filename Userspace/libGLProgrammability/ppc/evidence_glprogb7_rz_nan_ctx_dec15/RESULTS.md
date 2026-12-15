# glprog b7: rz NaN and ctx plain (rerun) results and triage; stage table (G5, Dec 15 2026)

Images: stock `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib` (md5 7f9f4e4e29e7ec66dac4748872863b4b = md5.txt), rebuilt `us_b7f2a7aa/sbs/libGLProgrammability.dylib` (b3f46dfb...). Harness `fnfuzz_F344b` (every-20 trial log), `ulimit -u 280`, stage runs at `FNFUZZ_ALARM_US=3000000`, rc 0, no FATAL line. Row 221 (#343) excluded from the ledgers (UNCOVERED).

## Stage results (merged chunk files; summary line checked against `grep -cF 'DIFF '`)
* **rz NaN** (`FNFUZZ_NANMODE=1`, 100 trials): 677 functions, 68,800 trials, **3 differ**, 63 uninformative, 0 nondeterministic. grep count 4 vs summary 3: one `_PPCRuntimeCompilerGetOffsetInRegister` line appears twice in chunk c1 (a stderr line glued onto a stdout chunk, #346), not a dropped row. DIFF rows: `yy_try_NUL_trans`, `_PPCRuntimeCompilerGetOffsetInRegister`, `std____default_alloc_template_true_0____S_refill` (`glprogb7_rz_nan_*`).
* **ctx plain rerun** (300 trials, 8 chunks, 3 s alarm): 478 functions, 143,700 trials, **8 differ**, 166 uninformative, 0 nondeterministic; grep count 8 = summary 8; no FATAL (`glprogb7_ctx_plain_rerun_*`). Rows: `GetSymbolTable`, `Binding__GetString`, `BindingTable__FindAttribBindingLocationByName`, `BindingTable__FindClientUniformBindingLocationByName`, `TGenericLinker__getActiveUniform`, `TGenericLinker__getActiveAttrib`, `_glpDisassemble1Op`, `_HashSetNew`.

## Triage runs (same env, `FNFUZZ_ALARM_US=30000000`, one job each)
`ctl_ctx_alone/sc/rot.txt` (ctx rows, 300 trials), `ctl_rznan_alone/sc/rot.txt` (rz NaN rows, 100 trials, `FNFUZZ_NANMODE=1`); sc = stock vs its byte copy (md5 = stock, ledger reb_off = stock_addr incl. anchor), rot = rebuilt offsets rotated by one row. `ctxrz_summary.txt` has the run lines.

| row | stage 3 s DIFF | alone at 30 s | stock-vs-copy | mismatch | classification |
|---|---|---|---|---|---|
| `_HashSetNew` (ctx) | 1/300 trial 114, **stock st=14 under the stack fill** | not a DIFF | 0 | differs | status-14 artefact of the 3 s alarm; not a result |
| `GetSymbolTable`, `Binding__GetString` (ctx) | 39 / 45 of 300; one image faults (st 10/11), the other not | reproduce (39 / 45) | 0 differ over the 8 ctx rows | 8 of 8 differ | garbage-context artefact: typed spec `glp_binding_spec` (Dec 14, same image/binary, `typed_dec14_summary.txt`) **0 differ / 3000** in-domain, copy 0, mismatch 5 differ. In-domain only; the real-caller domain is not established |
| `BindingTable__FindAttribBindingLocationByName`, `...FindClientUniformBindingLocationByName` (ctx) | 38 / 5 | reproduce | 0 | differ | same, typed spec `glp_findbind_spec` 0 differ / 1800 (3 rows) |
| `TGenericLinker__getActiveUniform`, `...getActiveAttrib` (ctx) | 32 / 41 at 3 s (getActiveAttrib first trial rebuilt st=14) -> 21 / 28 at 30 s | reproduce, fewer (the rest were timeouts) | 0 | differ | typed spec `glp_activeq_spec` 0 differ / 1800 |
| `_glpDisassemble1Op` (ctx) | 6/300 | reproduces (6) | 0 | differ | typed spec `glp_d1op_spec` 0 differ / 1200 |
| `_PPCRuntimeCompilerGetOffsetInRegister` (rz NaN) | 1/100, trial 10: r3 stock 50002f84, rebuilt ff7fffff, digest equal | reproduces | 0 | differs | the #321 function (stock reads an unchecked index past its 36-byte copy; closed (a)). Per-trial read not traced: "consistent with #321, not established" |
| `std____default_alloc_template_true_0____S_refill` (rz NaN) | 81/100 | 81/100; **0 of the 81 has n in 1..128** | 0 | differs | deliberate deviation #225 (stock writes past the free-list table for n>128), as in EVIDENCE_fnfuzz.md l.64 |
| `yy_try_NUL_trans` (rz NaN) | 2/100, rebuilt st=11 | not rerun (own job, see `evidence_glprogb7_rz_plain_dec15`) | 0 (plain, 30 s) | - | not established |

The 7 ctx rows are covered by typed-spec agreement only inside the spec domains (arguments the specs construct); outside it the 3 s ledger runs differ, and why (a table index or flag outside its domain) is the Dec 14 reading, not re-derived row by row here.

## gldValidatePointSize rz plain t8 (GLDriver gldptr; corrected)
**Correction of my earlier reading.** The first single-trial analysis (both images fault at address 0x10 in `gldValidateViewportPolygonOffset`) was run with `FNFUZZ_ARENA_KB=512`, copied from `rowdiag.sh`; the sweeps use the default 128 KB arena, so that was a different arena and a different trial. It is withdrawn. The same applies to every single-trial reproduction in `evidence_glprogb7_plain_gldptr_dec15/controls_and_rowdiag.txt` made through `rowdiag.sh` (they used `FNFUZZ_ARENA_KB=512` and the Dec 11 g181 ledger): "reproduces alone / does not reproduce alone" there is **not valid** and is to be redone with the sweep's env.
With the sweep's env (`d_ctl/uncov/VPS`): trial 8 reproduces the sweep exactly (stock st 0 r3 5001af7c, rebuilt st 0 r3 892c46d7, digests differ). Arena dumps at exit differ in exactly 4 bytes, the halfwords at ctx+0x1ccc/0x1cce (ctx = 0x5001af7c): stock 0x0611, rebuilt 0xc384. Recomputed from the arena words (ctx[8]=0x892c46d7, ctx[0xe4]=0xdada8aae, ctx[0xf4]=ctx[0xf8]=0.0f so the clamp branch `f4 != 0 || f8 != 1.0` is taken, limits ctx[0x108]=0x50013838, ctx[0x10c]=0x71a6b204, ctx[0x2768]=0 so the non-smooth branch): stock `(ctx[8]*ctx[0xe4])>>1` low half = 0x0611 (unclamped); rebuilt clamps ctx[0xe4] up to ctx[0x108] and gets `(ctx[8]*0x50013838)>>1` low half = 0xc384. Both exact. This is the documented **#132 clamp** (rebuilt `part_007.c` `gldValidatePointSize`, comment "#132"); the stock-copy control for the row is clean. Deliberate documented behaviour.

## Stage table (glprog b7 = libGLProgrammability us_b7f2a7aa; GLDriver gldptr = f7ee837f head; rows = random-arg ledgers). "ctl" = stock-copy 0 differ + mismatch differs on every row that was classified.
| corpus | ledger | state |
|---|---|---|
| glprog b7 | rz plain | run, 5 DIFF rows triaged with controls (`evidence_glprogb7_rz_plain_dec15`, d35d8165); 4 classified/cited, `yy_try_NUL_trans` not established |
| glprog b7 | rz NaN | run, 3 DIFF rows triaged here; same 3 rows as plain minus `_BitSetSetEquals`/`__ZNSt11range_errorC4ERKSs` |
| glprog b7 | ctx plain | rerun here: 8 DIFF rows, 7 reproduce, 7 with typed-spec in-domain agreement and controls, 1 timeout artefact |
| glprog b7 | ctx NaN | run Dec 14 (`evidence_glprogb7_nan_dec14`, 7eeb6083): 7 non-14 rows = same typed result; status-14 rows 0 differ at 30 s |
| glprog b7 | imp plain | run (`evidence_glprogb7_plain_gldptr_dec15`, 55cb4016): 56 status-14 rows 0 differ at 30 s; 8 garbage-context rows typed |
| glprog b7 | imp NaN | run Dec 14 (7eeb6083) |
| GLDriver gldptr | rz plain, rz NaN, ctx plain | run (55cb4016): clean-copy rows listed there; **UNCOVERED rows (stock differs from its byte copy): rz plain 8, rz NaN 7, ctx plain 11 of 12**; next stage of work |
| GLDriver gldptr | ctx NaN, imp plain/NaN | not run by F (not established) |
| GLEngine | all ledgers | fork G (g324 branches); not in this evidence |
| GA, VA, libGL | all ledgers | not in F's evidence (not established here) |
| row 221 `BindingTable__InsertUniformArray` | ctx/imp/rz | UNCOVERED (#343); handler fix tested on one hang case, not merged |

Not established: yy_try_NUL_trans; the per-trial read of GetOffsetInRegister; typed-spec domains vs real callers; the cause of the UNCOVERED stock-vs-copy differences (next work item).
