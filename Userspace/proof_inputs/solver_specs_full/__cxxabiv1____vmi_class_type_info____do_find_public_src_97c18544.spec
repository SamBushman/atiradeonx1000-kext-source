# __cxxabiv1____vmi_class_type_info____do_find_public_src block 97c18544: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR3383b773_N0 0x84
  ptr 0x0 SR3383b773_N0
  fnq 0x20 0 0x8
type SR3383b773_N1 0x40
  set 0xc 0x8000000a
func __cxxabiv1____vmi_class_type_info____do_find_public_src
  arg 0 ptr SR3383b773_N1
  arg 2 pick 0x1000
# CALLRET at 0x97c18538 returns 0x8 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x8: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
