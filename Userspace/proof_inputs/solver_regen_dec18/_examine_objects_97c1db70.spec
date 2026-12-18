# _examine_objects block 97c1db70: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db70_N0 0x400
type SR__examine_objects_97c1db70_N1 0x400
  ptr 0x10 SR__examine_objects_97c1db70_N0
  set 0x14 0x1
type SR__examine_objects_97c1db70_N2 0x400
func _examine_objects
  arg 0 pick 0x0
  arg 1 ptr SR__examine_objects_97c1db70_N2
  arg 2 pick 0x1
# CALLOUT 0x97c1d158 1 r3+0x4=0x00000000000000000000000000000000000000000000000000000000c0180000   (call #1 to 0x97c1d158 stores these bytes at r3+0x4: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLRET at 0x97c1d9dc returns 0x40009fc8 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0x20001c0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x8 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:*SR__examine_objects_97c1db70_N1,getsectdatafromheader:1:0x20001c0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x8: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
