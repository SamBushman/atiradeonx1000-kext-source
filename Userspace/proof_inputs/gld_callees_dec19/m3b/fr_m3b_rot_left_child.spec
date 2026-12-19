# std___Rb_tree_rotate_left (stock 97c314f8) mech3 valid-graph spec rot_left_child (fork F, Dec 19, gen_m3b.py): x is its parent's left child, inner non-NULL
type RBIN 0x20
type RBY 0x20
  ptr 0x8 RBIN
type RBPAR 0x20
  ptr 0x8 RBX
type RBX 0x20 share
  ptr 0xc RBY
  ptr 0x4 RBPAR
type RBROOT 0x10
  ptr 0x0 RBROOT2
type RBROOT2 0x10
func std___Rb_tree_rotate_left
  arg 0 ptr RBX
  arg 1 ptr RBROOT
