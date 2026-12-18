# _InstructionAdd block 97c0a588: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InstructionAdd_97c0a588_N0 0x8
  set 0x0 0x32323232
type SR__InstructionAdd_97c0a588_N1 0x18
  set 0xc 0x3232
  set 0x10 0x400aff
# UNALIGNED-BASE 0x40000019: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InstructionAdd_97c0a588_N2 0x40
  set 0x3 0x20032
  set 0x7 0x32323232
func _InstructionAdd
  arg 0 ptr SR__InstructionAdd_97c0a588_N0
  arg 1 ptr SR__InstructionAdd_97c0a588_N2
  arg 2 ptr SR__InstructionAdd_97c0a588_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x70=32 -0x6f=32 -0x6e=32 -0x6d=32 -0x6c=32 -0x6b=32 -0x6a=32 -0x69=32 -0x58=00 -0x57=00 -0x56=80 -0x55=00 -0x54=00 -0x53=00 -0x52=80 -0x51=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c0a0ec returns 0x3ecc98c4 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1ec returns 0x414081e1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1f8 returns 0x80000001 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a40c returns 0x1004000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a4b0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a564 returns 0x3 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=realloc:1:0x3ecc98c4,malloc:1:0x414081e1,malloc:2:0x1004000   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c08e20 _GetValidArgs returns 0x80000001: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x3: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
