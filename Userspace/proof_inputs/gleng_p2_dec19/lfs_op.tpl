type LFSP 0x600
  str 0x0 {S}
  set 0x4 {LEN}
  set 0xc 0
  set 0x10 1
func _LFSParserParseOperation
  arg 0 ptr LFSP
