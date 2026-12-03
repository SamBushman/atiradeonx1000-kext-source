# Live evaluation, Dec 2 2026 (HEAD 9e87623c) - summary

Evidence on the dev machine: `~/g5logs/final_eval/dec02/live/` (manifest.txt, arm logs, GL suite and perf outputs, audit dumps); on the G5: `~/rung3/final_eval`, `~/rung3/live310`.

| Arm | Environment | Loaded-image proof | Interface compare (normal / deep) | GL feature suite |
|---|---|---|---|---|
| STOCK | stock kext + stock userspace | libGL/libGLProgrammability from /System | IDENTICAL / IDENTICAL | 3 of 84 non-zero (accum, pointsprite, texturelod_range: stock behaviour) |
| U | stock kext + rebuilt GLDriver (redirect) + rebuilt libGL/libGLProgrammability (DYLD_LIBRARY_PATH) | dyld_dir images mapped, 111 redirects | IDENTICAL / IDENTICAL | accum, pointsprite, texturelod_range now PASS (intended fixes); 3 other outputs differ only in printed addresses |
| K | rebuilt kext (hot-swap, md5 3b06271a...) + stock userspace | kextstat index 97, stock libs | IDENTICAL / leak-check instance counts only (hot-swap state) | same as STOCK |
| KU | rebuilt kext + rebuilt userspace | kext 97, rebuilt libs, 111 redirects | IDENTICAL / leak-check counts only | same as U |

No panic (panic.log size unchanged at 243419 bytes). The opcode battery's Godot step launched Godot directly from ssh and exits immediately (not counted; Phase 3 uses the Terminal method). Perf: U single pass 2-5 % slower than stock with GLD_REDIRECT_LOG set (known 6-10 % logging cost, #232); interleaved Phase 5 run decides.

Rebuilt GLEngine live (GLD_REDIRECT_MAP): crashes on the first glVertex2f in every program (#311, implicit r8 cursor argument of the runtime-generated vertex functions). `issue310_uniformmatrix4_list_test.c` is valid (stock GLEngine: 0 immediate mismatches, 136 list mismatches); `clipvarray_hash_test.c` is the clipped-draw comparison. Both wait for #311.
