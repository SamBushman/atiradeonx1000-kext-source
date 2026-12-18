# TIntermediate__addAssign block 97b8d7e0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__addAssign_97b8d7e0_N0 0x40
func TIntermediate__addAssign
  arg 4 ptr SR_TIntermediate__addAssign_97b8d7e0_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x4c=b7 -0x4b=b7 -0x4a=b7 -0x49=b7 -0x48=b7 -0x47=b7 -0x46=b7 -0x45=b7 -0x44=b7 -0x43=b7 -0x42=b7 -0x41=b7 -0x40=b7 -0x3f=b7 -0x3e=b7 -0x3d=b7 -0x3c=b7 -0x3b=b7 -0x3a=b7 -0x39=b7 -0x38=b7 -0x37=b7 -0x36=b7 -0x35=b7 -0x34=b7 -0x33=b7 -0x32=b7 -0x31=b7 -0x30=b7 -0x2f=b7 -0x2e=b7 -0x2d=b7 -0x2c=b7 -0x2b=b7 -0x2a=b7 -0x29=b7 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97b8d674 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b8d7d4 returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# FORCED-ENTRY state (simulated differential): 0 of 2 guards on the way to block 97b8d7e0 are violated by this state; it exercises the function, it does not reach the block
