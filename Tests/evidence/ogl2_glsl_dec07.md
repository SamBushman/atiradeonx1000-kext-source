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
