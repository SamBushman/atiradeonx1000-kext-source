# retype38 (37 retype216 rows + _glCopyPixels_ListExec), G5 Dec 28 23:26 (G)
First-pass auto specs (internal159_dec28/gen_auto.py linear scan) + true-extent blocks (gle_leaf7_dec28/mk_blocks_gle.py), 100 emulator trials, env FLOATARGS PROFILE_GRAPH ARENA_KB=256 (emu_table_r38a.tsv).
RESULT: 0 of 38 EMU-CREDITABLE (13 COVERAGE-GAP, 16 LOW-INFORMATIVE, 6 UNSUPPORTED, 2 DIFF, 1 ROT-WEAK). NOT HANDED TO H. These rows call other functions and need ctx/graph structure the linear scan does not derive (auto_r38.spec / ledger_r38_gen.tsv / blocks_r38.tsv are a starting point only).
Closest: _gleDrawArraysSyncState 36/42, _gleDrawPixelsRestoreState 21/26, _gleResetLevels 59/89, _LFSStreamChunkListRemoveChunk 6/8, _gleSynchronizePluginTextureLevels 10/15, _checkFastPath 3/8.
