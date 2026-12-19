# Import audit across the six rebuilt images (fork G, Dec 19; static, offline except `nm -m`/`otool -tV` run on the G5)

Method: `nm -m` of the stock (`/Library/ATIRadeonX1000-Rebuilt/stock/*`) and rebuilt head354 images (`~/rung3/swap_head/head354/*`): (1) rebuilt `(undefined ...)` externals that the stock DEFINES in-image (names; works for glprog, whose stock keeps its nlist); (2) rebuilt undefined externals not in the stock's undefined set; (3) rebuilt imports matched against the stock ledger's function names (modulo `_<addr>` suffix), for all six corpora. Bind-opcode / weak-binding differences were NOT compared.

| image | rebuilt imports not in stock | stock in-image symbol imported by rebuilt |
|---|---|---|
| libGLProgrammability | none | `___cxa_call_unexpected`, `___cxa_rethrow` (from libstdc++): #357, fixed on glprog-cxa-imports-fix (cd44c074) |
| GLEngine, libGL, VA | none | none |
| GLDriver | `___cxa_atexit`, `_dladdr`, `_strncpy` | see below |
| GA | `_printf` | see below |

## Per import (GLDriver / GA; stock images are stripped, so the stock side is read from `otool -tV` and the ledger)

1. **GLDriver `___cxa_atexit` (+ `_dladdr`)** - one call site each, in `_gld_atexit_shim` (hand code in `link_config/gld.json` `extra_c`; head354 0x1c49fc / 0x1c49d0), called 253 times from `Compiler__initStaticLocals`. Stock: in-image crt registry (`atexit` 0x2748 -> `atexit_common` 0x23a8 -> `get_globals` 0x1b34, keymgr state, one `malloc(0xc)` entry copy per registration, then libSystem `__cxa_atexit(cxa_atexit_wrapper, copy, dso)`). Classification: **behavioural difference, already analysed and documented**: #332 (heap history; closed), #334 (dso handle via `dladdr`; fixed, evidence `EVIDENCE_332_atexit.md`, `EVIDENCE_334_dso.md`): destructor order identical (253/253 positions), dlclose/exit behaviour equal in 25/25 runs; the difference is the stock's extra private copies and keymgr round trips. Rows containing the sites: `Compiler__initStaticLocals` (and the hand shim, which has no stock row). No new issue.
2. **GLDriver `_strncpy`** - 13 sites in `psnFormatRgbSource`, `psnFormatAlphaSource`, `psDisasmFormatRgbSource`, `psDisasmFormatAlphaSource`, `vsDisasmDestOperand`, `vsdisPrintOutputMapping` (part_018.c: `builtin_strncpy(dst,"0.0"|"1.0"|"0.5"|"???"|"[a0"|"[i0"|"xyzw",4)`; `link_config/gld.json` label_overrides `builtin_strncpy -> _strncpy`). Stock: no call; gcc inlined the 4-byte constant copy (`lis r0,0x302e` ... `stw`; e.g. psnFormatRgbSource 0xd0674/0xd0684/0xd0694/0xd06f4: 0x302e/0x312e/0x302e/0x3f3f). Classification: **equivalent substitution** (libc `strncpy(dst, s, 4)` with `strlen(s) <= 4` writes exactly the same 4 bytes as the stock `stw`, including the NUL for the 3-char strings, and no extra padding). Only visible to an import interposer as one extra call.
3. **GA `_printf`** - one call site, `__Start` (stock 0x2690, head354 0x30c4: `printf("Unusual class (%s)\n", className)` when the display's accelerator does not conform to `ATIRadeonX1000`). Stock calls its in-image `_printf$LDBLStub` (0xc89c: resolves `printf` via `___stub_getrealaddr` and jumps; Apple's long-double compat stub); the corpus has the stub as a function too (part_001.c) but calls `_printf` directly. Classification: **equivalent substitution** for this call (the format has no long double; the stock stub forwards to the system printf). Reachable only on a non-ATIRadeonX1000 accelerator.

Result: no new rebuilt-kext-defect issue from these four; 1 is a known documented deviation (#332/#334), 2 and 3 are equivalent substitutions.
