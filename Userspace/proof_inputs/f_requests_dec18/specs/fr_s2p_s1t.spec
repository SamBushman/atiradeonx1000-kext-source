# TGenericLinker::getShaderToProgramString (stock 97bb935c), imp row, normal-completion spec s1 (fork F, Dec 18): this+0x54 = old string (set), this+0x30 / +0x34 = stream managers (set / set); PPStreamGetStream and glpPPDisassemble are image functions behind bind stubs and run natively on the zeroed stream managers; only malloc (interposed in imp rows) is forced to a zeroed node.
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
  set 0x80 5
func TGenericLinker__getShaderToProgramString
  arg 0 ptr FRPPTHIS
