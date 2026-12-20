# KhanPs__vslot35_publishLimitsAndBindingTables(this, compiler, limitsBlob) GLDriver stock 0x12804c (fork F, Dec 19; decoded from the stock image 0x12804c..0x1281b0). 
# r30 = this, r29 = compiler: memcpy(compiler + 0x64c, limitsBlob, 0x963c) (bl 1a37e0 import); compiler+0x104 = this[0x172c]; then 64 entries (stride 0x34 in `this` from +0x68 / +0x80..., stride 0xc in compiler from +0x100: bytes at +8,+9,+0xa, bit fields at +8, 4+4 bytes at +0xc..) and 48 entries (this from +0xd68 stride 0x34, compiler from +0x400 stride 0xc), compiler+0x408 = this[0x1728]; ret 0. No pointer is dereferenced from the data: any word values do. Layout check against H's reading: this >= 0x1730 bytes (reads up to this+0x172c; max entry read this+0xd68+47*0x34+0x7c = 0x16e8 + ...), compiler >= 0x64c + 0x963c = 0x9c88, blob 0x963c bytes. All three match H's description.
# The plain run passed blob as a random int (trials 45/96: 0xffff/0x10000 point into the harness's own text/data): here all three are arena buffers. UNRUN on G5.
type KTHIS 0x1800
  randfill 0 0x1800 256
type KCOMP 0x9d00
type KBLOB 0x9680
  randfill 0 0x9680 256
func KhanPs__vslot35_publishLimitsAndBindingTables
  arg 0 ptr KTHIS
  arg 1 ptr KCOMP
  arg 2 ptr KBLOB
