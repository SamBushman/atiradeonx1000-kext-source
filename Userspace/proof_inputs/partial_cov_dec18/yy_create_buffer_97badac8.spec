# yy_create_buffer block 97badac8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_yy_create_buffer_97badac8_N0 0x400
func yy_create_buffer
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97bada78 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bada98 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97baddd0 __Z13yy_flex_allocj returns *SR_yy_create_buffer_97badac8_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97baddd0 __Z13yy_flex_allocj returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97badb5c __Z14yy_init_bufferP15yy_buffer_stateP7__sFILE returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
