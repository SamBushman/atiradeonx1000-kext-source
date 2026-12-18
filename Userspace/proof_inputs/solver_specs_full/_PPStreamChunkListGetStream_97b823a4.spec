# _PPStreamChunkListGetStream block 97b823a4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkListGetStream_97b823a4_N0 0x400
type SR__PPStreamChunkListGetStream_97b823a4_N1 0x400
  set 0x2 0xff080000
type SR__PPStreamChunkListGetStream_97b823a4_N2 0x40
  set 0x2 0x82820000
func _PPStreamChunkListGetStream
  arg 0 ptr SR__PPStreamChunkListGetStream_97b823a4_N1
  arg 1 pick 0x80000
  arg 2 ptr SR__PPStreamChunkListGetStream_97b823a4_N2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=20 -0x2f=ff -0x2e=47 -0x2d=fc - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
