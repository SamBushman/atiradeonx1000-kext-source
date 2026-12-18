# _InterpreterRasterOpMachine_LogicOp block 97bd7410: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x40007f6a: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InterpreterRasterOpMachine_LogicOp_97bd7410_N0 0x40
  set 0x2 0xf4880000
func _InterpreterRasterOpMachine_LogicOp
  arg 0 ptr SR__InterpreterRasterOpMachine_LogicOp_97bd7410_N0
# FORCED-ENTRY state (simulated differential): 1 of 5 guards on the way to block 97bd7410 are violated by this state; it exercises the function, it does not reach the block
