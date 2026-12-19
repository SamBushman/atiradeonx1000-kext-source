# [d: the vtable type FRPTV is shared and referenced FIRST in the aggregate node, so it is built at depth 1; the harness graph builder (fnfuzz.c gb_build, FNFUZZ_GDEPTH default 6) leaves nodes deeper than 6 zero-filled and the fnqp node of the original spec was at depth 6, its vtable at depth 7 -> slot +0x18 = 0 -> wild branch to 0 at 97b9963c] ParseAggregate (stock 97b99398) imp row, p5: op 0x25 (not constructor, skips the error), one child (loop stores 0 at traverser+0x30) (fork F, Dec 18; cov14 fnaddr). Aggregate node vtable: +0 getLine (fnq), +0x38 = the REAL TIntermTyped::getType (fnaddr; fills the out-param TType from node+0xc..+0x2c), +0x64 getSequence (fnqp -> vector). Children: vtable +8 traverse (fnq 0), +0x14 getAsTyped (fnqp -> typed node whose vtable +0x18 getAsConstantUnion returns 1).
type FRPTV 0x100 share
  fnq 0x18 3 1
type FRPTYPED 0x40
  ptr 0x0 FRPTV
type FRPCVT 0x100
  fnq 0x8 4 0
  fnqp 0x14 5 FRPTYPED
type FRPCHILD 0x40
  ptr 0x0 FRPCVT
type FRPARR 0x40 share
  ptr 0x0 FRPCHILD
type FRPVEC 0x40
  ptr 0x4 FRPARR
  ptr 0x8 FRPARR 100 +0x4
type FRPAVT 0x100
  fnq 0x0 2 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x64 0 FRPVEC
type FRPAGG 0x80
  ptr 0x70 FRPTV
  ptr 0x0 FRPAVT
  set 0x2c 0x2000
  set 0x20 0x0
  set 0x30 0x25
type FRPRES 0x100
type FRPREP 0x400
  set 0x4 0x3f0
type FRPSINK 0x10
  ptr 0x0 FRPREP 100 +0xc
  set 0x4 0x4
type FRPTRAV 0x100
  ptr 0x34 FRPRES
  ptr 0x6c FRPSINK
type FRPAMAL 0x400
func ParseAggregate
  arg 0 pick 1
  arg 1 ptr FRPAGG
  arg 2 ptr FRPTRAV
