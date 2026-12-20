# gldResetProgramEntryDefaults (stock 4aa90) directed spec (fork F, Dec 19): byte ctx+0x13b2 = unit count (loop writes entry words 0x22+i, 1+i), entry = 0x400 zero node. Alternatives: count 0 (loop skipped), 1, 3.
type RDE 0x400
type RDC0 0x3000
  set 0x13b0 0x00000000
type RDC1 0x3000
  set 0x13b0 0x00000100
type RDC3 0x3000
  set 0x13b0 0x00000300
func gldResetProgramEntryDefaults
  arg 0 ptr RDC0
  arg 1 ptr RDE
func gldResetProgramEntryDefaults
  arg 0 ptr RDC1
  arg 1 ptr RDE
func gldResetProgramEntryDefaults
  arg 0 ptr RDC3
  arg 1 ptr RDE
