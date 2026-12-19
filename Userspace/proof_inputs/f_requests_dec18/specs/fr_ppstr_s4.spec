# TGenericLinker::getPPStreamString, imp row, spec s4 (fork F, Dec 18): targets 97bb92d8 and 97bb9310 (r28 == 0 / r29 == 0, i.e. both disassembly buffers NULL). this+0x30 = this+0x34 = 0 selects the 97bb91b8 / 97bb9260 paths, which malloc a copy of the placeholder string; in an imp row malloc returns 0 when NOT forced, so r28 = r29 = 0 and the print branches take the beq-cr3/cr4 arms. NO FNFUZZ_FAULT on this row. this+0x54 = old string buffer (freed by the first call).
type FRPPBUF 0x1000
type FRPPTHIS 0x80
  ptr 0x54 FRPPBUF
func TGenericLinker__getPPStreamString
  arg 0 ptr FRPPTHIS
