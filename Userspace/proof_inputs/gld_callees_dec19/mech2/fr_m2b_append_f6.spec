# __ZN13TInfoSinkBase6appendERKSbIcSt11char_traitsIcE14pool_allocatorIcEE (stock 97b8ca78) mech2 path spec append_f6 (fork F, Dec 19, gen_m2b.py): flags = 6 with a large capacity rep: first arm (no reserve) then the 97b8cb14 arm
type M2STRB 0x40
  set 0x4 3
  istr 0x10 abc
type M2TXT 0x10
  ptr 0x4 M2STRB 0x10
type M2REP 0x40
  set 0x4 0
  set 0x8 0x100
type M2THIS 0x10
  ptr 0x0 M2REP 0x10
  set 0x4 0x6
func __ZN13TInfoSinkBase6appendERKSbIcSt11char_traitsIcE14pool_allocatorIcEE
  arg 0 ptr M2THIS
  arg 1 ptr M2TXT
