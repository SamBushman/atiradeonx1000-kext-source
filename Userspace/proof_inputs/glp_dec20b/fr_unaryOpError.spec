# TParseContext__unaryOpError (stock 97b9aa14, 84 B, one block, tail-calls error 97b9a7c4). Args: this, sourceLoc, str, text. text+4 -> pointer 0xc into a string object whose word -0xc is a length (the stbx writes the terminal byte at ptr+len). Run with FNFUZZ_STUBFN=97b9a7c4=<head error addr>:0 (error is the tail callee; its own evidence is separate). Fork F Dec 20.
type UOE_STR 0x40
  pick 0x0 0 4 8
type UOE_TEXT 0x40
  ptr 0x4 UOE_STR 100 +0xc
type UOE_THIS 0x100
func TParseContext__unaryOpError
  arg 0 ptr UOE_THIS
  arg 1 pick 0 100
  arg 2 pick 0
  arg 3 ptr UOE_TEXT
