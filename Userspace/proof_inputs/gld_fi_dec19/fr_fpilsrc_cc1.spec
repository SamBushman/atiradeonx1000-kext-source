# fpilTranslateSource (stock gld) cc1 (fork F, Dec 19): src word 0x8bfd000, +4 word 0x0, param kind 0, translator flags 0x20000000
type FSPROG 0x200
  set 0x10 4
  set 0x24 0
  set 0x100 0x0
type FSTR 0x40
  ptr 0x0 FSPROG
  set 0x14 0x20000000
  set 0x20 0x8
type FSIR 0x10
  set 0x0 0x8bfd000
  set 0x4 0x0
type FSOUT 0x20
type FSSEL 0x10
  set 0x0 0x0
func fpilTranslateSource
  arg 0 ptr FSTR
  arg 1 ptr FSIR
  arg 2 ptr FSOUT
  arg 3 ptr FSOUT
  gptr @TR FSTR 100
  gwatchp @TR - 0x24 1
