type A24_2 0x60
  randfill 0 0x60 0x40000000
type A24_3 0x60
  randfill 0 0x60 0x40000000
type A24_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x8 0 1 2 3 4 8 0x10 0x1701
type A24_1 0x60
  randfill 0 0x60 0x40000000
  ptr 0x48 A24_2
  ptr 0x4c A24_3
func _LFSStreamChunkListRemoveChunk
  arg 0 ptr A24_0
  arg 1 ptr A24_1
type A24_0_N1 0x40
  randfill 0 0x40 0x40000000
  pick 0x8 0 1 2 3 4 8 0x10 0x1701
type A24_3_N1 0x60
  randfill 0 0x60 0x40000000
type A24_1_N1 0x60
  randfill 0 0x60 0x40000000
  pick 0x48 0
  ptr 0x4c A24_3_N1
func _LFSStreamChunkListRemoveChunk
  arg 0 ptr A24_0_N1
  arg 1 ptr A24_1_N1
type A24_0_N2 0x40
  randfill 0 0x40 0x40000000
  pick 0x8 0 1 2 3 4 8 0x10 0x1701
type A24_2_N2 0x60
  randfill 0 0x60 0x40000000
type A24_1_N2 0x60
  randfill 0 0x60 0x40000000
  ptr 0x48 A24_2_N2
  pick 0x4c 0
func _LFSStreamChunkListRemoveChunk
  arg 0 ptr A24_0_N2
  arg 1 ptr A24_1_N2
type A24_0_N3 0x40
  randfill 0 0x40 0x40000000
  pick 0x8 0 1 2 3 4 8 0x10 0x1701
type A24_1_N3 0x60
  randfill 0 0x60 0x40000000
  pick 0x48 0
  pick 0x4c 0
func _LFSStreamChunkListRemoveChunk
  arg 0 ptr A24_0_N3
  arg 1 ptr A24_1_N3
