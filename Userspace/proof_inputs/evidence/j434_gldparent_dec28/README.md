# j434: GLDriver parent gld_decodeProgramOperandOffset (fork H, Dec 28) - NOT-ESTABLISHED, no credit
Runs (G5 ~/rung3/fnf_F/h7/gldpar28_run{v,vrep,i}; G's parent-level spec + partner gldDepthBitsToFormatMask; 400 trials; all rc 0):
* v and vrep (typed v): head 0 differ, same-copy 0 differ, rot 2 differ (the rot control is expected to differ); v vs vrep head/same/rot outputs BYTE-IDENTICAL (D43 ok, md5s.txt).
* i (typed i, native): head leg 1 differ = 81 of 400 trials with r3 DT (stock r3 keeps the arg-derived bits, rebuilt r3 low-byte masked, e.g. trial 0 stock 84a30416 / rebuilt 00000016), digests equal. So the r3 DT is confirmed natively.
* BLOCK COVERAGE GATE FAILS: true extent blocks 67; native covout hits 66 in all three runs. Block 0x9908 is never reached (emulator predicted 67/67; native disagrees).
Per the parent rule (gates fail -> NOT-ESTABLISHED; with the r3 DT confirmed it could be RUC only after a passed numeric credit): no strict credit, no RUC, no ledger change. Needs r3 picks that reach 0x9908 natively (G).
