# GLDriver gapped loop rows, batch 1 (G, Dec 28 G5 ~22:40), emulator-predicted
Spec auto_gld_gap2_b1.spec (accumulates all fixes; one spec for the batch; env `FLOATARGS PROFILE_GRAPH`, native FNFUZZ_ARENA_KB=256 REQUIRED: regBinding object is 0x31000 bytes). Each row: 2-row ledger [target, partner gldTextureFormatCodeFromFormatType 43110] + blocks file (H true-extent leaders from blocks_gld_loops.tsv). 
- fpilMapConstantRegister (43112, pip): 12/12, rot DT 300, rot both-normal 300
- regBindingSetFixedRegister (43117): ledger pc changed iiii -> piii (arg0 is dereferenced at +0x30b8c/+0x30b9c; the old `i` made every run fault); 8/8, rot DT 209, both-normal 300
- extvsOperandDataType (43114, ip): 20/20, rot DT 128, both-normal 300
All EMU-CREDITABLE (300 trials, 0 diffs, same-copy DT 0). run.sh = emulator driver (usage in the file).
