# _PPCRuntimeCompilerWriteDestinationAV block 97bdaf9c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x4000d1ca: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__PPCRuntimeCompilerWriteDestinationAV_97bdaf9c_N0 0x40
func _PPCRuntimeCompilerWriteDestinationAV
  arg 0 ptr SR__PPCRuntimeCompilerWriteDestinationAV_97bdaf9c_N0
  arg 1 pick 0x8040004
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=80 -0x4f=08 -0x4e=00 -0x4d=00 -0x34=0f - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
