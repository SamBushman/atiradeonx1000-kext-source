# _examine_objects block 97c1db40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db40_N0 0xcc
type SR__examine_objects_97c1db40_N1 0x400
  ptr 0x10 SR__examine_objects_97c1db40_N0
  set 0x14 0x1
func _examine_objects
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 pick 0x1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x40=01 -0x3f=01 -0x3e=01 -0x3d=01 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c1d9dc returns 0x4000ffcc (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:*SR__examine_objects_97c1db40_N1,getsectdatafromheader:1:0x1   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
