# frame-address pointer-argument audit (fork G, Dec 19) - Tools/userspace/frame_arg_audit.py
Stock vs headf360 images, all six binaries, every function present in both images. Pointer args r3..r10 that are `addi rX,r1,imm` (with mr/addi propagation up to the next call).
Objects = stock/head memset frame regions. Reports: *.strong.tsv (index-aligned embedded-field address vs head), *.bag.tsv (alignment-free multiset: stock embedded-field args missing in head), *.weak.tsv (pair-distance changes).
Real hits: (1) GLEngine _LFSParserParseOperation: sources start at op+0x14 in stock, op+0x10 in head (struct pad word misplaced); (2) GLDriver fragmentTranslateDsl srcToken/srcSwizzle (#371, fix branch fix-371-dsl-src1-slot).
fragmentInstructionToIL strong rows are call-order artefacts (the multiset check shows no missing field). Weak rows triaged: separate correctly-sized scratch locals (io_connect out counts, ffvp select arrays, ilMark/Remap extra words, psn* already handled #323 comment).
