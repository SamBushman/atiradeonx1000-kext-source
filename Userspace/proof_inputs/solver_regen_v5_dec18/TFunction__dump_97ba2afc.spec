# TFunction__dump block 97ba2afc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TFunction__dump_97ba2afc_N0 0x8
type SR_TFunction__dump_97ba2afc_N1 0x400
  ptr 0x4 SR_TFunction__dump_97ba2afc_N2
type SR_TFunction__dump_97ba2afc_N2 0x8
  ptr 0x0 SR_TFunction__dump_97ba2afc_N4
  ptr 0x4 SR_TFunction__dump_97ba2afc_N1
type SR_TFunction__dump_97ba2afc_N3 0x4c
  ptr 0x0 SR_TFunction__dump_97ba2afc_N1
  set 0x4 0x8000
  set 0x3c 0x86868686
  set 0x40 0x4001
type SR_TFunction__dump_97ba2afc_N4 0x400
  fnq 0x8 0 0x40007fb4
func TFunction__dump
  arg 0 ptr SR_TFunction__dump_97ba2afc_N2
  arg 1 pick 0x0
gset SRD_a7b7ba80 0x4000e00c
# CALLRET at 0x97ba2ac8 returns 0x40007fb4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c3226c __ZN5TType14getBasicStringE10TBasicType returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns *SR_TFunction__dump_97ba2afc_N3: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8c834 __ZN13TInfoSinkBase6appendEPKc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
