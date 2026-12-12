# #181 final run on the k325 tree (fork G, Dec 11 19:12-20:40)

Tree: origin/main 7851ee80. Images (G5 ~/rung3): head `us_7851ee80` (install form md5 ecbb10b646be655ceec614b230e7d210 = fork E's k325 install image; sbs md5 6e3363fe...), instrumented `us_bb78f40d` (COVERAGE=1, empty commit on the same tree),
control `us_9155dfb2` (the same tree with the glprog parts of the #23/#26 backports reverse-applied; patch = head->rev diff of extra_decls.h, part_010/011/027).
The head sbs md5 differs from k325's sbs `1bde4a10...` ONLY by the embedded install path: 170 differing bytes, all at file offsets 24..1374 (mach header + load commands; `__text` starts at 2096), `otool -tV` (first line removed) and `__DATA,__data` identical.
Harness: `fnfuzz` = fnfuzz_F (md5 5069e161...), 12 trials, one process at a time, G5 load <5. Scripts: `final_k325b.sh` (fnfuzz), `cov_k.sh` (coverage runs).

* `suite.log`, `g_*.log`: glsl_test A-D variants, stock vs head / stock vs control / head vs instrumented; `glprog_test.out`, `interp_*.out`: PASS.
* `fnfuzz_summary.txt`: every DIFF row and RESULT of head, stock-copy control (ledger rebuilt column = stock address) and known-bad control (instrumented image) for rz/plain/ctx/imp.
* `coverage_runs_summary.txt`: runs that fed the regenerated coverage table (`../../test_coverage.tsv`, `../../coverage_unreached.tsv`; union of glsl 141/403/79 L3+L2 with GT_API, glsl_prog sets L3-L0, glprog_test, interp tests, fnfuzz x4 on the instrumented image, direct test, OOM experiments (`reach/oom_test7.c`, run as `oom_test7k lib bad|logic` under DYLD_INSERT_LIBRARIES=oom_malloc.dylib), matrix-field probes).
