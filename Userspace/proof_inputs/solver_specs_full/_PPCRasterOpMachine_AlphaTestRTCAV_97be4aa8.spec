# _PPCRasterOpMachine_AlphaTestRTCAV block 97be4aa8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPCRasterOpMachine_AlphaTestRTCAV_97be4aa8_N0 0x40
  set 0x0 0x4000006a
func _PPCRasterOpMachine_AlphaTestRTCAV
  arg 0 ptr SR__PPCRasterOpMachine_AlphaTestRTCAV_97be4aa8_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x3c=81 -0x3b=81 -0x3a=81 -0x39=81 -0x20=81 -0x1f=81 -0x1e=81 -0x1d=81 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97be4a24 returns 0x4000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=PPEmulatorFramebufferFormat:1:0x4000   (import callees: force these returns in an interposed (imp) run)
