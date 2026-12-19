# _IsParamSampler (stock 97c06614) mech2 path spec isparam_nochunk (fork F, Dec 19, gen_m2b.py): empty chunk list: ChunkAtIndex returns 0; the +0xc load of address 0 faults on both images (crash-agreement test of 97c06638 reached with a NULL chunk)
type M2LS 0x10
type M2ST 0x40
  ptr 0x10 M2LS
func _IsParamSampler
  arg 0 pick 2
  arg 1 pick 3
  arg 2 ptr M2ST
