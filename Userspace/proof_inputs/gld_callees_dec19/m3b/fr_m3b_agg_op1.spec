# OutputAggregate (stock 97b972b8) mech3 valid-graph spec agg_op1 (fork F, Dec 19, gen_m3b.py): node op 1: operator string from the bound table, no type string (op 1 and 4 skip getCompleteString)
type M3SINK 0x40
  set 0x4 0x0
type M3INFO 0x40
  ptr 0x8 M3SINK
type M3TRV 0x40
  ptr 0x30 M3INFO
  set 0x20 0x0
type M3AGG 0x40
  set 0x30 0x1
func OutputAggregate
  arg 0 pick 1
  arg 1 ptr M3AGG
  arg 2 ptr M3TRV
