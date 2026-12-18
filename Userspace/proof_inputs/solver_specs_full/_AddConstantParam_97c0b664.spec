# _AddConstantParam block 97c0b664: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__AddConstantParam_97c0b664_N0 0x60
  ptr 0x10 SR__AddConstantParam_97c0b664_N2
type SR__AddConstantParam_97c0b664_N1 0x400
  set 0x8 0x3ffffff6
type SR__AddConstantParam_97c0b664_N2 0x40
  ptr 0x0 SR__AddConstantParam_97c0b664_N1
func _AddConstantParam
  arg 0 ptr SR__AddConstantParam_97c0b664_N0
  arg 2 pick 0x1
  arg 4 pick 0x8008a000
  arg 5 pick 0x80000000
  arg 6 pick 0x88100000
  arg 7 pick 0x808000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x28=00 +0x29=00 +0x2a=00 +0x2b=00 +0x2c=00 +0x2d=00 +0x2e=00 +0x2f=00 +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
