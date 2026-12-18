# _AddConstantParam block 97c0b5dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR844e4f9e_N0 0x38
  set 0xc 0x4110000
type SR844e4f9e_N1 0x400
  ptr 0x0 SR844e4f9e_N2
type SR844e4f9e_N2 0x400
  ptr 0x8 SR844e4f9e_N0
type SR844e4f9e_N3 0x400
  ptr 0x10 SR844e4f9e_N1
func _AddConstantParam
  arg 0 ptr SR844e4f9e_N3
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x81008202
  arg 5 pick 0x20
  arg 6 pick 0x81220100
  arg 7 pick 0x8200
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x28=00 +0x29=00 +0x2a=00 +0x2b=00 +0x2c=00 +0x2d=00 +0x2e=00 +0x2f=00 +0x30=00 +0x31=00 +0x32=00 +0x33=00 +0x34=00 +0x35=00 +0x36=00 +0x37=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c0b660 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=memcmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
