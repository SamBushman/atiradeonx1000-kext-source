# _live_image_destructor block 97c1d564: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRaf4d1f34_N0 0x40
  set 0x1a 0x101
  set 0x1e 0x1010000
func _live_image_destructor
  arg 0 ptr SRaf4d1f34_N0
# CALLRET at 0x97c1d558 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:0x1   (import callees: force these returns in an interposed (imp) run)
