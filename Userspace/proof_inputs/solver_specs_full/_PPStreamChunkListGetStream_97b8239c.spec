# _PPStreamChunkListGetStream block 97b8239c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkListGetStream_97b8239c_N0 0x38
  ptr 0x8 SR__PPStreamChunkListGetStream_97b8239c_N2
type SR__PPStreamChunkListGetStream_97b8239c_N1 0x400
  ptr 0x0 SR__PPStreamChunkListGetStream_97b8239c_N0
type SR__PPStreamChunkListGetStream_97b8239c_N2 0x40
func _PPStreamChunkListGetStream
  arg 0 ptr SR__PPStreamChunkListGetStream_97b8239c_N1
  arg 1 pick 0x1000
  arg 2 ptr SR__PPStreamChunkListGetStream_97b8239c_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=e0 -0x2f=00 -0x2e=00 -0x2d=3c - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
