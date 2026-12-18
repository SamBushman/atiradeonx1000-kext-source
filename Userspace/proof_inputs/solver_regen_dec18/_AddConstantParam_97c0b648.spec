# _AddConstantParam block 97c0b648: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc00a24ef_N0 0x400
  ptr 0x10 SRc00a24ef_N2
type SRc00a24ef_N1 0x400
  ptr 0x8 SRc00a24ef_N3
type SRc00a24ef_N2 0x400
  ptr 0x0 SRc00a24ef_N1
type SRc00a24ef_N3 0x400
  set 0xc 0x84110000
func _AddConstantParam
  arg 0 ptr SRc00a24ef_N0
  arg 1 pick 0x4
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x80020080
  arg 5 pick 0x4b000000
  arg 6 pick 0x181
  arg 7 pick 0x1000000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x28=00 +0x29=00 +0x2a=00 +0x2b=00 +0x2c=00 +0x2d=00 +0x2e=00 +0x2f=00 +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
