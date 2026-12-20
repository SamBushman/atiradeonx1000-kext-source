# ava_get_image_descs(ctx, out) VA stock 0x3830 (fork F, Dec 19): n = *(ctx+0x54); for i < n: rec = out[i] (an array of record POINTERS: lwz r2,0(r4); r4 += 4), rec[0..0x1c] = words read from ctx+0x55c + 0x178.. at stride 0x40. The plain run passed a random int as `out` (stock-normal 31). arg1 = array of 4 pointers to 0x20-byte records, n = 0..3 (n = 0 -> 38b0 directly; n >= 1 reaches the loop block 3850). Emulator-checked (3850, 38b0). UNRUN on G5.
type GDREC 0x40
type GDARR 0x40
  ptr 0x0 GDREC
  ptr 0x4 GDREC
  ptr 0x8 GDREC
  ptr 0xc GDREC
type GDCTX 0x1000
  pick 0x54 0 1 2 3 3
func ava_get_image_descs
  arg 0 ptr GDCTX
  arg 1 ptr GDARR
