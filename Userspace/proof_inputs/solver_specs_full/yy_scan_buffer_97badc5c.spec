# yy_scan_buffer block 97badc5c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func yy_scan_buffer
  arg 0 pick 0xd0100044
  arg 1 pick 0x6fefffc0
# CALLRET at 0x97badc50 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97baddd0 __Z13yy_flex_allocj returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
