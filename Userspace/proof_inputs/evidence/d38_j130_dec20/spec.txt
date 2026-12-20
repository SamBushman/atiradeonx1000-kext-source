# H request Dec 20 (j130): _glColorTableParameterfv_Exec (stock 615f4), _glColorTableParameteriv_Exec (61814), _glGetHistogramParameteriv_Exec (6aa3c). ctx: +0x4a10 short NEGATIVE (the switch path; `lha ... blt`), +0x7574 error word 0 (alt .a) or 0x501 (alt .b; bnelr returns), +0x314 word. r4 over the whole jump-table range (ColorTable: 0x80d0..0x80d5 + 0x1 out of range -> li 0x500 path; Histogram: 0x8024/0x8025 + 0x8026 out of range), r5 pname (0x80d6/0x80d7/other; Histogram 0x8026..0x802d), r6 a 0x80-byte readable/writable vector. Also alt .c: +0x4a10 non-negative (guard path: error 0x502 store / bnelr). No LISTCTX needed (run without it). Fork F Dec 20. Emulator-checked for coverage of the stock extents only.
type CT_DATA 0x80
  randfill 0 0x80 0x40000000
type CT_CTXA 0x5600
  u16 0x4a10 0x8000 0xffff
  set 0x7574 0
type CT_CTXB 0x5600
  u16 0x4a10 0x8000 0xffff
  set 0x7574 0x501
type CT_CTXC 0x5600
  u16 0x4a10 0 0x7fff
  pick 0x7574 0 0x501
func _glColorTableParameterfv_Exec
  arg 0 ptr CT_CTXA
  arg 1 pick 0x80d0 0x80d1 0x80d2 0x80d3 0x80d4 0x80d5 0x1
  arg 2 pick 0x80d6 0x80d7 0x80d8
  arg 3 ptr CT_DATA
func _glColorTableParameterfv_Exec
  arg 0 ptr CT_CTXB
  arg 1 pick 0x80d0 0x80d1 0x80d2 0x80d3 0x80d4 0x80d5 0x1
  arg 2 pick 0x80d6 0x80d7 0x80d8
  arg 3 ptr CT_DATA
func _glColorTableParameterfv_Exec
  arg 0 ptr CT_CTXC
  arg 1 pick 0x80d0 0x1
  arg 2 pick 0x80d6
  arg 3 ptr CT_DATA
func _glColorTableParameteriv_Exec
  arg 0 ptr CT_CTXA
  arg 1 pick 0x80d0 0x80d1 0x80d2 0x80d3 0x80d4 0x80d5 0x1
  arg 2 pick 0x80d6 0x80d7 0x80d8
  arg 3 ptr CT_DATA
func _glColorTableParameteriv_Exec
  arg 0 ptr CT_CTXB
  arg 1 pick 0x80d0 0x80d1 0x80d2 0x80d3 0x80d4 0x80d5 0x1
  arg 2 pick 0x80d6 0x80d7 0x80d8
  arg 3 ptr CT_DATA
func _glColorTableParameteriv_Exec
  arg 0 ptr CT_CTXC
  arg 1 pick 0x80d0 0x1
  arg 2 pick 0x80d6
  arg 3 ptr CT_DATA
func _glGetHistogramParameteriv_Exec
  arg 0 ptr CT_CTXA
  arg 1 pick 0x8024 0x8025 0x8026
  arg 2 pick 0x8026 0x8027 0x8028 0x8029 0x802a 0x802b 0x802c 0x802d
  arg 3 ptr CT_DATA
func _glGetHistogramParameteriv_Exec
  arg 0 ptr CT_CTXB
  arg 1 pick 0x8024 0x8025 0x8026
  arg 2 pick 0x8026 0x8027 0x8028 0x8029 0x802a 0x802b 0x802c 0x802d
  arg 3 ptr CT_DATA
func _glGetHistogramParameteriv_Exec
  arg 0 ptr CT_CTXA
  arg 1 pick 0x8024 0x8025
  arg 2 pick 0x802e 0x1
  arg 3 ptr CT_DATA
func _glGetHistogramParameteriv_Exec
  arg 0 ptr CT_CTXC
  arg 1 pick 0x8024
  arg 2 pick 0x8026
  arg 3 ptr CT_DATA
