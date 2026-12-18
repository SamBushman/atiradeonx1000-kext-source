# _examine_objects block 97c1db60: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db60_N0 0x40
func _examine_objects
  arg 1 ptr SR__examine_objects_97c1db60_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x40=20 -0x3f=a0 -0x3e=02 -0x3d=40 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c1d9dc returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0x3f842021 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da80 returns 0x4000fb96 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:0x40000000,getsectdatafromheader:1:0x3f842021,calloc:1:0x4000fb96   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x2: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
