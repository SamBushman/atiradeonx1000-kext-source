# _gldFinishObject(ctx, kind, obj) (GLDriver stock 0x7b30, 21 blocks) directed spec (fork F, Dec 19). Decoded from the stock image:
#   kind 0: obj+4 byte != 0 -> 7c40 (ret 0). Else idx = obj[0]; E = *(ctx+0x218) + idx*8 (word0 stamp, word1 flag). flag != 0 -> bl 1a5c0 (returns at once when ctx+0x1dc <= ctx+0x1e4 + 0x28); then gld_isStampRetired (1a0d0): P = *(ctx+0x238), status = byte-reversed load of *P, returns 1 when stamp - status <= 0 (signed) -> 7c40 (ret 0); else connect call bl 1a37a0 (ctx[1], 9, 1, E, 0, 0), obj+4 = 1, ret 0 (7bcc..7bf4).
#   kind 1 -> bl aaf0, kind 2 -> bl b880 (post-call block 7c28), kind 3 -> bl 5db0, any other kind -> return 0x271a (7b64).
# Alternatives (one func each, per-trial pick): A not retired (stamp 1, status 0), flag 0 and flag 1; B retired (status word read byte-reversed >= the stamp: memory 0x01000000 reads as 1); C obj+4 != 0; D kinds 1,2,3 (the callees are not decoded: they may fault on this thin ctx); E invalid kind. UNRUN.
type GFTBL 0x40
type GFPOS 0x10
  pick 0x0 0x01000000 0x02000000 0x7f000000
type GFSTA 0x10
  set 0x0 0
type GFE0 0x40
  set 0x0 1
  set 0x4 0
type GFE1 0x40
  set 0x0 1
  set 0x4 1
type GFCTX_A 0x3000
  set 0x4 0x50001000
  set 0x1dc 0
  set 0x1e4 0x1000
  ptr 0x218 GFE0
  ptr 0x238 GFSTA
type GFCTX_A1 0x3000
  set 0x4 0x50001000
  set 0x1dc 0
  set 0x1e4 0x1000
  ptr 0x218 GFE1
  ptr 0x238 GFSTA
type GFCTX_B 0x3000
  set 0x4 0x50001000
  set 0x1dc 0
  set 0x1e4 0x1000
  ptr 0x218 GFE0
  ptr 0x238 GFPOS
type GFOBJ0 0x20
  set 0x0 0
  set 0x4 0
type GFOBJ1 0x20
  set 0x0 0
  pick 0x4 0x01000000 0x02000000
func _gldFinishObject
  arg 0 ptr GFCTX_A
  arg 1 pick 0
  arg 2 ptr GFOBJ0
func _gldFinishObject
  arg 0 ptr GFCTX_A1
  arg 1 pick 0
  arg 2 ptr GFOBJ0
func _gldFinishObject
  arg 0 ptr GFCTX_B
  arg 1 pick 0
  arg 2 ptr GFOBJ0
func _gldFinishObject
  arg 0 ptr GFCTX_A
  arg 1 pick 0
  arg 2 ptr GFOBJ1
func _gldFinishObject
  arg 0 ptr GFCTX_A
  arg 1 pick 1 2 3
  arg 2 ptr GFOBJ0
func _gldFinishObject
  arg 0 ptr GFCTX_A
  arg 1 pick 4 7 0x10 0xffffffff
  arg 2 ptr GFOBJ0
