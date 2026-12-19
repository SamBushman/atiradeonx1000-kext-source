# callsig.py - call-site argument-register class comparison, stock vs head, all CLOSED rows (fork H, Dec 19, #360 follow-up)
Per call: the argument registers written in the straight-line window before it (GPR r3..r10, FPR f1..f13). A function is flagged when the multiset of per-call
(#FPR-arg-regs written, highest GPR arg reg written) over FPR-writing calls differs between stock and head. VALIDATED on the #360 defect: _RepifyConstantLoopSimple stock
(nF=1,hiGPR=10) vs head355b (nF=2) -> flagged; vs f360 (nF=1) -> not flagged.
LIMITS (heuristic): window sees only registers written locally (pass-through args invisible); compiler differences (tail calls, scheduling, inlined float helpers, FPR scratch) produce
false positives. callsig_all.tsv = result over the 3121 closed rows on the current heads (GLEngine 3b8fd502, GLDriver f358, glprog f360, GA/VA). Not closure evidence by itself.
