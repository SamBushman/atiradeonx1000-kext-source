# _eval (preprocessor constant-expression evaluator, stock 97b86cb4): valid-object-graph normal-completion spec c (fork F, Dec 18). The global _cpp (slot a7b7c0a4) -> struct whose +0x20 is a scanner object; its +4 is the token-fetch method, a recording callback (fnq) that returns one of the tokens below at random per call (end token 0x29 ')' is in every set so recursion terminates). arg0 = first token, arg1 = precedence, arg2 = value out, arg3 = error flag out (0), arg4 = yylval (value word, atom word).
type FRESCAN 0x40
  fnq 0x4 0 0x10f 0x29 0x114 0x101 0x108 0x113 0x10c 0x3c
type FRECPPS 0x100
  str 0x4 main
  ptr 0x20 FRESCAN
type FRECPPG 0x10
  ptr 0x0 FRECPPS
type FREVAL 0x10
type FREERR 0x10
type FREYY 0x40
  set 0x0 0x7
  set 0x8 0x1
func _eval
  arg 0 pick 0x10f 0x28 0x2b 0x2d 0x7e 0x21 0x10e
  arg 1 pick 0x0 0x2 0x5 0x8 0xb
  arg 2 ptr FREVAL
  arg 3 ptr FREERR
  arg 4 ptr FREYY
gset SRD_a7b7c0a4 &FRECPPG
