# _AddConstantParam block 97c0b63c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR73f23a54_N0 0x400
  set 0xc 0x4110000
type SR73f23a54_N1 0x400
  ptr 0x0 SR73f23a54_N2
type SR73f23a54_N2 0x400
  ptr 0x8 SR73f23a54_N0
type SR73f23a54_N3 0x400
  ptr 0x10 SR73f23a54_N1
func _AddConstantParam
  arg 0 ptr SR73f23a54_N3
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x82008100
  arg 5 pick 0x810000
  arg 6 pick 0x1000000
  arg 7 pick 0x81820000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x28=00 +0x29=00 +0x2a=00 +0x2b=00 +0x2c=00 +0x2d=00 +0x2e=00 +0x2f=00 +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
