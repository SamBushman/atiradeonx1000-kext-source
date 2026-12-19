# BindingTable::GetSizeActiveUserUniforms : leaf getter, returns *(this+0x24). BindingTable object = 0x80-byte node whose words are distinct nonzero values; r3 differs per field, so a wrong offset shows (fork F, Dec 18)
type FRBT 0x80
  set 0x24 0x11111111
  set 0x28 0x22222222
  set 0x2c 0x33333333
  set 0x30 0x44444444
  set 0x34 0x55555555
  set 0x38 0x66666666
  set 0x3c 0x77777777
func BindingTable__GetSizeActiveUserUniforms
  arg 0 ptr FRBT
