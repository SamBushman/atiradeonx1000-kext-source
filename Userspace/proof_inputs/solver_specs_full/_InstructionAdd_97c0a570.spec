# _InstructionAdd block 97c0a570: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InstructionAdd_97c0a570_N0 0x400
  set 0x0 0x80808080
type SR__InstructionAdd_97c0a570_N1 0x10
  set 0xc 0xfe40807b
# UNALIGNED-BASE 0x400007e3: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InstructionAdd_97c0a570_N2 0x40
  set 0x1 0x35aae80
  set 0x5 0x803e0080
  set 0x9 0x80808080
func _InstructionAdd
  arg 0 ptr SR__InstructionAdd_97c0a570_N0
  arg 1 ptr SR__InstructionAdd_97c0a570_N2
  arg 2 ptr SR__InstructionAdd_97c0a570_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x70=80 -0x6f=80 -0x6e=80 -0x6d=80 -0x6c=80 -0x6b=80 -0x6a=80 -0x69=80 -0x58=01 -0x57=10 -0x56=00 -0x55=00 -0x54=10 -0x53=00 -0x52=00 -0x51=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c0a0ec returns 0xcba30cc4 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1ec returns 0x21000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1f8 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a40c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a4b0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a564 returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=realloc:1:0xcba30cc4,malloc:1:0x21000000,malloc:2:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c08e20 _GetValidArgs returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x2: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
