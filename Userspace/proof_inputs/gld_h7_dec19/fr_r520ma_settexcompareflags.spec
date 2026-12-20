# R520MachineAssembler__vslot79_setTexCompareFlags (stock 19fdf0) directed spec (fork F, Dec 19): this+0x60 = record index (0x48 each), this+0xa8 -> records; textureClass 2/3 (else return), compareMode compared with the lane words 0x00010203 / 0 / 0x01010101 / 0x02020202 / 0x03030303 (else return). Single func; arg2/arg3 are picks (the emulator check below uses one func per value pair).
type TFREC 0x200
type TFTHIS 0x100
  set 0x60 2
  ptr 0xa8 TFREC
func R520MachineAssembler__vslot79_setTexCompareFlags
  arg 0 ptr TFTHIS
  arg 1 pick 2 3 1
  arg 2 pick 0x00010203 0 0x01010101 0x02020202 0x03030303 0x7
