# Compiler__initStaticLocals (stock 115fa0, 34636 bytes) forced-guard spec (fork F, Dec 19): no arguments. Every ___cxa_guard_acquire must return 1 (FNFUZZ_FAULT=___cxa_guard_acquire:0:1, imp/interposed run: N=0 = every call) so the 253 first-time-init arms execute; the guard_release/atexit imports return the seeded answer.
func Compiler__initStaticLocals
  arg 0 pick 0
