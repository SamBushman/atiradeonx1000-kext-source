# _live_image_destructor block 97c1d58c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc4c1f6ed_N0 0x400
  set 0x0 0x80808080
  set 0x4 0x80808080
type SRc4c1f6ed_N1 0x400
  set 0x18 0x80808080
  set 0x1c 0x1010101
func _live_image_destructor
  arg 0 ptr SRc4c1f6ed_N1
# CALLRET at 0x97c1d558 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:*SRc4c1f6ed_N0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1c748 ___deregister_frame_info_bases returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
