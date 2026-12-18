# check_exception_spec block 97c1990c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_check_exception_spec_97c1990c_N0 0x40
  set 0xc 0x1010101
func check_exception_spec
  arg 0 ptr SR_check_exception_spec_97c1990c_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=01 -0x1f=01 -0x1e=01 -0x1d=01 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
