# GLDriver loop leftovers, group RW (full coverage, only the rot partner was weak) — G, Dec 28 22:50, emulator-predicted
8 rows, one 2-row ledger each (target + one partner, partner = next row, run with the target's args), spec auto_gld_loops_v3.spec 9e37a0882d27692520bda87749836e5a (func blocks for each target), blocks_rw.tsv 40213716ca61d43835dbd85b71de7986, head GLDriver 20782dd9, FLOATARGS PROFILE_GRAPH (no ARENA_KB change), >=300 trials, equal-tag repeats. All typed i (exact2 i). Partners are already VERIFIED-DIFFERENTIAL rows (credit only the target).
Emulator (specdev 300 trials): every pair EMU-CREDITABLE, full blocks, 0 diffs, rot DT 300, rot both-normal 300.
| target | partner | ledger md5 | blocks |
| dxt5EncodeAlphaBlock | psnPackedLaneComponent | e724e06eab8e75c1398e52b6a66c1935 | 21/21 |
| gld_roundUpToPowerOfTwo | psnPackedLaneComponent | f2c8d8f5245b803076835249fc2e9f22 | 5/5 |
| psnDecAlphaComponentReadsReg | psnPackedLaneSource | 35a046a5c6052a431640ceb17051eab2 | 9/9 |
| psnDecReadsRegMask | psnPackedLaneSource | 0d9835eb0670e4f123466f17994fca82 | 9/9 |
| ilAllocLowestFreeBit8 | psnPackedLaneComponent | ed0feb3f5062f6a00a3bfdd9856f93f4 | 4/4 |
| BitSet256__findNthSetBit | SelectWord__isSplat | 9395727a6eb4f98ae4650bd6dd229c84 | 10/10 |
| BitSet__findFirstSet | psnPackedLaneComponent | 026677a07da8db696938fd2a1b56b2a5 | 9/9 |
| PackState__reset | psnPackedLaneComponent | ff515995530e27a932aa98747d8d0d00 | 3/3 |
Caveat: the emulator has no harness guard; spec uses `pick`/`ptr` only (no fn/fnd slots), so the native-guard trap of j458 does not apply. Several targets take ints only; a pointer-typed partner arg is the target's arg value (run with target's args).
