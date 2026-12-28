j316 (legs A cov+COVBLOCKS, B plain; stock-vs-head) and j317 (legs C cov, D plain; stock-vs-stockcopy, anchor fixed: stock address on both sides),
same binary fnfuzz_cov 2c4b2106, same seeds, rows restricted to the six covaudit rows (j316 C/D were invalid: anchor line not fixed; replaced by j317).
Result (leg_table.tsv): real DT 0 in A and B, same-copy DT 0 in C and D. Per-trial stock status/r3 equal across A,B,C,D for
_gleFeedbackQuadStrip, _glEnable_ListExec, _glDisable_ListExec, _glCheckFramebufferStatusEXT_Exec -> re-earn strict (original dirs passed the other gates).
_gleAllocVertexMachine: one trial where stock A != C (stock status/r3) -> stays COVERED-CONTROLS-PENDING.
_glCallList_ListExec: stock-normal 0 solo (39 in original group run); not an equivalent run -> stays pending.
