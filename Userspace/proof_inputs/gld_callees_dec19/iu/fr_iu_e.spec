# insert_unique<string,pair<string,TSymbol>> (stock glprog 97c30be0) e (fork F, Dec 19): root ab, key a: compare equal over min length, length differs (node longer): not less
type AEMAL 0x400
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type IVREP 0x40
  set 0x0 1
  set 0x4 1
  set 0x8 0
  set 0xc 0x61000000
  set 0x10 0x00000000
type IVTXT 0x10
  ptr 0x4 IVREP 100 +0xc
type IRR 0x40
  set 0x0 2
  set 0x4 2
  set 0x8 0
  set 0xc 0x61620000
  set 0x10 0x00000000
type INR 0x20 share
  set 0x0 1
  ptr 0x14 IRR 100 +0xc
type IHDR 0x20 share
  ptr 0x4 INR
  ptr 0x8 INR
  ptr 0xc INR
type IVTREE 0x20
  ptr 0x0 NCPOOL
  ptr 0x4 IHDR
type IVRET 0x20
func std___Rb_tree_std__string_std__pair_std__string_const_TSymbol___std___Select1st_std__pair_std__string_const_TSymbol____std__less_std__string__pool_allocator_std__pair_std__string_const_TSymbol______insert_unique
  arg 0 ptr IVRET
  arg 1 ptr IVTREE
  arg 2 ptr IVTXT
gset SRD_a7b7ba1c &NCTD
