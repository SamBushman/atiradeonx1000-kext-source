# _PPStreamChunkListGetStream block 97b823c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkListGetStream_97b823c0_N0 0xd4
  ptr 0x0 SR__PPStreamChunkListGetStream_97b823c0_N1
type SR__PPStreamChunkListGetStream_97b823c0_N1 0x10
  ptr 0x8 SR__PPStreamChunkListGetStream_97b823c0_N3
type SR__PPStreamChunkListGetStream_97b823c0_N2 0x400
type SR__PPStreamChunkListGetStream_97b823c0_N3 0x40
func _PPStreamChunkListGetStream
  arg 0 ptr SR__PPStreamChunkListGetStream_97b823c0_N0
  arg 1 pick 0x4000
  arg 2 ptr SR__PPStreamChunkListGetStream_97b823c0_N2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=80 -0x2f=00 -0x2e=00 -0x2d=01 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
