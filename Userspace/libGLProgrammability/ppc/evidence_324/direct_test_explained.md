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

## Expectation list in the test (added 11:2x)
`Tests/userspace/glprog_direct_test.c` now carries `expected_diff[]` (11 exact `diff stock rebuilt` lines, groups G1 #23+#26 / G2 #15+#24, each citing its commit and control image). It prints `PASS-with-expected-diffs (N expected-backport diff lines, 0 unexpected)` and FAILS on any other diff line or exit-status difference.
G5 runs: stock/stock = identical PASS; baseline = PASS-with-expected-diffs (11, 0); v15 = PASS-with-expected-diffs (11, 0).
Negative test: same source with one expected line removed (`> 17: u.m`) -> `UNEXPECTED DIFF LINE: > 17:  ("u.m" ...)`, `10 expected, 1 unexpected`, RESULT: FAIL.

## Criterion statement (issue #324 "Success criteria" item 3, literal)
"3. A COVERAGE=1 image of each corpus runs its differential suite with the same outputs as the non-instrumented image."
glprog's differential suite includes the direct test. Met for glprog when the COVERAGE twin (us_aa28d05f) gives the same direct output as the non-instrumented image (cov15/direct byte-identical to baseline output) and both differ from stock only by the expected list above (0 unexpected). The expectation list exists in the test.

## Criterion 3 per corpus (11:07)
New binary on the v15 COVERAGE twin us_aa28d05f: PASS-with-expected-diffs (11 expected, 0 unexpected); rebuilt output byte-identical (`cmp`) to the non-instrumented v15 output.
| corpus | COVERAGE=1 image | differential result |
|---|---|---|
| glprog | yes (us_aa28d05f) | suite/covlv/prog results as reported for v15; direct test PASS (above) |
| GLEngine | not built for v16 | not run |
| GLDriver | not built | not run |
| GA | not built | not run |
| VA | not built | not run |
| libGL | not built | not run |
Criterion 3 is therefore met for glprog only.
