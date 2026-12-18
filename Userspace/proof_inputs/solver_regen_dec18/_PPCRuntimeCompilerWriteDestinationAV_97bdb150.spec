# _PPCRuntimeCompilerWriteDestinationAV block 97bdb150: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR0cf79b79_N0 0x400
type SR0cf79b79_N1 0x400
func _PPCRuntimeCompilerWriteDestinationAV
  arg 0 ptr SR0cf79b79_N0
  arg 1 pick 0x8004091
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=90 -0x4f=40 -0x4e=00 -0x4d=00 -0x4c=80 -0x4b=80 -0x4a=80 -0x49=80 -0x48=80 -0x47=80 -0x46=80 -0x45=80 -0x44=80 -0x43=80 -0x42=80 -0x41=80 -0x40=00 -0x3f=01 -0x3e=80 -0x3d=00 -0x3c=80 -0x3b=80 -0x3a=80 -0x39=80 -0x38=80 -0x37=80 -0x36=80 -0x35=80 -0x34=80 -0x33=80 -0x32=80 -0x31=80 -0x30=80 -0x2f=80 -0x2e=80 -0x2d=80 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97bd9964 _PPCRuntimeCompilerDirtyRegister returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bda13c _PPCRuntimeCompilerSwizzleRegisterAV returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bd9da8 _PPCRuntimeCompilerSetRegister returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bd93ec _PPCRuntimeCompilerSaveRegisterToMemory returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bd99d4 _PPCRuntimeCompilerDirtyRegistersWithData returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
