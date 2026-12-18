# _PPStreamChunkListGetStream block 97b823a4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR778a802b_N0 0x210
  ptr 0x8 SR778a802b_N1
type SR778a802b_N1 0x400
type SR778a802b_N2 0x400
type SR778a802b_N3 0x400
  ptr 0x0 SR778a802b_N0
func _PPStreamChunkListGetStream
  arg 0 ptr SR778a802b_N3
  arg 1 pick 0x40000
  arg 2 ptr SR778a802b_N2
  arg 3 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=80 -0x2f=00 -0x2e=00 -0x2d=21 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b823f4 _PPStreamChunkGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
