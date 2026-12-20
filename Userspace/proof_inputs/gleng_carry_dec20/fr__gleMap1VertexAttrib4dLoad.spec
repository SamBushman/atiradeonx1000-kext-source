# _gleMap1VertexAttrib4dLoad (stock GLEngine, 156 B): args (r3..r7 unused, stride r8, order r9, points r10, mapData = 9th integer arg (stack)), u1/u2 in f1/f2. Fork F Dec 20.
# The loop is guarded by `0 < order`: order <= 0 takes the early exit (stores only the header words), order >= 1 loops order times copying 4 doubles per point. Directed picks: order 0, -1 (0xffffffff), 1, 2, 5; stride 0..4; points = 0x400 B of random doubles' bits.
type MP_PTS 0x400
  randfill 0 0x400
type MP_MAP 0x400
func _gleMap1VertexAttrib4dLoad
  arg 5 int 0 4
  arg 6 pick 0 0xffffffff 1 2 5 0x7fffffff 3
  arg 7 ptr MP_PTS
  arg 8 ptr MP_MAP
