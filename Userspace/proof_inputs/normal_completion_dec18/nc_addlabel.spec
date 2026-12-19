# _PPStreamAddLabel: valid-object-graph normal-completion case (fork F, Dec 18, imp ledger): calloc is forced (FNFUZZ_FAULT) to return a fresh 0x40-byte chunk node (the label record, header 0x14 + 5 chars + NUL), the stream node has two empty chunk-list nodes at +0x20 and +0x24 (_PPStreamChunkListGetMaxIndex and _PPStreamChunkListAddChunk run natively on them), the label text is a node and the length is 5
type NCCHUNK 0x40
type NCLIST 0x20
type NCSTREAM 0x40
  ptr 0x20 NCLIST
  ptr 0x24 NCLIST
type NCNAME 0x40
func _PPStreamAddLabel
  arg 0 ptr NCSTREAM
  arg 1 ptr NCNAME
  arg 2 pick 0x5
