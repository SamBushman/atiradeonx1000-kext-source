# _PPStreamFree (stock 97b84c28) valid-graph spec 2 (fork F, Dec 19, gen_valid.py): frees the 12 chunk lists then the stream; stock never returns on random args (0% normal)
# variant const3: the argument objects are built by the image's own constructors via gcall
func _PPStreamFree
  gcall @A0 _PPStreamCreate
  gcall @K0 _PPStreamAddConstant @A0 s:ABCDEFGHIJKLMNOP
  gcall @K1 _PPStreamAddConstant @A0 s:ABCDEFGHIJKLMNOP
  gcall @K2 _PPStreamAddConstant @A0 s:ABCDEFGHIJKLMNOP
  arg 0 cell @A0
