# LOWMEM re-measure of the retype38 per-row specs (G, Dec 29)
Emulator (never credit). specdev.py --env 'FLOATARGS PROFILE_GRAPH ARENA_KB=256 LOWMEM' --trials 100 on retype38_dec28/per_row specs.
Columns: row, verdict, trials, informative, diffs, same_dt, rot_dt, rot_both_normal, blocks_hit, blocks_total.
Only _LFSStreamChunkListRemoveChunk reaches 100% true-extent (8/8) and it is already native-credited (e6d265560). No row is an emulator-100% candidate for a new native batch.
_glePPLogParameters: one trial hangs the emulator (killed after 25 min, row pending). _gleTextureLevelBytes has no ledger row (skipped); _PPEmulatorProgramSetupHandlesFromPPStream: spec UNSUPPORTED.
