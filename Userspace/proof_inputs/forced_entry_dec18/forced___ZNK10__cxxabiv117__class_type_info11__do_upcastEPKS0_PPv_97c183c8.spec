# __ZNK10__cxxabiv117__class_type_info11__do_upcastEPKS0_PPv block 97c183c8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNK10__cxxabiv117__class_type_info11___97c183c8_N0 0x400
  set 0x0 0x88888888
  set 0x20 0x88888888
# UNALIGNED-BASE 0x4000ff4e: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR___ZNK10__cxxabiv117__class_type_info11___97c183c8_N1 0x40
  set 0x2 0x80000
func __ZNK10__cxxabiv117__class_type_info11__do_upcastEPKS0_PPv
  arg 0 ptr SR___ZNK10__cxxabiv117__class_type_info11___97c183c8_N1
  arg 2 ptr SR___ZNK10__cxxabiv117__class_type_info11___97c183c8_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x1c=88 -0x1b=88 -0x1a=88 -0x19=88 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# FORCED-ENTRY state (simulated differential): 1 of 1 guards on the way to block 97c183c8 are violated by this state; it exercises the function, it does not reach the block
