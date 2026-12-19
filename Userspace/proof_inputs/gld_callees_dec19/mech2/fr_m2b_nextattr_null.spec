# BindingTable__NextAttribRequestBinding (stock 97bb09f0) mech2 path spec nextattr_null (fork F, Dec 19, gen_m2b.py): binding == NULL: returns this+4 (97bb0a00)
type M2BT 0x40
  set 0x4 0x1234
func BindingTable__NextAttribRequestBinding
  arg 0 ptr M2BT
  arg 1 null
