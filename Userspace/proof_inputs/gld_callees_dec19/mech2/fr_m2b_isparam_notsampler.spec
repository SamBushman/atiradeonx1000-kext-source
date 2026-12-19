# _IsParamSampler (stock 97c06614) mech2 path spec isparam_notsampler (fork F, Dec 19, gen_m2b.py): same chunk but kind field 2: reaches 97c06630/97c06638, not 97c06648; returns 0
type M2CH 0x40
  set 0x0 0x0
  set 0x8 0x0
  set 0xc 0x20000
  set 0x10 0x80000003
type M2LS 0x10
  ptr 0x0 M2CH
type M2ST 0x40
  ptr 0x10 M2LS
func _IsParamSampler
  arg 0 pick 2
  arg 1 pick 3
  arg 2 ptr M2ST
