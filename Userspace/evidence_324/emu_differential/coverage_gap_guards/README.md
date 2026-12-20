# Coverage-gap guard report, batch 1 (Fork G, Dec 20)
gapguard.py STOCK.dis emurun_full_output > tsv. For every COVERAGE-GAP row and each unreached stock block leader: predecessor branch (taken/fall side), the compare feeding it, and whether the guarding block itself was reached.
- gapguard_b0.tsv: all predecessors (1,566 lines). gapguard_b0_root.tsv: only conditional branches in REACHED blocks = the guards F's specs must satisfy (the rest are downstream of those).
Caveat: the guard is the branch condition as written; the register/memory field it tests still has to be traced to the arg/graph field to write the spec line.
