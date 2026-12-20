# _glColor3d_CompExec (stock 0x5a820, head 0x64600, sig iddd -> v; the three double args are fp-register args, supplied by FNFUZZ_FLOATARGS, not by the spec): true blocks 5a7e4 5a810 5a820 5a850. The unhit 5a810 is the bctr arm of the tail 5a7e4: ctx+0x4df8 byte != 0 -> bctr to *(ctx+0x4de0) with r4 = ctx+0x2a0. Here ctx+0x4df8 is ALWAYS 1 (set 0x01000000: lbz reads the big-endian high byte) and ctx+0x4de0 is an fnq slot (a callable that returns 0, harmless), so every trial runs the bctr arm; a second alt keeps the byte 0 so the beqlr arm 5a7e4->return is hit too. ctx fields as the vcompexec ctx (fnrecw slots 0x4884/0x28 + 0x4858/0x485c). Fork F Dec 20.
type C3_CTX1 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  fnq 0x4de0 11 0
  set 0x4df8 0x01000000
type C3_CTX0 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  fnq 0x4de0 11 0
  set 0x4df8 0
func _glColor3d_CompExec
  arg 0 ptr C3_CTX1
func _glColor3d_CompExec
  arg 0 ptr C3_CTX0
