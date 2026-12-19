# TGenericLinker__getShaderToProgramString block 97bb950c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR8db63175_N0 0x400
  set 0x34 0x210
  set 0x80 0x1000
func TGenericLinker__getShaderToProgramString
  arg 0 ptr SR8db63175_N0
  arg 1 pick 0xff5fc000
  arg 2 pick 0xdb1b9900
  arg 3 pick 0x5c189840
  arg 4 pick 0xd69fa000
  arg 5 pick 0xd35cc000
  arg 6 pick 0x94c9f900
  arg 7 pick 0x1c73fc00
# CALLRET at 0x97bb9468 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb94d0 returns 0xd69b9c01 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb94fc returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x0,malloc:2:0xd69b9c01   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b82878 _PPStreamGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b82878 _PPStreamGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c07c30 _glpPPShaderLinearize returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
