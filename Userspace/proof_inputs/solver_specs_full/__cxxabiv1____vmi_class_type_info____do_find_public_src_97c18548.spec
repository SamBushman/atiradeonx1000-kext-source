# __cxxabiv1____vmi_class_type_info____do_find_public_src block 97c18548: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___cxxabiv1____vmi_class_type_info____do__97c18548_N0 0x1c
  set 0xc 0x20000102
type SR___cxxabiv1____vmi_class_type_info____do__97c18548_N1 0x40
  ptr 0x0 SR___cxxabiv1____vmi_class_type_info____do__97c18548_N0
  set 0x4 0x80808080
func __cxxabiv1____vmi_class_type_info____do_find_public_src
  arg 0 ptr SR___cxxabiv1____vmi_class_type_info____do__97c18548_N0
  arg 2 pick 0x2
# CALLRET at 0x97c18538 returns 0x4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
