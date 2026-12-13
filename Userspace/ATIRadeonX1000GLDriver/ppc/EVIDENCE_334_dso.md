# #334 - `_gld_atexit_shim` dso handle: fix gates (image `gld_dso334`, G5, 2026-12-13 00:2x)

Fix: commit "#334: _gld_atexit_shim takes the dso handle ... with dladdr" (`Tools/userspace/link_config/gld.json` `extra_c` only). Image built from that commit on main e1049364, build.rc 0 (`~/rung3/gld_dso334`). Baseline image: `gld_h23e0` (same tree minus the fix). Probe: `atexit_probe.c` (see also `evidence_332_atexit/`).

| gate | result |
|---|---|
| image diff vs h23e0 (`image_diff_classify.py`, `imgdiff_dso334_vs_h23e0.tsv`) | 3 functions differ: `_gld_atexit_shim` (SEMANTIC, 4 -> 32 insns, +2 calls: the dladdr path) and `arbProgramIrToText` / `gld_buildHardwareStateBuffer` (MOVES, identical instruction counts and calls; the same two rows appear in the h23e0-vs-hbase diff; cause not analysed here, no call or FP change) |
| `unload_test` (shim route) | `registered handler ran during dlclose` (HEAD h23e0: at exit) |
| order test (`unload_order_dso334.txt`) | dlclose: H3, H1 during dlclose, H4, H2 at exit = stock and the Nov 8 image; exit-only: H4 H3 H2 H1 |
| 25 fresh runs `atexit_probe init` with dlclose + exit (`series_dso334.txt`) | rc 0 in 25 of 25 (h23e0: rc 139 25 of 25); registration cost unchanged: 6 blocks / 6144 B, ~142 us |
| 86-program GL suite (`suite_summary_dso334.tsv`) | 86 programs, 0 fail-lines, 1 non-zero exit (`gl_feature_renderer_switch_test` rc 127, identical in the h23e0 run `suite_summary_h23e0.tsv`); after removing timestamps / pids / CFLog / redirect-path lines the outputs of 85 programs are byte-identical to the h23e0 run, the 86th differs only in bootstrap-port noise |
| F13 imp rows (`f13_run.log`; ledger retargeted to this image's nm, `led_dso334.tsv`: gld_compileILProgram, ilRewriteForTextureState, 600 trials) | unmasked and masked (FNFUZZ_MASKWORDS=c2c8): 0 differ, PASS. Controls: stock-copy PASS (2 uninformative), wrong-target ledger (`led_dso334_mismatch.tsv`) FAIL with 6 + 4 differing trials in both modes, as it must |
| GA / VA rebuilt at the same tree (`us_gava334`), `unload_test` + 25 runs dlclose+exit (`unload_gava*.txt`) | stock and rebuilt GA and VA: rc 0 in 25 of 25 each. The rebuilt GA/VA text has no `atexit` / `__cxa_atexit` reference at all (the stock crt registry is dropped, the corpus has no static-destructor registrations in them); the single registration seen during dlopen (flat namespace) is identical in stock and rebuilt, so it comes from a dependency, not the image. Nothing to fix there |
