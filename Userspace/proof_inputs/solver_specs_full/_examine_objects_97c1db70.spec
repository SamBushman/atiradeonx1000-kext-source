# _examine_objects block 97c1db70: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db70_N0 0x8
type SR__examine_objects_97c1db70_N1 0x40
  set 0x0 0x4000
func _examine_objects
  arg 1 ptr SR__examine_objects_97c1db70_N1
  arg 2 pick 0x200000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x5c=00 -0x5b=00 -0x5a=00 -0x59=00 -0x58=00 -0x57=00 -0x56=00 -0x55=00 -0x50=00 -0x4f=00 -0x4e=00 -0x4d=00 -0x40=08 -0x3f=10 -0x3e=0b -0x3d=02 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c1d9dc returns 0x400000c8 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0x38004001 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x4 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:0x400000c8,getsectdatafromheader:1:0x38004001   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x4: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
