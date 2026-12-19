# _PPStreamFree (stock 97b84c28) valid-graph spec 0 (fork F, Dec 19, gen_valid.py): frees the 12 chunk lists then the stream; stock never returns on random args (0% normal)
# variant empty: the argument objects are built by the image's own constructors via gcall
func _PPStreamFree
  gcall @A0 _PPStreamCreate
  arg 0 cell @A0
