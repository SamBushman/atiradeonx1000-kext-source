# _PPStreamChunkListGetStream block 97b823c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR42d126b0_N0 0x14
  ptr 0x8 SR42d126b0_N3
type SR42d126b0_N1 0x74
  ptr 0x0 SR42d126b0_N0
type SR42d126b0_N2 0x400
  set 0x0 0xa0a0a0a
type SR42d126b0_N3 0x400
func _PPStreamChunkListGetStream
  arg 0 ptr SR42d126b0_N1
  arg 1 pick 0x80000000
  arg 2 ptr SR42d126b0_N2
  arg 3 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=40 -0x2f=08 -0x2e=00 -0x2d=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
