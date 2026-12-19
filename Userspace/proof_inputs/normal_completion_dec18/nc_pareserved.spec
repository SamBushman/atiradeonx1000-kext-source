# PaReservedWord: valid-object-graph normal-completion case (fork F, Dec 18): the global `_cpp` (stock a7b7b014) points at a context node (the code reads +0x2c twice); TParseContext::error (stock 97b9a7c4) and ::recover (97b9a7b8) are forced to return 0 on both sides (FNFUZZ_STUBFN) so the error call is compared and the function returns normally instead of faulting in the real error path
type NCPACTX 0x80
func PaReservedWord
gset SRD_a7b7b014 &NCPACTX
