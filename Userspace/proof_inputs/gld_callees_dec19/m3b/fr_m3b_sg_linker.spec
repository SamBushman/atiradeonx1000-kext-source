# _ShGetLinkerShaderToProgramString (stock 97ba2508) mech3 valid-graph spec sg_linker (fork F, Dec 19, gen_m3b.py): virtual +0xc returns a linker node (the s2p normal-completion layout FRPPTHIS): TGenericLinker__getShaderToProgramString runs natively on zeroed stream managers -- UNKNOWN outcome (crash agreement is acceptable)
type FRPPCL 0x100
type FRPPS 0x100
  ptr 0x4 FRPPCL
  ptr 0x8 FRPPCL
  ptr 0xc FRPPCL
  ptr 0x10 FRPPCL
  ptr 0x14 FRPPCL
  ptr 0x18 FRPPCL
  ptr 0x1c FRPPCL
  ptr 0x20 FRPPCL
  ptr 0x24 FRPPCL
  ptr 0x28 FRPPCL
  ptr 0x2c FRPPCL
  ptr 0x30 FRPPCL
type FRPPBUF 0x1000
type FRPPSTR 0x40
  istr 0x0 ppstream
type FRPPTHIS 0x100
  ptr 0x30 FRPPS
  ptr 0x34 FRPPS
  ptr 0x54 FRPPBUF
  ptr 0x58 FRPPBUF
type M3VT 0x40
  fnqp 0xc 0 FRPPTHIS 100
type M3H 0x10
  ptr 0x0 M3VT
func _ShGetLinkerShaderToProgramString
  arg 0 ptr M3H
