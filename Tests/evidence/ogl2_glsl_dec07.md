# OpenGL 2.x backport: GLSL front-end (libGLProgrammability), Dec 7 2026
Probe: `Tests/gl/glsl_probe.c` (compile + link + render + read centre pixel). Runs through the redirect harness (nothing installed) with a rebuilt `libGLProgrammability.dylib` picked up through `DYLD_LIBRARY_PATH` (`~/rung3/final_eval/dyld_dir_<tag>` symlinks). Build the image with `Tools/userspace/build_glprog_image.sh G5 OUT`.
Baseline: the stock system driver and the rebuilt Dec 7 images (`2593a8cd`) give identical results on all 18 probe cases (`dec07_glsl/probe_stock_system.txt`).

## #12 `#version 120`  (corpus change in `_CPPversion`, `_InitCPPStruct`, `_ResetPreprocessor`, `__VERSION__` expansion; Userspace/libGLProgrammability/ppc/part_002.c)
- Stock: `if (atoi != 0x6e) error "Version number not supported by GL2"`.
- Change: accept 110 and 120 (Leopard's table `{110,120}` per #3), reject everything else with the same message; the accepted number is kept in a new field of the preprocessor struct (`_cpp+0x158`, allocation grown from 0x158 to 0x160 bytes, reset to 110 in `_ResetPreprocessor`, which runs per compile) so later per-construct gates (#13, #14) can read it; `__VERSION__` expands to 120 in a `#version 120` shader (stock yields 100 for every shader and still does for the others).
- Result (`dec07_glsl/probe_glp12_version120.txt`): `#version 120` shader compiles, links and renders the expected pixel; `#version 130` and `#version 100` still fail with the stock message; 110 baseline, no-version and nested-ifdef A/B/expr cases unchanged.
