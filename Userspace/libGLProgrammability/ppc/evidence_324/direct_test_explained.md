# glprog_direct_test FAIL explained (#324, 2026-12-12 ~11:10)

Runs (G5, single process, load ~7): `glprog_direct_test STOCK IMAGE dir`
| image | result |
|---|---|
| stock vs stock (control) | identical, PASS |
| baseline us_54110ae8 (pre-#324) | DIFFERENT, 11 diff lines |
| v15 us_b1736b1c | DIFFERENT, byte-identical rebuilt.txt to baseline (`cmp` equal) |
| v15 COVERAGE twin us_aa28d05f | same as baseline (cov15/direct) |
So the difference is pre-existing and unchanged by #324 (r3 fixes add 0 differences).

Cause (already attributed by g181 controls, ctl_c1..c4/ctl_head under ~/rung3/g181, attribution/attrib.py):
* extra `gl__CompilerTemp1_GL_FLOAT` (source 0, level 3): OpenGL2 #23 (d1d95cb8, copy call return value to a temporary, part_011.c) + #26 (d9e9a761, caller temps no longer share slots with callee temps, TemporaryAllocator__getTemporary, part_010.c) jointly; ctl_c1/c2/c3 (either reverted) do not have it.
* `PP_BIND_PARAM_PROGRAM_LOCAL:0 ("u.a")` and `u.a/u.b/u.m` reordering (source 1): OpenGL2 #15/#24 (157e1347, a61388b1: members of uniform structures are reported uniforms; part_027.c, gl2_isReportedUniform etc.); ctl_c4 (c1 + that reverted) = DIRECT identical, PASS.
These are intentional backport features (test source comment says so); stock lacks them by design. Not a rebuilt-code defect, not a harness artefact, not an r3 effect.
