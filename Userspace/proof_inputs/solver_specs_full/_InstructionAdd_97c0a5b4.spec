# _InstructionAdd block 97c0a5b4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InstructionAdd_97c0a5b4_N0 0x20
  set 0x0 0x80808080
  set 0x4 0x80808080
  set 0x8 0x80808080
  set 0x14 0x80808080
  set 0x18 0xf
# UNALIGNED-BASE 0x4000001b: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InstructionAdd_97c0a5b4_N1 0x400
  set 0x1 0xab47ff80
  set 0x5 0x80808000
# UNALIGNED-BASE 0x4000bfda: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InstructionAdd_97c0a5b4_N2 0x40
  set 0xa 0x200
  set 0xe 0x80800000
  set 0x12 0x8000
  set 0x16 0x40808080
  set 0x1a 0x80800000
func _InstructionAdd
  arg 0 ptr SR__InstructionAdd_97c0a5b4_N0
  arg 1 ptr SR__InstructionAdd_97c0a5b4_N1
  arg 2 ptr SR__InstructionAdd_97c0a5b4_N2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x70=80 -0x6f=80 -0x6e=80 -0x6d=80 -0x6c=80 -0x6b=80 -0x6a=80 -0x69=80 -0x58=01 -0x57=02 -0x56=00 -0x55=00 -0x54=40 -0x53=00 -0x52=00 -0x51=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c0a0ec returns 0x89442020 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1ec returns 0xa0a1a060 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a1f8 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a40c returns 0xc0500000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a4b0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c0a564 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=realloc:1:0x89442020,malloc:1:0xa0a1a060,malloc:2:0xc0500000   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97c08e20 _GetValidArgs returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97c08f8c _GetRegister returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
