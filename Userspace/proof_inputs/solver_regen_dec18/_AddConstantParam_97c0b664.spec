# _AddConstantParam block 97c0b664: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRfb8a0a46_N0 0x400
  set 0xc 0x4110000
type SRfb8a0a46_N1 0x400
  ptr 0x0 SRfb8a0a46_N2
type SRfb8a0a46_N2 0x400
  ptr 0x8 SRfb8a0a46_N0
type SRfb8a0a46_N3 0x400
  ptr 0x10 SRfb8a0a46_N1
func _AddConstantParam
  arg 0 ptr SRfb8a0a46_N3
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x82000002
  arg 5 pick 0x12
  arg 6 pick 0x1
  arg 7 pick 0x820082
# CALLOUT 0x97c1e7e0 1 r3+0x78=0x0000000000000000   (call #1 to 0x97c1e7e0 stores these bytes at r3+0x78: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
