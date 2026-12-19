# TGenericLinker::getShaderToProgramString, imp row, spec s4 (fork F, Dec 18): targets 97bb95c0 and 97bb9610 (r28 == 0 / r29 == 0). this+0x30 = this+0x34 = 0 select the 97bb945c / 97bb954c paths that malloc a copy of a placeholder; malloc is NOT forced (imp row returns 0), so r28 = r29 = 0 and the print branches take the beq-cr3/cr4 arms. NO FNFUZZ_FAULT. this+0x58 = old string buffer.
type FRPPBUF 0x1000
type FRPPTHIS 0x100
  ptr 0x58 FRPPBUF
func TGenericLinker__getShaderToProgramString
  arg 0 ptr FRPPTHIS
