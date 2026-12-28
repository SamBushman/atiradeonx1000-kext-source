# rev3 (Dec 28 G): adds ATCTX_E (error word 0, n=-1: block 90fd4); rev2 (Dec 28 G): callbacks via fnq (the harness indirect-branch guard ends trials with status 31 at any bctrl to a gs_rec/gs_reca entry); # glprog-independent spec for _glAreTexturesResident_Exec (fork G, Dec 28): typed context (fields at 0x4a10 mode, 0x7574 error, 0x5148 texture table, 0x47ac residency callback, 0x4688 arg, 0x85a8 index byte), 2 texture nodes, name buffers. RUN WITHOUT FNFUZZ_LISTCTX; FNFUZZ_FLOATARGS=1.
type ATNODE1 0x440
  randfill 0 0x440 0x40000000
  u32 0 0 0
  set 4 1
type ATNODE2 0x440
  randfill 0 0x440 0x40000000
  u32 0 0 0
  set 4 2
type ATTAB 0x8100
  u8 0x8024 0 1
  ptr 0x200c ATNODE1
  ptr 0x2010 ATNODE2
type ATNAMES 0x20
  set 0 1
  set 4 2
  set 8 1
  set 12 2
type ATNAMES2 0x20
  set 0 7
  set 4 1
  set 8 7
  set 12 2
type ATOUT 0x100
  randfill 0 0x100 0x40000000
type ATCTX_R 0x8700
  u16 0x4a10 0x8000 0xffff
  pick 0x7574 0 0x502
  ptr 0x5148 ATTAB
  fnq 0x47ac 0 0 1
  u8 0x85a8 0 3
type ATCTX_E 0x8700
  u16 0x4a10 0x8000 0xffff
  set 0x7574 0
  ptr 0x5148 ATTAB
  fnq 0x47ac 0 0 1
  u8 0x85a8 0 3
type ATCTX_A 0x8700
  u16 0x4a10 0x8000 0xffff
  pick 0x7574 0 0x502
  ptr 0x5148 ATTAB
  fnq 0x47ac 0 0 1
  set 0x4688 1
  u8 0x85a8 0 3
type ATCTX_N 0x8700
  u16 0x4a10 0 0x7fff
  pick 0x7574 0 0x502
  ptr 0x5148 ATTAB
  fnq 0x47ac 0 0 1
  u8 0x85a8 0 3
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_R
  arg 1 pick 0xffffffff 0 1 2 4 0x50000000
  arg 2 ptr ATNAMES
  arg 3 ptr ATOUT
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_A
  arg 1 pick 1 2 4 0x50000000
  arg 2 ptr ATNAMES
  arg 3 ptr ATOUT
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_A
  arg 1 pick 1 2
  arg 2 ptr ATNAMES2
  arg 3 ptr ATOUT
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_N
  arg 1 pick 0 1
  arg 2 ptr ATNAMES
  arg 3 ptr ATOUT
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_E
  arg 1 pick 0xffffffff
  arg 2 ptr ATNAMES
  arg 3 ptr ATOUT
func _glAreTexturesResident_Exec
  arg 0 ptr ATCTX_E
  arg 1 pick 0xffffffff
  arg 2 ptr ATNAMES
  arg 3 ptr ATOUT
