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

## Criterion 4, literally: every difference outside the shim is a constant address shift (added 2026-12-13)
`dis_*.txt` = `otool -tV` of the two images; `global_shift.py` pairs every function by label, every instruction line by position, resolves symbol operands to their `nm` addresses (numbers next to a symbol are compared as lo16 of that address) and accepts a differing line only if every operand changed by one of the stated constants (a `lis` hi16 operand may change by 1: carry of the lo16 half). `movesdiff2.py` does the same for named functions. Outputs: `shift_dso334_vs_h23e0.txt`.

Cause of the shift: the text is laid out right-aligned in `__TEXT` (the segment end / `__cstring` at 0x1c9e78 did not move). The fix grows the shim 4 -> 32 insns (+0x70: `__text` size 0x1c80b8 -> 0x1c8128; shim 0x1c4a30 -> 0x1c49a0) and adds one `dladdr` stub (`__picsymbolstub1` 0xaa0 -> 0xac0, +0x20). Text is placed right-aligned against the stubs, which start 0x20 earlier (the extra stub): functions AFTER the shim move by -0x20; `__text` itself starts 0x90 earlier (0x1320 -> 0x1290: shim +0x70 and stub +0x20), so every function BEFORE the shim (and the shim's own start) moves by -0x90. Measured over the 4469 text symbols: delta -0x90 (before the shim) or -0x20 (after it), nothing else.

| scope | lines | differing | explained by the constant shift | unexplained |
|---|---|---|---|---|
| whole image, 4469 functions except the shim (2542 functions contain a differing line) | 466986 | 50329 | **50329** | **0** |
| `arbProgramIrToText` | 7524 | 1118 (branch targets, lo16 offsets, all -0x90) | 1118 | 0 |
| `gld_buildHardwareStateBuffer` | 56 | 8 = 1 branch + 4 `addi` lo16 + 3 `lis` hi16 | 8 (all -0x90: addresses 0x28010 -> 0x27f80, 0x28020 -> 0x27f90, 0x27fa0 -> 0x27f10, 0x28000 -> 0x27f70; the 3 `lis r,3 -> lis r,2` are the hi16 carry of the first, second and fourth, because those addresses sit just above 0x28000 where the sign-extended lo16 borrows) | 0 |
(3 crt-stub lines in `dyld_stub_binding_helper` / `__dyld_func_lookup` show +0x90: pc-relative reach into the `__la_symbol_ptr` data that did not move while the text did - also a constant.)
Why the classifier lists only these two: `image_diff_classify.py` masks every number of three or more hex digits and every symbol, so a shifted branch target / offset is invisible. Only lines whose masked form changes survive: `arbProgramIrToText` has exactly ONE (`addi r2,r2,0x11c -> 0x8c`: three digits become two) and `gld_buildHardwareStateBuffer` three (`lis` hi16 3 -> 2). The other 2540 functions with shifted operands differ in raw text but not after masking. The shim is the only function whose instruction sequence changed.
