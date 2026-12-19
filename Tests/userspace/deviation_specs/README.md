# Deviation tests run through the arith harness (Userspace/evidence_324/arith7_root/glslexec7g.c)
| file | deviation | run | expected on head3xx3 | stock |
|---|---|---|---|---|
| d18_expr_chain.frag | D18 (call return value copied to a fresh temporary) | `GLSLEXEC_UNI='u=0.5,0,0,0'`, 16x16 | pixel 128,191,64,255 (f(0.5)=0.5, g(0.5)=0.75, h(0.5)=0.25) | 191,255,64 (the three calls alias the last call's value) |
| d34_struct_array_dynindex.frag | D34 (non-constant index into an array of uniform structures is a compile error) | same harness | `skip compile-error` (the program is not linked); fallback: the app sees a compile failure through glGetInfoLog, never a program that reads unset storage | compiles, reflects 0 uniforms, reads unset storage |
Constant-index struct-array rows (D17) are in Userspace/evidence_324/arith7_root/swapwin68-70.log (exact values there).
