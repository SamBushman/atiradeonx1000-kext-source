# BindingTable::InsertAttribRequestBinding (stock 97bb08fc) valid-input spec (fork F, Dec 19, h4P2): table {+0 hash size 1, +4 request list tail node (50%), +8 bucket array with chain {a,bc}}; arg1 = Binding {+8 name, +0xc, +0x10, +0x14 location}: QA/QBC found (location copied), QZ not found (append arms), NULL early arm. Layout: see README.md.
type R_bc 0x38
  str 0x8 bc
  set 0xc 197
  set 0x10 2
  u32 0x14 0 5
type R_a 0x38
  str 0x8 a
  set 0xc 97
  set 0x10 1
  u32 0x14 0 5
  ptr 0x4 R_bc 60
type RB 0x10
  ptr 0x0 R_a 85
type RTAIL 0x38
type RBT 0x60
  set 0x0 1
  ptr 0x4 RTAIL 50
  ptr 0x8 RB
type QA 0x38
  str 0x8 a
  set 0xc 97
  set 0x10 1
  u32 0x14 0 5
type QBC 0x38
  str 0x8 bc
  set 0xc 197
  set 0x10 2
  u32 0x14 0 5
type QZ 0x38
  str 0x8 zz
  set 0xc 244
  set 0x10 2
  u32 0x14 0 5
func BindingTable__InsertAttribRequestBinding
  arg 0 ptr RBT
  arg 1 ptr QA
func BindingTable__InsertAttribRequestBinding
  arg 0 ptr RBT
  arg 1 ptr QBC
func BindingTable__InsertAttribRequestBinding
  arg 0 ptr RBT
  arg 1 ptr QZ
func BindingTable__InsertAttribRequestBinding
  arg 0 ptr RBT
  arg 1 null
