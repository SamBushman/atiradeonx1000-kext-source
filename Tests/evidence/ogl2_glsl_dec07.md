# OpenGL 2.x backport: GLSL front-end (libGLProgrammability), Dec 7 2026
Probe: `Tests/gl/glsl_probe.c` (compile + link + render + read centre pixel). Runs through the redirect harness (nothing installed) with a rebuilt `libGLProgrammability.dylib` picked up through `DYLD_LIBRARY_PATH` (`~/rung3/final_eval/dyld_dir_<tag>` symlinks). Build the image with `Tools/userspace/build_glprog_image.sh G5 OUT`.
Baseline: the stock system driver and the rebuilt Dec 7 images (`2593a8cd`) give identical results on all 18 probe cases (`dec07_glsl/probe_stock_system.txt`).

## #12 `#version 120`  (corpus change in `_CPPversion`, `_InitCPPStruct`, `_ResetPreprocessor`, `__VERSION__` expansion; Userspace/libGLProgrammability/ppc/part_002.c)
- Stock: `if (atoi != 0x6e) error "Version number not supported by GL2"`.
- Change: accept 110 and 120 (Leopard's table `{110,120}` per #3), reject everything else with the same message; the accepted number is kept in a new field of the preprocessor struct (`_cpp+0x158`, allocation grown from 0x158 to 0x160 bytes, reset to 110 in `_ResetPreprocessor`, which runs per compile) so later per-construct gates (#13, #14) can read it; `__VERSION__` expands to 120 in a `#version 120` shader (stock yields 100 for every shader and still does for the others).
- Result (`dec07_glsl/probe_glp12_version120.txt`): `#version 120` shader compiles, links and renders the expected pixel; `#version 130` and `#version 100` still fail with the stock message; 110 baseline, no-version and nested-ifdef A/B/expr cases unchanged.

## #10 nested `#if`/`#ifdef` inside a skipped region (`_CPPelse`, part_002.c)
Mechanism (verified in the stock binary, `_CPPelse` 0x97b868b0): `addic. r18,r18,-1 ; bgt` after the endif atom, so with skipDepth 1 -> 0 (the `#endif` of a nested construct inside the skipped region) control falls into the "this closes the skip" path and `_CPPelse` returns early; the 3Dlabs reference tests `--depth < 0`. Second flaw: a `#else` seen inside a skipped nested construct sets the else-seen slot (`_ChkCorrectElseNesting`), the nested `#endif` in the skip path decrements the level counters without clearing it (the active-path `#endif` does), so a later construct at that depth can get a false "#else after a #else".
Fix: test `skipDepth < 0`; clear the else-seen slot in the nested-`#endif` skip path.
Probe results (`dec07_glsl/probe_glp12_only_version_nested_cases_before_fix.txt` = before, `probe_glp10_nested_ifdef_fixed.txt` = after):
| case | before | after |
|---|---|---|
| nested-ifdef-C (outer false, nested if/else/endif inside it, outer else taken) | compile FAILED "c undeclared" | pixel 255,0,255 OK |
| skip-nested-endif | FAILED | OK |
| skip-nested-else-after | FAILED | OK |
| skip-three-deep | FAILED | OK |
| nested-ifdef-A/B, nested-if-expr, skip-then-reuse-depth, elif-chain, 110 baseline, version 120 accept / 130,100 reject | OK | OK (unchanged) |
`else-after-else`: stock logs the error but still compiles (the probe now records this as stock behaviour); unchanged.

## #13 `matN(matM)` constructors (GLSL 1.20)
Changes (Userspace/libGLProgrammability/ppc):
- `TParseContext__constructorErrorCheck` (part_004.c): the "constructing matrix from matrix (reserved)" error is raised only unless the shader is `#version 120` and the constructor has exactly one argument (spec 5.4.2); the size checks ("too many arguments" / "not enough data") are skipped for the matrix-from-matrix case.
- `TParseContext__addConstructor` (part_005.c): a matN(matM) of constants is no longer folded by `removeChildNode`, which copies the argument's elements one by one (the matrix-from-scalars rule) and produced a wrong constant.
- New function `TPPStreamCompiler__constructMatrixResize` (part_012.c) called from `TPPStreamCompiler__construct`: per destination column an identity constant write for the lanes the source does not cover, then one masked move of the overlapping source column (or constant lanes when the source is a constant). Without it the stock element-wise path flattens the source matrix column-major (verified: first build with only the gate lifted gave pixel 128,0,0 for `mat3(mat4)` where 128,128,128 is correct).
Results (`dec07_glsl/probe_glp_matN_matM.txt`, redirect harness): mat3(mat4), mat4(mat3), mat2(mat4), mat2(mat3), mat4(mat2), mat3(mat2) with distinct matrix entries (off-diagonal, corner, padding lanes), a constant source `mat3(mat4(0.5))`, a function parameter source, and `mat3(mat3)` all give the expected pixels; `#version 110` still rejects the construct; `mat3(m, vec3)` (two arguments) is still rejected under 1.20. Non-matrix probe rows are identical to the previous image.
Not covered: uniform-sourced matrices (probe does not set uniforms yet), matrix arrays, matN(matM) inside constant-expression initialisers of globals.

## #20 implicit int -> float (GLSL 1.20)
`TIntermediate__addConversion` (part_003.c): for non-constructor ops, under `#version 120` (`_cpp+0x158`), a node of basic type int converts to a float target through the existing constructor conversion path (the 3Dlabs code returned 0 for any basic-type mismatch). Probe (`probe_glp_implicit_int_float.txt`): `float f = 1;` and `2 * 0.25` render correctly; `#version 110` still rejects; all other probe rows unchanged (diff of RESULT lines against the previous image is empty).
Function arguments (second step, `probe_glp_implicit_fnargs.txt`): `TParseContext__findFunction` retries under 1.20 through the new `TParseContext__findFunctionImplicit` (part_005.c): the symbol table is keyed by the mangled name `name(` + one segment per parameter (`f1;` float, `i1;` int, `vi3;` ivec3); the retry rewrites int scalar/vector segments to float, fewest changes first, and the yyparse call action (part_006.c, rule 14) then calls the new `TParseContext__convertImplicitCallArgs`, which runs `addConversion` on every int argument that meets a float parameter. The std::string layout matters: the character pointer of a TString object is at +4 (allocator at +0), so the mangled name of a TFunction is `*(function+0x48)`; a first build read `*(function+0x44)` and silently never matched (found by printing the name through the error log). Probe rows OK: user function `half_(1)`, builtins `max(0.5, 0)` and `pow(0.5, 2)`, mixed `f(1, 1)` and `f(1, 0.25)`, exact overload preferred over conversion (`f(int)` vs `f(float)`), `#version 110` still rejects all of them. GL feature suite (84 programs) identical to the previous image (summary column-equal, outputs identical).

## Regression: GL feature suite with the new libGLProgrammability (#12, #10, #13, #20)
Image `glpi1` (libGLProgrammability with all four changes) + GLDriver 2593a8cd + GLEngine p315b, redirect harness, `run_gl_feature_suite.sh`: 84 programs. Against the previous run (`ogl2_db2_gl`, GLEngine 64fe7bdf + GLDriver 5595339f) the only differences are the redirect path line in each output and `gl_feature_glsl_quirks_test` quirk 7 (stock asserts `#version 120` is rejected; now accepted, the intended #12 change). The test now flips that expectation under `GLSL_VERSION_120=1`; with it set the test passes (`quirks_120_expect.txt`). Summary: `glpi1_gl/summary.tsv`.
