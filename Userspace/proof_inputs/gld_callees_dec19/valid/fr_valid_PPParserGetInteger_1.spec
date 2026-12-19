# _PPParserGetInteger (stock 97b803cc) valid-graph spec 1 (fork F, Dec 19, gen_valid.py): reads one part of the attached text and strtol()s it into *valueOut; status 0 / 0x15 / 0x2d
# variant own2/hex: the argument objects are built by the image's own constructors via gcall
type VOUT 0x10
func _PPParserGetInteger
  gcall @A0 _PPParserCreate 2
  gcall @AT _PPParserAttachString @A0 s:0x1f~rest 1
  arg 0 cell @A0
  arg 1 ptr VOUT
  gwatchp @A0 - 0xc 2
