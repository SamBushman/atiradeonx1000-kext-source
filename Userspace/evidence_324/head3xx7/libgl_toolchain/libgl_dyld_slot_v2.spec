# libGL dyld-slot spec (fork G, Dec 20): drives __dyld_func_lookup(name, &out) with real dyld names (found) + one missing name (null result path).
# ___initialize_Cplusplus takes no args (fixed PIC string, real dyld lookup): needs only this spec for r3/r4 sanity; its branch coverage depends on dyld finding the name (environment).
type OutBuf 16
type Name0 24
  set 0 0x5f5f6479
  set 4 0x6c645f69
  set 8 0x6d616765
  set 12 0x5f636f75
  set 16 0x6e740000
type Name1 28
  set 0 0x5f5f6479
  set 4 0x6c645f67
  set 8 0x65745f69
  set 12 0x6d616765
  set 16 0x5f686561
  set 20 0x64657200
type Name2 28
  set 0 0x5f5f6479
  set 4 0x6c645f67
  set 8 0x65745f69
  set 12 0x6d616765
  set 16 0x5f6e616d
  set 20 0x65000000
type Name3 52
  set 0 0x5f5f6479
  set 4 0x6c645f6d
  set 8 0x616b655f
  set 12 0x64656c61
  set 16 0x7965645f
  set 20 0x6d6f6475
  set 24 0x6c655f69
  set 28 0x6e697469
  set 32 0x616c697a
  set 36 0x65725f63
  set 40 0x616c6c73
  set 44 0x00000000
type Name4 24
  set 0 0x5f6e6f73
  set 4 0x7563685f
  set 8 0x73796d62
  set 12 0x6f6c5f78
  set 16 0x797a0000
func __dyld_func_lookup
  arg 0 ptr Name0
  arg 1 ptr OutBuf
func __dyld_func_lookup
  arg 0 ptr Name1
  arg 1 ptr OutBuf
func __dyld_func_lookup
  arg 0 ptr Name2
  arg 1 ptr OutBuf
func __dyld_func_lookup
  arg 0 ptr Name3
  arg 1 ptr OutBuf
func __dyld_func_lookup
  arg 0 ptr Name4
  arg 1 ptr OutBuf

# rot-partner support: ___initialize_Cplusplus ignores its args, but in the rot leg the partner (__dyld_func_lookup head) runs with this row's args; valid args keep both sides normal (j178: rotboth 4/100 without this)
func ___initialize_Cplusplus
  arg 0 ptr Name0
  arg 1 ptr OutBuf
func ___initialize_Cplusplus
  arg 0 ptr Name1
  arg 1 ptr OutBuf
func ___initialize_Cplusplus
  arg 0 ptr Name2
  arg 1 ptr OutBuf
func ___initialize_Cplusplus
  arg 0 ptr Name3
  arg 1 ptr OutBuf
func ___initialize_Cplusplus
  arg 0 ptr Name4
  arg 1 ptr OutBuf
