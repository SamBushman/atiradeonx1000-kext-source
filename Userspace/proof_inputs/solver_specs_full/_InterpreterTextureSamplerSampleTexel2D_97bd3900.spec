# _InterpreterTextureSamplerSampleTexel2D block 97bd3900: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InterpreterTextureSamplerSampleTexel2D_97bd3900_N0 0x400
  set 0x0 0x40000059
  ptr 0x8 SR__InterpreterTextureSamplerSampleTexel2D_97bd3900_N0
  set 0x6c 0x27
# UNALIGNED-BASE 0x40006f36: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InterpreterTextureSamplerSampleTexel2D_97bd3900_N1 0x40
  set 0x2 0xffe80000
func _InterpreterTextureSamplerSampleTexel2D
  arg 0 ptr SR__InterpreterTextureSamplerSampleTexel2D_97bd3900_N1
  arg 1 pick 0x39bc0008
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x40=00 -0x3f=00 -0x3e=00 -0x3d=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
