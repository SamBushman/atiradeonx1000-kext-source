# TParseContext::samplerErrorCheck: normal-completion spec reaching 97b9bc00/08/14/1c (fork F, Dec 18): type->basic == 0xe (struct); type->+0x14 = a member type whose virtual +0x20 (getBasicType) returns 5 (sampler range 5..12), so the helper 97b9bde8 returns 1 and the function reports the error through the REAL TParseContext::error (valid info sink as in cu_error_a)
type FRSVT 0x100
  fnq 0x20 0 0x5
type FRSMEM 0x40
  ptr 0x0 FRSVT
  set 0x8 0x0
type FRSTY 0x40
  set 0x0 0xe
  ptr 0x14 FRSMEM
type FRSREP 0x400
  set 0x4 0x3f0
type FRSSINK 0x10
  ptr 0x0 FRSREP 100 +0xc
  set 0x4 0x4
type FRSCTX 0x40
  ptr 0x8 FRSSINK
type FRSMAL 0x400
func TParseContext__samplerErrorCheck
  arg 0 ptr FRSCTX
  arg 1 pick 0x50000
  arg 2 ptr FRSTY
  arg 3 str "sampler"
