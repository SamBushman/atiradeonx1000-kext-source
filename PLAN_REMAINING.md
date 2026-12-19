# PLAN_REMAINING: the 6,025 open rows (H, Dec 19)

Ledger at strict 3123 closed. Open: 3,557 NOT-ESTABLISHED + 2,468 NO-EVIDENCE = **6,025 rows, 2.85 MB of stock code**.
One primary reason per row (priority top to bottom), derived from `PROOF_LEDGER.tsv` col 6/10/16, `unreached_not_run.tsv`, `extent_check.tsv`, `state_moves.tsv`, `stub_dependencies_dec18.txt`.
Reproduce: `python3 Tools/userspace/classify_open_rows.py` (run from the repo root).

| Class (primary blocking reason) | Rows | Bytes | GLDriver | GLEngine | glprog | other |
|---|---:|---:|---:|---:|---:|---:|
| A1 never run, small leaf/call (<=256 B): plain/ctx ledger row can be auto-generated | 1825 | 112 K | 1534 | 71 | 217 | 3 |
| A2 never run, loops or >256 B: needs a graph spec | 643 | 605 K | 491 | 97 | 49 | 6 |
| G1 agreement + controls, **no block coverage** (AGREE-CTL-NOCOV) | 1462 | 690 K | 687 | 473 | 298 | 4 |
| G2 agreement only, no controls, no coverage (AGREE-NOCOV) | 1091 | 385 K | 102 | 984 | 0 | 5 |
| F extent truncated/padded/overlap, evidence covers only part | 706 | 809 K | 561 | 74 | 61 | 10 |
| H unexplained DIFF (triage; contains real defects such as #358/#371/#372/#373) | 108 | 127 K | 71 | 10 | 27 | 0 |
| C blocks unreached, leaders known (reachable by input synthesis) | 110 | 41 K | 7 | 1 | 102 | 0 |
| B all trials fault early / same signal (needs valid object graph) | 72 | 84 K | 0 | 60 | 0 | 12 |
| E stubbed or unclosed callee | 8 | 1 K | 0 | 0 | 8 | 0 |
| D rot control not discriminating | 0 as primary | | | | | folded into G1/C (decided only after coverage reruns) |
| **Total** | **6025** | **2.85 M** | **3453** | **1770** | **762** | **40** |

Corpus totals: GLDriver 3,453 (57%), GLEngine 1,770, glprog 762, GA/VA/libGL 40. Size buckets: 1,559 rows are <=64 B, 2,221 are 65-256 B, 1,688 are 257-1K, 557 are >1K.

## Cheapest generic mechanism per class, and measured rate
Measured on the G5 (Dec 19, imp-mode graph-spec rows, 100 trials): one real+same-copy+rot triple takes about 45 s per parent, so about 80 triples/hour/parent and about 240/hour with the 3-parent limit. Coverage binary cov16 and block-credit tool are in use. Plain/ctx ledger rows have no graph build and should be faster (not yet measured; assume 2x).

| Class | Mechanism | Rows it can close (estimate) | Rows per G5-hour (3 parents, estimate) |
|---|---|---|---|
| A1 | auto-generated plain/ctx rows + generated true-extent block list + auto rot partner | 50-60% close, rest fall to C/B | 250-500 attempted, ~150-300 closed |
| G1, G2, F | rerun the SAME existing recipe with `FNFUZZ_COVBLOCKS` on the true extent (no new spec); G2 also needs same-copy and rot rows | 30-50% close, rest give measured unreached leaders (-> C) | ~200 attempted, ~80-100 closed |
| C | path-directed input synthesis from the guard of each unreached leader (F emulator + `uncovered_guard_triage`; forced-arm `gset` for table gates) | glprog 102 rows now; plus residue of A1/G | ~20-40 (human-speed bound by spec building) |
| A2, B | type-directed graph-spec generator from struct layouts (ptrarg audit, decompile structs) | 20-40% of 715 | ~10-30 |
| H | triage by hand; real rebuilt defects found here (#371/#372/#373) | n/a (gains defects) | n/a |
| E | F specs for the 5 traverse virtuals and 2 TGenericLinker getters | 8 | handful |

The rates for A1, G1/G2 and F are estimates from the chain timings above plus the observed close fraction of earlier ledgers (glprog 355b: 22 of 22 real/sc/rot triples qualified; fi01: 311/330 blocks). They are not measurements of these classes.

## Proposed three mechanisms, ordered by rows per effort

1. **Auto pipeline: ledger + true-extent block list + coverage + auto rot partner (covers A1, G1, G2, F: 5,084 rows, 84% of open).** Reuse the existing plain/ctx/imp ledgers and recipes; generate `blocks_*.tsv` for every row from the listing leaders and true extent; run cov16 with block credit; choose the rot partner by signature (static check: same arity, completes normally on mapped args, writes visibly different state; library seeded with ParseWhileLoopStack__push, fpilEmitEmptyProgram). Effort: about 1-2 days (block-leader generator for all rows, partner library, one driver). Yield: the largest by far; also turns G1/G2/F into measured C/B rows.
2. **Path-directed input synthesis for unreached leaders (C plus the residue from 1).** Needs F's emulator and the guard triage; includes forced-arm `gset` and malloc-fault specs as in the fi01 work (46f24 etc.). Effort: about 2-3 days to automate guard-to-input solving (SMT already exists for PROVEN-SEMANTIC). Yield: bounded by how many rows 1 leaves with 1-5 unreached leaders; glprog (102) is the first target.
3. **Type-directed graph-spec generator (A2 and B, 715 rows, GLDriver-heavy).** Generate valid object graphs from struct layouts so functions stop faulting early. Effort: highest (about a week); yield the lowest per hour; do it after 1 and 2 show the residue.

Side tracks that are not closure: H (108 DIFF rows; real defects have appeared here), E (8 rows via F), and the pending head changes (#371/#372/#373 fixes) which reset f358/3b8fd502 evidence for the affected functions only.

## Note found while starting mechanism 1 (glprog A1)
Of the 217 glprog A1 rows, 152 carry static_class NO-HEAD (stock function not paired to a head function by name): 124 of the 217 are tiny stock-only splits (`*__body`, `*errorReportTail`, millicode, `_dyld_*`; 181 are under 16 B). The ip imp/ctx/rz ledgers only contain 497/486/717 functions, so only 9 of the 217 are in a runnable ledger. For glprog A1 the first step is therefore (a) resolve head pairing by mangled name (208 NO-HEAD glprog rows are already VERIFIED-DIFFERENTIAL that way), then (b) generate ledger rows, not just run existing ones. Counts above still use the unmodified classifier (it does not use static_class).

## Rules held through all three
Closure needs the union of qualifying covouts over every true-extent block, a working same-copy control (0 differ), a discriminating rot partner (both sides complete, digests differ), at least 100 trials, at least 1 stock normal-completion trial, per-trial block credit, and closed stubbed callees. Static unreachability is not a disposition; forced-arm runs are.
