# _PPStreamChunkListGetStream block 97b82388: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR15452a1d_N0 0xc
  ptr 0x0 SR15452a1d_N2
type SR15452a1d_N1 0x400
type SR15452a1d_N2 0x400
  ptr 0x8 SR15452a1d_N1
func _PPStreamChunkListGetStream
  arg 0 ptr SR15452a1d_N0
  arg 1 pick 0x1
  arg 2 ptr SR15452a1d_N0
  arg 3 pick 0x0
# CALLOUT 0x97b823f4 3 r6+0x0=0x04010002   (call #3 to 0x97b823f4 stores these bytes at r6+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
