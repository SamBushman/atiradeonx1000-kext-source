# NOTE the cell (stock a7b7c0a4) holds &_cpp (a dyld-bound variable): CPPC -> CPPVAR {+0 = pointer to the cpp context CPPN}; two-level.
# _macro_scan (stock 97b87eac, head 0xf740 in the head3xx7 image, 336 B): (macroInput, yylvalpp, ...). Fork F Dec 20. Needs the global cell _cpp (stock a7b7c0a4 / head PTR__cpp_a7b7c0a4) = &CPPN (gset CPPC &CPPVAR, FNFUZZ_DATA=glp_macro.data) and
# FNFUZZ_STUBFN for _ReadToken (stock 97b8a794 / head 13ae0): value 0x10e (identifier: formal lookup), a positive other token (return it), 0 / -1 (end: free the argument streams, tail-call the saved input).
type MS_INPUT 0x40
  fnq 0x4 5 0
type CPPN 0x80
  ptr 0x20 MS_INPUT
type CPPVAR 0x10
  ptr 0x0 CPPN
type MS_TS 0x40
type MS_ATOMS 0x40
  pick 0x0 0x101 0x102 0x103
  pick 0x4 0x101 0x102 0x103
  pick 0x8 0x101 0x102 0x103
  pick 0xc 0x101 0x102 0x103
type MS_FORM 0x40
  pick 0x0 0 1 2 3 4
  ptr 0x4 MS_ATOMS
  ptr 0x8 MS_TS
  pick 0xc 0 0x80000000 0xffffffff
type MS_ARGS 0x40
  ptr 0x0 MS_TS
  ptr 0x4 MS_TS
  ptr 0x8 MS_TS
type MS_MACRO 0x40
  ptr 0x0 MS_INPUT
  ptr 0x18 MS_FORM
  ptr 0x1c MS_ARGS 80
type MS_LVAL 0x40
  pick 0x8 0x101 0x102 0x103 0x104
func _macro_scan
  arg 0 ptr MS_MACRO
  arg 1 ptr MS_LVAL
gset CPPC &CPPVAR
