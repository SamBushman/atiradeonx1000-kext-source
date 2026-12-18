# _uw_init_context_1 block 97c1b808: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__uw_init_context_1_97c1b808_N0 0x40
func _uw_init_context_1
  arg 0 ptr SR__uw_init_context_1_97c1b808_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x410=00 -0x40f=00 -0x40e=00 -0x40d=00 +0x8=00 +0x9=00 +0xa=00 +0xb=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c1b7d8 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c1b3e4 _uw_frame_state_for returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
