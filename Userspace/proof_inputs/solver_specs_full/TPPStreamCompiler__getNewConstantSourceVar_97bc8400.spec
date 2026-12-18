# TPPStreamCompiler__getNewConstantSourceVar block 97bc8400: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N0 0x8
  set 0x0 0x40404
  set 0x4 0x4000000
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N1 0x10
  set 0x3 0x4000000
  set 0x7 0x404
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N2 0xa0
  set 0x0 0x404
  ptr 0x68 SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N3
  ptr 0x70 SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N4
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N3 0x218
  set 0x24 0x2
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N4 0x40
  set 0x10 0x4040404
  ptr 0x2c SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N0
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N1
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N2
  arg 3 pick 0x1
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
