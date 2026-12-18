# _examine_objects block 97c1db94: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__examine_objects_97c1db94_N0 0x400
  set 0x8 0xa0000040
type SR__examine_objects_97c1db94_N1 0x400
  ptr 0x10 SR__examine_objects_97c1db94_N0
  set 0x14 0x1
# UNALIGNED-BASE 0x4000ffe3: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__examine_objects_97c1db94_N2 0x400
func _examine_objects
  arg 0 pick 0x0
  arg 1 ptr SR__examine_objects_97c1db94_N2
  arg 2 pick 0x1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x5c=00 -0x5b=00 -0x5a=00 -0x59=00 -0x58=00 -0x57=00 -0x56=00 -0x55=00 -0x50=00 -0x4f=00 -0x4e=00 -0x4d=00 -0x40=bf -0x3f=80 -0x3e=00 -0x3d=80 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c1d9dc returns 0x40009f80 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1da1c returns 0xf0000940 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1dad4 returns 0x40 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_and_lock_processwide_ptr:1:*SR__examine_objects_97c1db94_N1,getsectdatafromheader:1:0xf0000940   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c1d158 _search_object returns 0x40: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c1c884 _base_from_object returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c1c498 _read_encoded_value_with_base returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
