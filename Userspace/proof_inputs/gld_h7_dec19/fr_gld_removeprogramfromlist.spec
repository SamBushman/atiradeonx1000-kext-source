# gldRemoveProgramFromList (stock 4b520) directed spec (fork F, Dec 19): ctx+0x1e74 = count, ctx+0x1e7c -> array of entry words {0x1000,0x2000,0x3000}; arg1 is picked from those values plus 0x9999 (not found), so no real pointers are needed. Alternatives: count 3, 1, 0.
type RLA 0x40
  set 0x0 0x1000
  set 0x4 0x2000
  set 0x8 0x3000
type RLC3 0x3000
  set 0x1e74 3
  ptr 0x1e7c RLA
type RLC1 0x3000
  set 0x1e74 1
  ptr 0x1e7c RLA
type RLC0 0x3000
  set 0x1e74 0
  ptr 0x1e7c RLA
func gldRemoveProgramFromList
  arg 0 ptr RLC3
  arg 1 pick 0x1000 0x2000 0x3000 0x9999
func gldRemoveProgramFromList
  arg 0 ptr RLC1
  arg 1 pick 0x1000 0x2000 0x3000 0x9999
func gldRemoveProgramFromList
  arg 0 ptr RLC0
  arg 1 pick 0x1000 0x2000 0x3000 0x9999
