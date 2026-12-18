# TPPStreamCompiler__generateAddressLoad block 97bc8ad0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR0b928654_N0 0x400
type SR0b928654_N1 0x400
  set 0x8 0x1010101
func TPPStreamCompiler__generateAddressLoad
  arg 0 ptr SR0b928654_N0
  arg 1 ptr SR0b928654_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x70=00 -0x6f=00 -0x6e=00 -0x6d=00 -0x68=00 -0x67=00 -0x66=00 -0x65=00 -0x30=00 -0x2f=00 -0x2e=00 -0x2d=00 -0x2c=00 -0x2b=00 -0x2a=00 -0x29=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97bc8b48 __ZN17TPPStreamCompiler21getOperandAsSourceVarEP12ParseOperand returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
