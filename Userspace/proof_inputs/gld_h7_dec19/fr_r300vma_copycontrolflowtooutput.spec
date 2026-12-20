# R300VMachineAssembler__copyControlFlowToOutput (stock 19a484) directed spec (fork F, Dec 19): this+0x54 -> dst entries (0x1c each; dst[0] = count), this+0x40 -> src entries, this+0x5c = count. Alternatives: count 0 (early return), 1, 3.
type CCDST 0x200
type CCSRC 0x200
  set 0x0 0x11
  set 0x4 0x22
  set 0x8 0x33
  set 0xc 0x44
  set 0x10 0x55
  set 0x14 0x66
  set 0x18 0x77
type CCT0 0x100
  ptr 0x54 CCDST
  ptr 0x40 CCSRC
  set 0x5c 0
type CCT1 0x100
  ptr 0x54 CCDST
  ptr 0x40 CCSRC
  set 0x5c 1
type CCT3 0x100
  ptr 0x54 CCDST
  ptr 0x40 CCSRC
  set 0x5c 3
func R300VMachineAssembler__copyControlFlowToOutput
  arg 0 ptr CCT0
func R300VMachineAssembler__copyControlFlowToOutput
  arg 0 ptr CCT1
func R300VMachineAssembler__copyControlFlowToOutput
  arg 0 ptr CCT3
