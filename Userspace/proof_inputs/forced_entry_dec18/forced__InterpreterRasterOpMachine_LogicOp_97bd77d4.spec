# _InterpreterRasterOpMachine_LogicOp block 97bd77d4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InterpreterRasterOpMachine_LogicOp_97bd77d4_N0 0x400
  set 0x0 0x84848484
  set 0x4 0x84848484
  set 0x8 0x84848484
  set 0xc 0x84848484
type SR__InterpreterRasterOpMachine_LogicOp_97bd77d4_N1 0x40
  set 0x0 0x3ffff858
func _InterpreterRasterOpMachine_LogicOp
  arg 0 ptr SR__InterpreterRasterOpMachine_LogicOp_97bd77d4_N1
  arg 1 ptr SR__InterpreterRasterOpMachine_LogicOp_97bd77d4_N0
  arg 2 ptr SR__InterpreterRasterOpMachine_LogicOp_97bd77d4_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x2c=84 -0x2b=84 -0x2a=84 -0x29=84 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# FORCED-ENTRY state (simulated differential): 1 of 5 guards on the way to block 97bd77d4 are violated by this state; it exercises the function, it does not reach the block
