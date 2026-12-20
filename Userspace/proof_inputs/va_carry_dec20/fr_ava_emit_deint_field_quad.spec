# ava_emit_deint_field_quad (stock VA 0xc160, 848 B): (ctx, cmdPtr, srcDesc, fieldMode, flipFlag). Unhit stock c344 = flipFlag==1 with srcDesc+8 == 0 (and the mirrored arms): fieldMode 1 / other, flipFlag 0/1/2, srcDesc+8 0/1; ctx +0x578 width, +0x57c height, +0x588 pitch. Fork F Dec 20.
type DF_CTX 0x1000
  pick 0x578 16 640 720
  pick 0x57c 16 480 576 2
  pick 0x588 64 1280 2048
type DF_CMD 0x400
type DF_SRC 0x40
  pick 0x8 0 1
func ava_emit_deint_field_quad
  arg 0 ptr DF_CTX
  arg 1 ptr DF_CMD
  arg 2 ptr DF_SRC
  arg 3 pick 1 2 0
  arg 4 pick 0 1 2
