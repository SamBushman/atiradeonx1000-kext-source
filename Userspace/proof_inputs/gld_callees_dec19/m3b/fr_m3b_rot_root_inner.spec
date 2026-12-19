# std___Rb_tree_rotate_left (stock 97c314f8) mech3 valid-graph spec rot_root_inner (fork F, Dec 19, gen_m3b.py): x == *root, y->left non-NULL (inner subtree reparented)
type RBIN 0x20
type RBY 0x20
  ptr 0x8 RBIN
type RBPAR 0x20
type RBX 0x20 share
  ptr 0xc RBY
type RBROOT 0x10
  ptr 0x0 RBX
func std___Rb_tree_rotate_left
  arg 0 ptr RBX
  arg 1 ptr RBROOT
