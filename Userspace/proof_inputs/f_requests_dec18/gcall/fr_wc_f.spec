# whole-compile differential (tier: whole-compile only, NOT strict): _ShInitialize, _ShConstructCompiler(lang=1), then _ShCompile(handle, {snippet}, 1, 0, 0) is the row's own call; digest = r3 + first 32 chars of the compiler's info log (gwatchp @H 4,8). 8 snippets = 8 func alternatives (array decls/initializers/aggregates/errors). Needs cov13 (arg N cell). UNTESTED live: handle layout compiler=handle, compiler+4=sink, sink+8=log string chars is read from _ShCompile's source.
type WCEND 0x10
type WCA0 0x10
  str 0x0 uniform float u[4]; void main(){ float x = u[2]; }
func _ShCompile
  gcall @IN _ShInitialize
  gcall @H _ShConstructCompiler 1 0
  gwatchp @H 4,8 0 8
  arg 0 cell @H
  arg 1 ptr WCA0
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA1 0x10
  str 0x0 void main(){ float a[3]; a[1]=2.0; }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA1
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA2 0x10
  str 0x0 void main(){ float a[2.0]; }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA2
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA3 0x10
  str 0x0 void main(){ float a[3] = float[3](1.0,2.0,3.0); }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA3
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA4 0x10
  str 0x0 void main(){ vec3 v = vec3(1.0,2.0,3.0); mat2 m = mat2(v.xy, v.yz); float f = dot(v,v)+length(m[0]); }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA4
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA5 0x10
  str 0x0 struct S{float a; vec2 b;}; void main(){ S s = S(1.0, vec2(2.0)); S t = s; }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA5
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA6 0x10
  str 0x0 void main(){ int i = 2.0; undefined_fn(); }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA6
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
type WCA7 0x10
  str 0x0 const int n=3; float g[n]; void main(){ g[n-1]=1.0; float h[n]; h[0]=g[0]; }
func _ShCompile
  arg 0 cell @H
  arg 1 ptr WCA7
  arg 2 pick 1
  arg 3 pick 0
  arg 4 pick 0
