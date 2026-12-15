# glprog b7 (us_b7f2a7aa) NaN-mode fnfuzz: imp and ctx, triage with controls (Dec 14, fork F)

Harness `fnfuzz_F344b` (commit b8d081dc stack: #344 fork check + #345 TRIALLOG_EVERY), `FNFUZZ_TRIALLOG_EVERY=20`, `ulimit -u 280`, env `STACKFILL=0 STACKFILL2=5a5a5a5a RUNINIT=1 NANCANON=1 FLOATARGS=1 LISTUNINF=1 LAZYSTOCK2=1 LISTDIFFS=1 NANMODE=1`; imp adds `INTERPOSE=1 IMPORT_NARGS=nargs_glprog.tsv`. Stock = `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib`, rebuilt = `us_b7f2a7aa/sbs/libGLProgrammability.dylib`. Image-diff b7f2a7aa vs f7ee837f is `_lAddToTree` only. Row 221 (`BindingTable__InsertUniformArray`) is UNCOVERED (#343) and excluded from the imp ledger (487 rows). Files here: `diff_lines.txt` (every DIFF line of both runs), `controls.txt` (summary lines of every control), this file. G5 originals: `~/rung3/fnf_F/d_seq/`, `d_seq2/`, `d_ctl/`.

## Counts (chunk summary lines cross-checked against an unanchored `DIFF <name> <addr> (` grep; see #346 for the glued-line defect)

| run | functions | trials | differ (summary) | DIFF lines (unanchored) | status 14 on first differing trial | other |
|---|---|---|---|---|---|---|
| ctx NaN, 100 trials, 3 chunks, alarm 0.3 s | 478 | 47,900 | 76 | 76 (anchored 75: `_mem_FreePool` glued to a malloc stderr line) | 69 | 7 |
| imp NaN, 100 trials, 3 chunks, alarm 0.3 s | 487 | 48,900 | 78 | 78 | 70 | 8 |

173 (ctx) and 139 (imp) rows are uninformative (always the same signal), 0 nondeterministic in the stock; these are not counted as passes.

## Status-14 rows: a 0.3 s wall-clock watchdog artefact

The alarm is `ualarm(alarm_us)` in the forked child (fnfuzz.c, ITIMER_REAL, default 300000 us), so a trial starved at load 5-7 can time out. Controls (same 12-row imp sample incl. `_FreeHashTable`, `_ProgramFree`, `__ZdlPv`, ...):

| control | result |
|---|---|
| stock vs byte-copy of stock, alarm 0.3 s (load 5-7) | 7 differ of 12, 35 ndtrials, every differing first trial st=14 in one run and 0 in the other |
| stock vs byte-copy, alarm 3 s | 0 differ, 0 ndtrials, PASS |
| stock vs copy, 12 other wrapper rows, 0.3 s and 3 s (lower load) | 0 differ at both |
| ctx: stock vs copy, 12 status-14 rows, 0.3 s / 30 s | 0 / 0 differ |
| mismatch control (rebuilt offsets rotated by one row), F344b | 12/12 differ: the comparison detects wrong functions |
| rebuilt vs stock, 12 rows: F344b / F344 / F13 / E4 at 0.3 s | 12 / 10 / 10 / 6 differ; the status-14 rows change from binary to binary, the 4-5 non-status-14 rows reproduce on all |
| rebuilt vs stock, same 12 rows, alarm 3 s | 4 differ (the four non-status-14 rows); the eight status-14 wrapper rows do not differ |
| **ctx, the 69 status-14 rows alone at 30 s** (68 + `_mem_FreePool`) | 0 differ, 0 ndtrials (6,800 + 100 trials) |
| **imp, the 70 status-14 rows alone at 30 s** | 0 differ, 0 ndtrials (7,000 trials) |

The cause of the 0.3 s timeouts (machine load vs functions that genuinely take about 0.3 s on garbage structures) is NOT established; either way the rows are resolved as "0.3 s watchdog artefact: 0 differ at 30 s", never as passes of the 0.3 s run. The harness label `REBUILT READS UNINITIALISED STACK` on these rows is the harness's own heuristic and is wrong for them (the runs differ on a timeout).

## The 8 rows with another status: typed-spec check on the head image

Existing specs (`Tests/userspace/glp_binding_spec.txt`, `glp_activeq_spec.txt`, `glp_findbind_spec.txt`, `glp_d1op_spec.txt`), imp interpose, 600 trials per row, alarm 3 s; each spec ran real, stock-copy control and mismatch control (`_FreeHashTable` appended as an untyped filler row):

| spec | rows | real | stock-copy | mismatch |
|---|---|---|---|---|
| binding (`GetSymbolTable`, `Binding__GetString`, `BindingTable__GetString`, `TGenericLinker__GetBindingTableString`) | 5 | 0 differ / 3000 | 0 | 5 differ |
| activeq (`getActiveAttrib`, `getActiveUniform`) | 3 | 0 / 1800 | 0 | 3 differ |
| findbind (`FindAttribBindingLocationByName`, `FindClientUniformBindingLocationByName`) | 3 | 0 / 1800 | 0 | 3 differ |
| d1op (`_glpDisassemble1Op`) | 2 | 0 / 1200 | 0 | 2 differ |

With typed in-domain arguments all eight rows agree, so their random-ledger ctx/imp DIFFs are garbage-context artefacts (a table index or a boolean outside its domain, deliberate #15 lookups), as recorded in the Dec 12 k325 evidence, now re-proved on the head image. The ctx NaN non-status-14 rows are `GetSymbolTable`, `Binding__GetString`, `BindingTable__FindAttribBindingLocationByName`, `BindingTable__FindClientUniformBindingLocationByName`, `TGenericLinker__getActiveUniform`, `TGenericLinker__getActiveAttrib`, `_glpDisassemble1Op`; imp NaN adds `BindingTable__GetString`. No gdb was needed. This shows agreement on in-domain inputs only. Whether real callers stay in those domains is NOT established (unchanged class statement); the typed specs show nothing about behaviour outside the typed domains.

## Accounting

* imp NaN: 78 DIFF rows = 70 watchdog artefacts (0 differ at 30 s) + 8 garbage-context artefacts (0 differ typed). Candidates left: 0.
* ctx NaN: 76 DIFF rows = 69 watchdog artefacts + 7 garbage-context artefacts. Candidates left: 0.
* Not covered by these runs: row 221 (#343), the 173 / 139 uninformative rows, imp plain, rz and ctx plain (stages running at the time of writing).
* Harness defects found on the way: #344 (unchecked fork), #345 (TRIALLOG fsync throttle, measured: none 112/s, every trial 2.5/s, every 20 23/s), #346 (stderr glued onto DIFF lines). The 0.3 s default alarm is unchanged in main; a scaled alarm or an automatic status-14 rerun alone is proposed in the issue to be filed for it.
