# arith4 seven rows — root causes (fork G, Dec 19, head3xx2)

| row | stock | head3xx2 | root cause | classification |
|---|---|---|---|---|
| d_nio_expr_chain | 191,255,64 (wrong: the three calls alias the last call's value) | 128,191,64 (exact) | TIntermAggregate::compileNode call case emits 7 extra TPPStreamCompiler::assignOperands calls (head call site +0x10a4: copy of the return value into a fresh temporary; stock has no such site) -> 58 vs 52 PPStreamAddOperation calls, 145 vs 126 IL words, flag byte 447c vs 407c | documented deviation D18 (backport #23, STOCK-BUG FIX) |
| d_sa_float / vec3 / nested / array_member / mat_member | stock reflects 0 active uniforms for struct-array uniforms and reads unset storage (non-deterministic) | exact with the real member names (swapwin68/69) | stock cannot reflect struct uniforms; the earlier "head wrong" came from my harness override names (`s=` instead of `s[0].a=`), so the default hashed values were used | documented deviation D17 (backport #15/#24); stock bug = #370 |
| d_sa_loop | 0 uniforms, reads unset storage | 0 active uniforms, reads unset storage (fill-sensitive) | struct-array uniform indexed by a NON-CONSTANT expression (loop variable): the head reflects no members | rebuilt-side defect/limitation of the #15/#24 backport: new issue |

Evidence: swapwin62 (PPStreamAddOperation call log lr+words), swapwin63/64 (TPPStreamCompiler per-function hit counts, cg2*), swapwin65 (assignOperands callers: head extra site TIntermAggregate::compileNode+0x10a4 x7), swapwin66/67 (LISTU), swapwin68/69 (values with real names; glslexec7g.c = harness fixed so a size-N array member `w[1].v[0]` size 2 is set per element).
