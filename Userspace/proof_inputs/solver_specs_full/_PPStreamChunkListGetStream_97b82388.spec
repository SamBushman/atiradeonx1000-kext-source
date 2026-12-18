# _PPStreamChunkListGetStream block 97b82388: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkListGetStream_97b82388_N0 0x8
  ptr 0x0 SR__PPStreamChunkListGetStream_97b82388_N2
  set 0x4 0x80000000
type SR__PPStreamChunkListGetStream_97b82388_N1 0x203
  set 0x3 0x80000000
type SR__PPStreamChunkListGetStream_97b82388_N2 0x400
  ptr 0x8 SR__PPStreamChunkListGetStream_97b82388_N3
type SR__PPStreamChunkListGetStream_97b82388_N3 0x40
func _PPStreamChunkListGetStream
  arg 0 ptr SR__PPStreamChunkListGetStream_97b82388_N0
  arg 1 pick 0x40
  arg 2 ptr SR__PPStreamChunkListGetStream_97b82388_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=08 -0x2f=10 -0x2e=04 -0x2d=10 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
