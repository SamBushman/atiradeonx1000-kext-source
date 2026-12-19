# TParseContext::error (stock 97b9a7c4): normal-completion spec (fork F, Dec 18). this = context node whose +8 is a TInfoSinkBase node {+0 std::string data (COW rep, len 0, cap 0x3f0, refcount 0), +4 flags with bit 4 = append to the string}; arg1 = packed line (0x50003: low half nonzero selects the "line" / "no line" format), reason/token/format are strings
type CUERRREP 0x400
  set 0x4 0x3f0
type CUERRSINK 0x10
  ptr 0x0 CUERRREP 100 +0xc
  set 0x4 0x4
type CUERRCTX 0x40
  ptr 0x8 CUERRSINK
func TParseContext__error
  arg 0 ptr CUERRCTX
  arg 1 pick 0x50003
  arg 2 str "ERROR"
  arg 3 str "token"
  arg 4 str "message"
