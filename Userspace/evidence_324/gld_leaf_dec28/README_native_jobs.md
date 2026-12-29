# GLDriver non-frag leaf rows: native job set (G, Dec 28; emulator-predicted only)
Spec for all four ledgers: auto_gld_leaf.spec (e886dfc6c73260284a58d8fe1fa02195), head GLDriver 20782dd9, graph profile, >=300 trials, A/B equal-tag repeats. Credit only the row named per ledger; the partner row is not credited.
* ledger_gld_leaf_A.tsv (0a1ad98a) + blocks_gld_leaf_A.tsv (1a282cd4): credit gld_convertDestOperand, gldColorBitsToFormatMask, Compare__descendingByField140, recordSetSourceSelect, ExprRecordTable__hashByExpr, KhanPs__vslot66_callHelper189788 (emulator 300 trials: EMU-CREDITABLE, rot both-normal 300 each). Not credited from A: gldDepthBitsToFormatMask, recordSetWriteMask, gldFormatAlphaBits (ROT-WEAK in this order).
* ledger_gld_leaf_B1.tsv (024a0823) + blocks (c4eaea64): credit gldDepthBitsToFormatMask (partner gldColorBitsToFormatMask), 16/16 blocks.
* ledger_gld_leaf_B2.tsv (90e55192) + blocks (9e07a210): credit recordSetWriteMask (partner gldDepthBitsToFormatMask).
* ledger_gld_leaf_B3.tsv (4f675877) + blocks (dee2d78d): credit gldFormatAlphaBits (partner gldDepthBitsToFormatMask).
Return types in the ledgers: i for the i rows, v for recordSetWriteMask/recordSetSourceSelect/gld_convertDestOperand (check retchk against exact2 before launch). The 12 `_frag_` rows are NOT in these ledgers (FRAGMENT-OF-PARENT).
