# fork G, Dec 28: GetGlobalPoolAllocator() returns *_gPollAllocThreadData (data symbol, D in stock 0xa7b7ba1c / head 0xeb840). Stock-normal 0 because the global is NULL in the harness. gptr points it at a valid 8-byte cell. NOT natively run.
type POOLX 0x40
  randfill 0 0x40 0x40000000
type CELL 0x8
  ptr 0x0 POOLX
  set 0x4 0
func GetGlobalPoolAllocator
  gptr _gPollAllocThreadData CELL
