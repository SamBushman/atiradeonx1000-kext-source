# __ZNSs6resizeEmc block 97c144e4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSs6resizeEmc_97c144e4_N0 0x400
type SR___ZNSs6resizeEmc_97c144e4_N1 0x400
  ptr 0x0 SR___ZNSs6resizeEmc_97c144e4_N0
func __ZNSs6resizeEmc
  arg 0 ptr SR___ZNSs6resizeEmc_97c144e4_N1
  arg 1 pick 0x1ffe1ffd
  arg 2 pick 0x0
# CALLOUT 0x97c132c4 1 r3+0x0=0x80000e20   (call #1 to 0x97c132c4 stores these bytes at r3+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLOUT 0x97c13334 1 r3+0x0=0x00000000   (call #1 to 0x97c13334 stores these bytes at r3+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLOUT 0x97c13278 1 r3+0x0=0x5f7eedff   (call #1 to 0x97c13278 stores these bytes at r3+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# INTERNAL-CALLEE 0x97c132c4 __ZNKSs8_M_checkEm returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c13334 __ZNKSs7_M_foldEmm returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c13278 __ZNKSs9_M_ibeginEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
