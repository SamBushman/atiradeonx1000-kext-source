# TPPStreamCompiler__generateAddressLoad block 97bc8ad0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR0b928654_N0 0x400
type SR0b928654_N1 0x400
  set 0x8 0x1010101
func TPPStreamCompiler__generateAddressLoad
  arg 0 ptr SR0b928654_N0
  arg 1 ptr SR0b928654_N1
# CALLOUT 0x97c21c80 1 r4+0x0=0x000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000   (call #1 to 0x97c21c80 stores these bytes at r4+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# INTERNAL-CALLEE 0x97bc8b48 __ZN17TPPStreamCompiler21getOperandAsSourceVarEP12ParseOperand returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
