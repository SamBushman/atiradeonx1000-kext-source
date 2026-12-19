# _InitScanner: valid-object-graph normal-completion case (fork F, Dec 18): _InitCPP (stock 97b86060, a native intra-image function that runs the preprocessor init and faults on a random context) is forced to return 1 on both sides (FNFUZZ_STUBFN), so the function takes the success path (block 97b8895c) and fills the 0x34-byte scanner context node passed in arg0
type NCSCAN 0x40
func _InitScanner
  arg 0 ptr NCSCAN
