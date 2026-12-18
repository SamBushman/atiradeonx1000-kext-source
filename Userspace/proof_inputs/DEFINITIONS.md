# VERIFIED-DIFFERENTIAL (proposed X = 100% of stock-reachable blocks, each uncovered block listed)

A function is VERIFIED-DIFFERENTIAL when ALL hold for a run of the HEAD image:
1. clean stock-copy control for this row (0 differ) AND mismatch/rotated control for this row differs (or the row is marked uninformative-by-design with a stated reason);
2. zero unexplained DIFF for this row (every DIFF is classified: deliberate deviation with test, or fixed and rerun);
3. block coverage: 100% of the stock function's basic blocks that are reachable (static CFG) are executed by at least one non-uninformative trial of the run; every block not executed is listed with its reason, but a listed reason NEVER closes a block (user directive, Dec 18): nothing is dead, unreachable, harness-artifact or unreachable-by-random-args until it has been RUN in isolation and its behaviour verified; fault-only paths are run with the fault simulated; hardware-dependent functions are unit-tested with mocks. Such blocks carry the wording UNREACHED-NOT-RUN (Userspace/proof_inputs/unreached_not_run.tsv) and the row stays out of the closed states. Closure needs 100% executed.

State today (Dec 15): condition 1 is ingested per row (GLEngine plain27 rows 0..198: 146 rows have a clean pair; see PROOF_LEDGER diff_evidence=AGREE-CTL-NOCOV). Condition 3 has NO data: the existing COVERAGE=1 mechanism (-finstrument-functions + COV_FILE) is function-entry only (Tools/userspace/test_coverage.py), it is whole-suite not per-fnfuzz-run, and no basic-block counter exists in any image or in fnfuzz. So the number of rows reaching VERIFIED-DIFFERENTIAL is 0.
Block-coverage options (not started, needs agreement): (a) PT_STEP single-step of the stock side inside fnfuzz and logging pcs per trial (stock code only, no rebuilt instrumentation, exact stock blocks); (b) unicorn replay of recorded trial states; (c) gcc -fprofile-arcs in the rebuilt corpus (measures rebuilt blocks, not stock).


## Trial-count rule (coordinator, Dec 15 10:50)
VERIFIED-DIFFERENTIAL additionally needs >= 50 informative trials per row on stock-vs-head (informative = not UNINF, not status 14), on top of: clean stock-copy control, differing rotated/wrong-address control, zero unexplained DIFF, 100% of stock-reachable blocks.
A row that meets everything else but has fewer trials is COVERED-LOW-TRIALS: not closed, not in the headline, reported on a second line ("including COVERED-LOW-TRIALS"). The runs manifest (runs.tsv column 18) records the trials per row of each run; the ledger uses the maximum over the run's AGREE entries as an upper bound of informative trials (UNINF rows are already excluded per row).
Run lengths: GLEngine plain27 12, ctx30 24, GA/VA coverage runs 100, hand rows 100, gldptr_imp/ctx solo 150.

## Extent rule (coordinator, Dec 15)
"Stock-reachable blocks" means every basic block reachable from the function entry by the CFG walk (`proof_cov.cfg`), over the TRUE extent of the stock function, not over the ledger `size`.
The ledger size is the Ghidra body size and can end before out-of-line blocks that the entry reaches (static audit Dec 15: 865 GLDriver, 150 libGLProgrammability, 85 GLEngine, 23 GA, 28 VA rows;
`Userspace/proof_inputs/extent_check.tsv`, `extent_reach.tsv`). The true extent is the distance to the next function start (ledger rows plus Mach-O symbols of `__text`); only blocks the CFG reaches become leaders, so padding,
jump tables and literal pools in the tail are not counted. Block maps are built with `proof_cov.py blocks --extent extent_check.tsv --corpus <C>`.
A coverage run whose block map used the ledger size on a row with REACHES-BEYOND does not count: the row is COVERED-SHORT-EXTENT (not closed) until it is rerun with the true-extent map.


## PROVEN-SEMANTIC (compositional SMT) - definition (coordinator decision Dec 18)
EQUIVALENT means equal results/memory/call sequence on all inputs where neither side faults (no wild load/store). Memory-access ORDER and which wild access faults first are NOT compared (callee-condition caveat: fault order not compared). A row ingests only with: non-vacuity witness, full mutant battery killed, >= 1 agreeing real run, no conflicting real run (a real DIFF is accepted only when classified as faulting-access order only, listed in smt_comp/diff_accepted.tsv), all internal callees closed.

## Calibration of SMT DIFFERENT counterexamples (fork H, Dec 18)
A compositional-SMT DIFFERENT verdict is a counterexample to the MODEL, not a defect: it states that the two sides differ under the model's over-approximations (unknown indirect callees may read r3..r10; uninterpreted callee results; atomic/FP/address-forming operations; no real memory layout). Such rows are never filed as defects from the SMT result alone. Every DIFFERENT row gets a real stock-vs-head differential with controls on the G5; the explanation of a spurious one is recorded in smt_comp/diff_explained.tsv and appears in the ledger note (first: AliveSymbol, DIFFERENT only because r9 differs at an indirect call; 100-trial real run agrees, every block hit). The same treatment applies to the other 10 counterexample functions when their real runs land (queue: solver_pass3/cmds_cx.tsv).

Model limitation (fork H, Dec 18, coordinator request): at an INDIRECT call the callee arity is unknown, so the model compares r3..r10. A register that is dead for the real callee (e.g. a scratch r9 holding a vtable pointer in one schedule) then yields DIFFERENT. Rule now in proof_smt_comp.py: a DIFFERENT whose counterexample is at an indirect call is reported UNKNOWN ("callee arity unknown; real differential decides"), never DIFFERENT; EQUIVALENT stays strict (all of r3..r10 compared). Restricting the compared registers to r3..r(3+n-1) from the known arity of DIRECT callees is not implemented yet.
Watchdog (fork H): watchdog_h.sh kills by PID only fnfuzz children of my own runner scripts, at >=90 s CPU or 60 s without CPU progress; every kill is logged to d_solver/killed.log with the last trial printed; any row named in killed.log is excluded from ingest (first kill: _LookUpAddStringHash real run, stock trial 18 status 14).

## Head pairing rule (coordinator, Dec 18)
A row paired to its head function by structure (tier B-STRUCT) rather than by word match (tier A-MATCH) is still counted when the differential passes: the pairing basis is structure + behavioural differential (equal results over 100 trials, informative rotated control, full stock-block coverage). A wrong pairing is exposed by that differential (earlier mispairs were found that way). If a later check of the 59 GLDriver pairings finds a mispair, the function is listed in pairing_mispairs.tsv; the ledger then stops crediting the run evidence of that function (pairing-source change triggers the re-check), so the row demotes automatically at the next regeneration. The scoreboard states the A/B split of closed rows (currently 4 A-MATCH + 14 B-STRUCT).
