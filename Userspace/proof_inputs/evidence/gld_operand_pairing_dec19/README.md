Pairing check for the 5 operand-chain rows (coordinator ruling Dec 19), by H.
Run image of gld_operand_nn: ~/rung3/gld_nne4ec8d07 md5 2f9b2c2f53797f3867244eb3243ccc31 (= head 2f9b2c2f, not a separate build); run ledger head addresses 118db0/118e70/1ab3b4/1ab450/1aad6c/1ab12c are the symbols IRInst__getOperandRecord, IRInst__getOperandSource, Vector__elementRefGrow, Vector__insertAt, Arena__free, Arena__allocZeroed in that image (symbol table check). So the run used the actual head function.
image_stream_diff_fixed 2f9b2c2f -> 1d30c6ac: 4432 SAME, 38 differ (d_nn_1d30c6ac.tsv lists only the differing ones); none of the 6 names is listed => stream-identical on the current head (addresses of the two IRInst__ shift by 0x10 only).
LoopInfo__init: demoted (STUBBED rule, coordinator).
