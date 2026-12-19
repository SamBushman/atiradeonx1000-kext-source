#!/bin/sh
# one graph spec per extraOperandCount N (0..40): TPPStreamCompiler::IndirectAddressHandler(this, ParseOperand **op1, ParseOperand **opsN, int N)
# all operand nodes are zero objects (+0xc == 0), so the callee only walks the array; what differs between stock (stwux alloca) and the fixed-frame emulation
# is whether the copied operand pointers survive the callee frame (N >= 21 overlaps back chain/CR/LR, N >= 25 lies below SP) -> arena digest of the written-back array
mkdir -p specs
n=0
while [ $n -le 40 ]; do
cat > specs/indaddr_$n.spec <<EOS
type OPND 0x20
type ONE 0x10
  ptr 0x00 OPND
type HOLD 0x10
  parr 0x00 OPND 0x04 $n $n
type THIS 0x100
func __ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandS2_i
  arg 0 ptr THIS
  arg 1 ptr ONE
  arg 5 ptr HOLD
  arg 2 rel 5 deref 0
  arg 3 int $n $n
EOS
n=$((n+1)); done
ls specs | wc -l
