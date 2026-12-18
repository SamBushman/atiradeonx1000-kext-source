# _uw_init_context_1 block 97c1b808: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5853a662_N0 0x400
func _uw_init_context_1
  arg 0 ptr SR5853a662_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
# STACK-BYTES-NOT-NEEDED: the replayed path hits in the emulator under 8 stack fills (00/5a/a5/ff and 4 random); the solver-listed below-SP bytes do not matter on this path
# CALLRET at 0x97c1b7d8 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c1b3e4 _uw_frame_state_for returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c1b618 _uw_update_context_1 returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
