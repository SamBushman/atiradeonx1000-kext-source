# yy_scan_buffer block 97badc5c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func yy_scan_buffer
  arg 0 pick 0xc0100020
  arg 1 pick 0x7feffff7
# CALLRET at 0x97badc50 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97baddd0 __Z13yy_flex_allocj returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
