# Mutation control (fork H, Dec 19 22:10 PST) — order fixed BEFORE any result was looked at (coordinator rule)
Rows with no single-row rot partner (glprog "NONE" rows; VA ava_slot20_enqueue when runnable) get a head-image copy with ONE instruction changed inside the row's own true-extent bytes.
Candidate order (mutpatch2.py, ascending address inside each category, first candidate that passes the gate wins, max 6 tries per row; every try is recorded in the summary):
1. store/load displacement +4 (stw stb sth stfs stfd lwz lbz lhz lha lfs lfd; base register != r1)
2. arithmetic/logical immediate +1 (addi addic subfic mulli ori andi. xori; neither RA nor RT/RS is r1; the 0x60000000 nop is skipped)
3. compare constant +1 (cmpi cmpli)
4. register operand of a data-path X-form (add subf and or xor): RB ^= 1 (never r0/r1)
Never: branches, CTR/LR, nops of calls; no branch-condition flips.
Gate per row (100 trials, fnfuzz_stubfn_cov17, same env as the head run): stock-normal >= 20, DT >= 20 with both sides normal >= 20 among the DT trials, then (for credit) same-copy 0 and real DT 0 and per-trial block credit from the row's head run (d_auto3_*), patch address + patched-image md5 recorded in the ledger note labelled 'mutation control'.
Earlier j61 (store +4 only) counted both-normal over ALL trials, not over DT trials, so its "5 qualifying" is NOT used; j73/j74 (mutglp2) recompute with the DT-only rule.
