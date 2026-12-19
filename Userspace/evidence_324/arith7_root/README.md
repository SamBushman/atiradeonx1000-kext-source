# arith4 seven rows — root causes (fork G, Dec 19, head3xx2)

| row | stock | head3xx2 | root cause | classification |
|---|---|---|---|---|
| d_nio_expr_chain | 191,255,64 (wrong: the three calls alias the last call's value) | 128,191,64 (exact) | TIntermAggregate::compileNode call case emits 7 extra TPPStreamCompiler::assignOperands calls (head call site +0x10a4: copy of the return value into a fresh temporary; stock has no such site) -> 58 vs 52 PPStreamAddOperation calls, 145 vs 126 IL words, flag byte 447c vs 407c | documented deviation D18 (backport #23, STOCK-BUG FIX) |
| d_sa_float / vec3 / nested / array_member / mat_member | stock reflects 0 active uniforms for struct-array uniforms and reads unset storage (non-deterministic) | exact with the real member names (swapwin68/69) | stock cannot reflect struct uniforms; the earlier "head wrong" came from my harness override names (`s=` instead of `s[0].a=`), so the default hashed values were used | documented deviation D17 (backport #15/#24); stock bug = #370 |
| d_sa_loop | 0 uniforms, reads unset storage | 0 active uniforms, reads unset storage (fill-sensitive) | struct-array uniform indexed by a NON-CONSTANT expression (loop variable): the head reflects no members | rebuilt-side defect/limitation of the #15/#24 backport: new issue |

Evidence: swapwin62 (PPStreamAddOperation call log lr+words), swapwin63/64 (TPPStreamCompiler per-function hit counts, cg2*), swapwin65 (assignOperands callers: head extra site TIntermAggregate::compileNode+0x10a4 x7), swapwin66/67 (LISTU), swapwin68/69 (values with real names; glslexec7g.c = harness fixed so a size-N array member `w[1].v[0]` size 2 is set per element).

## compileNode callee comparison (head3xx3 glprog d512ea8a vs stock; Dec 19)
verdict_aggcn.tsv / verdict_bincn.tsv: call multiset per callee (calls.py/cmpcalls.py logic: every `bl`/`bctrl` word of the real function extent, stock callee from the stub comment). The "93 stock-only lines" of the rev16 callflow were an extent artefact: the real head extents are TIntermAggregate::compileNode 7328 bytes (stock 5796) and TIntermBinary::compileNode 4592 (stock 3444), not 4480. Every stock callee is present in the head with the same count (15 indirect calls, getOperandAsSourceVar, IndirectAddressHandler, LastOperationIndex, GetPPStreamTypeForGLType, libc stubs 11=11, operator new 3=3) except the documented D17/D18/D19/D34 additions and one compiler cross-jump (GetLogicalSize 3->2 in TIntermBinary::compileNode, merged tail at head +0x112c). Block order differs (the head moves error paths), so per-offset matching is by context, e.g. stock assignOperands sites +0xb78/+0xd58 follow newParam (head +0x12a0/+0x1534 follow newParam), +0xf0c/+0xfe8 = head +0xdf4/+0xf30 (dynamic: stock return addresses d5c/f10/fec = head 1538/df8/f34, hit counts 3/7/4 equal).

## D19 on head3xx3 (swapwin73; the 9 glsl_probe rows as .frag in d19_probe_frags/, stock control)
| row | expected | stock | head3xx3 |
|---|---|---|---|
| q23-k3-float-param | 64,128,191 | 191,191,191 | 64,128,191 |
| q23-k4-int-mul | 64,128,191 | 191,191,191 | 64,128,191 |
| q23-p1-optoff | 64,128,191 | 191,191,191 | 64,128,191 |
| q23-p2-opton | 64,128,191 | 191,191,191 | 64,128,191 |
| q23-p3-sum | 191,0,0 | 255,0,0 | 191,0,0 |
| q23-p4-twice-sep-vec | 64,128,0 | 128,128,0 | 64,128,0 |
| trx-c2 | 0,255,0 | 255,255,0 (center) | 0,255,0 |
| trv-B-locals | 0,255,0 | 255,255,0 | 0,255,0 |
| trv-C-swz | 0,255,0 | 255,255,0 | 0,255,0 |
(the q23 rows are the D18 aliasing; trx/trv rows are the D19 callee-temporary aliasing.) swapwin74: the stock +0xb78 assignOperands site was not reached by struct/array/matrix/sampler parameter shaders (stock d5c/f10/fec only), so it stays context-matched: head +0x12a0/+0x1534 are the two newParam->assignOperands->~ParseOperand->ZdlPv sites, +0x1534 is the one hit 2-3 times like stock +0xd58, hence +0xb78 <-> +0x12a0 by elimination.

## Stack-fill pair over arith4 (swapwin71: 81 rows x fills 00000000/5a5a5a5a/a5a5a5a5, stock and head3xx3; stockfill_arith4_*.txt)
Fill-sensitive rows: stock 3 (d_sa_float, d_sa_vec3, d_sa_loop: unset struct uniforms, D17), head3xx3 1 (d_sa_param: whole struct-array uniform passed to a function reflects 0 uniforms, same class -> #379). No head-only fill sensitivity otherwise.

## head3xx4 (glprog cc02624b): D19 rows (swapwin85) = same 9 expected values as head3xx3 (stock control swapwin73); compileNode callee census (verdict_*_head3xx4.tsv) identical to head3xx3. Which windows cover which deviation on head3xx4: D18 d_nio_expr_chain 128,191,64 (swapwin82); D19 9 rows (swapwin85); D34 d_sa_loop compile error (swapwin82); D17 five constant-index rows + d_sa_param + d_sa_elem_copy (swapwin82/81/84); stack-fill triple (swapwin83).

## head3xx4: isowin3 + whole-stack fill triple (Dec 19)
- isowin3 (RSS isolation of ffmatrix, 90 s each, stock vs head3xx4): ctx loop stock 9922 it / 152,940 KB, head3xx4 9704 it / 123,660 KB (head allocates less per iteration: 12.7 vs 15.4 KB/it); draw loop stock 1620 it / 5,868 KB, head3xx4 1647 it / 8,912 KB (same +3 MB offset as the Dec 19 08:50 run, head3xx 8,900 vs stock 5,860: bounded, not growing); mismatch rate 0.143 % both; IOKit instance allocation pre/post +1.5k for both. No head-specific leak. Files in isowin3/.
- swapwin86: stack-fill triple (0 / 5a5a5a5a / a5a5a5a5) over arith (55 rows), arith2v (117), arith3b (93), stock and head3xx4: 0 fill-sensitive rows on either side (fill_arith/). With swapwin83 (arith4, 78 rows) that is 343 rows x 3 fills, no fill-sensitive row on head3xx4.
