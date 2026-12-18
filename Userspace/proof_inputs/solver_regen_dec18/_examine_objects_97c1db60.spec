# _examine_objects block 97c1db60: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db60_N0 0x400
type SR__examine_objects_97c1db60_N1 0x400
  ptr 0x10 SR__examine_objects_97c1db60_N2
  set 0x14 0x1
type SR__examine_objects_97c1db60_N2 0x8
type SR__examine_objects_97c1db60_N3 0x400
func _examine_objects
  arg 0 pick 0x0
  arg 1 ptr SR__examine_objects_97c1db60_N0
  arg 2 pick 0x0
# CALLOUT 0x97c23ce0 1 r6+0x0=0x4000fe08   (call #1 to 0x97c23ce0 stores these bytes at r6+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLRET at 0x97c1d9dc returns 0x4000bdc8 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0xa01001fc (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da80 returns 0x4000ff68 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x1000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:*SR__examine_objects_97c1db60_N1,getsectdatafromheader:1:0xa01001fc,calloc:1:*SR__examine_objects_97c1db60_N3   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x1000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
