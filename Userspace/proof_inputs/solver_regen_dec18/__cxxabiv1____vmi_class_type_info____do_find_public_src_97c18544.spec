# __cxxabiv1____vmi_class_type_info____do_find_public_src block 97c18544: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR3383b773_N0 0x4c
  ptr 0x0 SR3383b773_N0
  fnq 0x20 0 0x4
type SR3383b773_N1 0x400
  ptr 0x0 SR3383b773_N0
  set 0x4 0x80808002
  set 0xc 0x80000000
func __cxxabiv1____vmi_class_type_info____do_find_public_src
  arg 0 ptr SR3383b773_N1
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x200
# CALLRET at 0x97c18538 returns 0x4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
