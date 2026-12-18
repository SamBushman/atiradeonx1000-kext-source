# _live_image_destructor block 97c1d58c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__live_image_destructor_97c1d58c_N0 0x40
  set 0x18 0x4040404
  set 0x1c 0x1000101
func _live_image_destructor
  arg 0 ptr SR__live_image_destructor_97c1d58c_N0
# CALLRET at 0x97c1d558 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
