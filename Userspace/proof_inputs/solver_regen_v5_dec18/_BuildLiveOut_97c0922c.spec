# _BuildLiveOut block 97c0922c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__BuildLiveOut_97c0922c_N0 0x80
  set 0x18 0x4040404
  set 0x24 0x4040404
  set 0x28 0x4040404
  set 0x3c 0x80000
  ptr 0x40 SR__BuildLiveOut_97c0922c_N1
  set 0x44 0x4040404
type SR__BuildLiveOut_97c0922c_N1 0x400
  ptr 0x0 SR__BuildLiveOut_97c0922c_N0
type SR__BuildLiveOut_97c0922c_N2 0x400
  set 0x4 0x80000000
  ptr 0x8 SR__BuildLiveOut_97c0922c_N0
func _BuildLiveOut
  arg 0 ptr SR__BuildLiveOut_97c0922c_N2
# INTERNAL-CALLEE 0x97c07d40 _BitSetClone returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c08330 _BitSetEqualsTest returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c07d80 _BitSetFree returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c07d40 _BitSetClone returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c07d40 _BitSetClone returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c08138 _BitSetAndNotEquals returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c081b8 _BitSetOrEquals returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
