# ___cxa_get_globals block 97c1a1b0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func ___cxa_get_globals
gset SRD_a7b7c078 0x20ffffff
# CALLRET at 0x97c1a14c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c1a15c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_keymgr_get_per_thread_data:1:0x0,malloc:1:0x0   (import callees: force these returns in an interposed (imp) run)
