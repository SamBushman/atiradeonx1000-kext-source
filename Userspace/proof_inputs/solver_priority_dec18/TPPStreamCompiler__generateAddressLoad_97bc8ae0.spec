# TPPStreamCompiler__generateAddressLoad block 97bc8ae0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1289b715_N0 0x400
  set 0x70 0x80808080
  set 0x90 0x80808080
type SR1289b715_N1 0x40
  set 0x8 0x1000101
func TPPStreamCompiler__generateAddressLoad
  arg 0 ptr SR1289b715_N0
  arg 1 ptr SR1289b715_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x70=80 -0x6f=80 -0x6e=80 -0x6d=80 -0x68=80 -0x67=80 -0x66=80 -0x65=80 -0x30=80 -0x2f=80 -0x2e=80 -0x2d=80 -0x2c=80 -0x2b=80 -0x2a=80 -0x29=80 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97bc8b48 __ZN17TPPStreamCompiler21getOperandAsSourceVarEP12ParseOperand returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
