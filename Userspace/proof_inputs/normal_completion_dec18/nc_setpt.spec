# ParseSymbol::SetParseTreeType: valid-object-graph normal-completion case (fork F, Dec 18): this = 0x80-byte symbol node, arg1 = a TType node whose vtable (+0) has a callback at +0x38 (virtual method) answering 1 (so block 97bba894 reads the hword at 6(type)); the tail call ParseSymbol::ResolveOpenGLType (stock 97bba5a8, a large function that makes more virtual calls on the type) is forced to return 0 on both sides (FNFUZZ_STUBFN), so only SetParseTreeType's own two blocks are compared
type NCTTVT 0x80
  fnq 0x38 0 1
type NCTT 0x20
  ptr 0x0 NCTTVT
type NCSYM 0x80
func ParseSymbol__SetParseTreeType
  arg 0 ptr NCSYM
  arg 1 ptr NCTT
