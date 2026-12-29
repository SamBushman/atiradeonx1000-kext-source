# GLDriver loop rows: native job set (G, Dec 28 19:15; emulator-predicted only)
Spec: auto_gld_loops_v3.spec md5 9e37a0882d27692520bda87749836e5a (cov_picker.py scalar rows + cov_picker_p.py pointer rows). head GLDriver 20782dd9, graph profile, >=300 trials, equal-tag A/B repeats. Credit only the named rows; run retchk (all listed rows typed i, exact2 i).
* ledger_loops_cred.tsv 744404fc / blocks_loops_cred.tsv f42de047: credit scStoreConstantComponent, SelectWord__isSplat, Mask__countSetBits4, psnPackedLaneComponent, psnPackedLaneSource, gld_classifyTextureVariant (EMU-CREDITABLE at 300 trials). NOT credited from it: gld_bufferEnumToIndex (own 2-row ledger ledger_loops_be.tsv b0e8e4da / blocks 4b9e8df9), psnPackedLaneNegate, SelectWord__writtenLanesCoverRead (ROT-WEAK in this order).
* ledger_loops_D1.tsv 9bf3a9bb / blocks 24ca21e4: credit psnPackedLaneNegate (partner psnPackedLaneSource).
* ledger_loops_D2.tsv a285721f / blocks b403a591: credit SelectWord__writtenLanesCoverRead (partner SelectWord__isSplat).
* ledger_loops_D3.tsv 5a8ac044 (partner test; writtenLanesCoverRead is ROT-WEAK with scStoreConstantComponent: do not run).
