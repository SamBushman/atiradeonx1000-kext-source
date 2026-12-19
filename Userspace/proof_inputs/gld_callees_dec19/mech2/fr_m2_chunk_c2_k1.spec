# _PPStreamChunkGetStream (stock 97b823f4) path spec c2_k1 (fork F, Dec 19, gen_m2.py): 97b824cc default via table (null load)
type M2OUT 0x10
type M2CH 0x40
  set 0x0 0x1000000
  set 0xc 0x40000000
  set 0x10 0x1111
  set 0x14 0x2222
  set 0x18 0x3333
type M2CNT 0x10
func _PPStreamChunkGetStream
  arg 0 ptr M2OUT
  arg 1 ptr M2CH
  arg 2 pick 0x0
  arg 3 ptr M2CNT
  arg 4 pick 0x0
