# _AddConstantParam block 97c0b63c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__AddConstantParam_97c0b63c_N0 0x20
  ptr 0x8 SR__AddConstantParam_97c0b63c_N1
type SR__AddConstantParam_97c0b63c_N1 0x400
  set 0xc 0x4110000
  ptr 0x118 SR__AddConstantParam_97c0b63c_N0
type SR__AddConstantParam_97c0b63c_N2 0x40
  set 0xe 0x4000
  set 0x12 0x13c0000
func _AddConstantParam
  arg 0 ptr SR__AddConstantParam_97c0b63c_N2
  arg 2 pick 0x1
  arg 4 pick 0x80808000
  arg 5 pick 0x80028001
  arg 6 pick 0x21000080
  arg 7 pick 0x2000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x28=00 +0x29=00 +0x2a=00 +0x2b=00 +0x2c=00 +0x2d=00 +0x2e=00 +0x2f=00 +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
