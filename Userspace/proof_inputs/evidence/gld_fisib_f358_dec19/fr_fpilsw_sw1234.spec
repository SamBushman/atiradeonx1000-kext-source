# fpilTranslateSourceWithSwizzle (stock gld) sw1234 (fork F, Dec 19): src word 0x8800000, +4 word 0x0, param kind 0, translator flags 0x0
type FSPROG 0x200
  set 0x10 4
  set 0x24 0
  set 0x100 0x0
type FSTR 0x40
  ptr 0x0 FSPROG
  set 0x14 0x0
  set 0x20 0x8
type FSIR 0x10
  set 0x0 0x8800000
  set 0x4 0x0
type FSOUT 0x20
type FSSEL 0x10
  set 0x0 0x1234
func fpilTranslateSourceWithSwizzle
  arg 0 ptr FSTR
  arg 1 ptr FSIR
  arg 2 ptr FSOUT
  arg 3 ptr FSOUT
  arg 4 ptr FSSEL
  gptr @TR FSTR 100
  gwatchp @TR - 0x24 1
