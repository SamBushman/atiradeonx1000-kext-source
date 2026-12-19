# _InitCPP: valid-object-graph normal-completion (fork F, Dec 18): the global atom table (PTR__atable slot a7b7c0ac -> cell -> table) is built like _InitAtomTable leaves it:
# pool buffer (+0 base, +4 used = 1 so offsets are nonzero, +8 capacity 0x10000: no growth/free of arena memory), +0xc 0x400 zeroed 8-byte buckets, +0x10 bucket count, +0x14 count 0
type FRPOOL 0x10000
type FRHTAB 0x2000
type FRATOMS 0x1000
type FRATOMS2 0x1000
type FRATBL 0x40
  ptr 0x0 FRPOOL
  set 0x4 0x1
  set 0x8 0x10000
  ptr 0xc FRHTAB
  set 0x10 0x400
  set 0x14 0x0
  ptr 0x28 FRATOMS
  ptr 0x2c FRATOMS2
  set 0x30 0x0
  set 0x34 0x400
type FRGLOB 0x10
  ptr 0x0 FRATBL
type FRCPPS 0x100
  str 0x4 main
type FRCPPG 0x10
  ptr 0x0 FRCPPS
func _InitCPP
gset SRD_a7b7c0ac &FRGLOB
gset SRD_a7b7c0a4 &FRCPPG
