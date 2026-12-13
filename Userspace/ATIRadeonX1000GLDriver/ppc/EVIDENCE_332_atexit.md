# #332 - function-static destructor registration (`Compiler__initStaticLocals`): stock private registry vs rebuilt `_gld_atexit_shim`

Measured on the G5 (Tiger, 2026-12-12 23:3x), one fresh process per run, images: stock `~/rung3/stock_copy_gld` (ppc slice), rebuilt HEAD `~/rung3/gld_h23e0/gld_link/ATIRadeonX1000GLDriver_renamed`
(image built from f92dad71's tree with #315's default code model), rebuilt "installed" `/Library/ATIRadeonX1000-Rebuilt/rebuilt/gld_ATIRadeonX1000GLDriver` (Nov 8, before #315).
Tools in `evidence_332_atexit/`: `atexit_probe.c` (init / order modes), `order_static.py`, `Tests/userspace/unload_test.c` (unchanged). No corpus code was changed.

## 0. Corrections to earlier statements
* The stock `Compiler__initStaticLocals` has **253** registrations (253 `bl 0x2748`, 253 `___cxa_guard_acquire`, 253 `___cxa_guard_release`). The earlier "252" came from a truncated disassembly file
  (`initstatic_stock.dis` stops at 0x11e668; the last registration is at 0x11e698). Rebuilt: 253 `atexit(...)` calls. The registration SEQUENCE is identical (section 2).
* F's `emutls_key` label for the stock's `malloc(0xc)` is wrong. They are the stock registry's own entry copies (`atexit_common`, `malloc(0xc)`, then `__cxa_atexit(cxa_atexit_wrapper, copy, dso)` in libSystem).
* My earlier statement "stock: malloc 0xc per registration, rebuilt: malloc 0x208" was incomplete: BOTH images end in libSystem's `__cxa_atexit`, which allocates its 0x208-byte chunks (32 entries each, 7 chunks for 253 entries) in both. The stock additionally allocates its own 253 x 0xc entry copies.

## 1. Mechanism (static, `part_000.c` = the stock crt registry transcription, and the stock disassembly)
Stock `atexit` (0x2748) -> `atexit_common` (0x23a8) -> `get_globals` (0x1b34): the process-wide state is `__keymgr_get_and_lock_processwide_ptr(14)` (a `calloc(0x14)` struct: +2 running flag,
+3 mode, +4 private list, +8 `__cxa_atexit`, +0xc `__cxa_finalize`, +0x10 `atexit`; found with `dlopen(libSystem, RTLD_NOLOAD)` + `dlsym`). On Tiger `check_cxa_atexit` selects mode 2: every registration is
`entryCopy = malloc(0xc)` (function, kind, argument), then libSystem's `__cxa_atexit(cxa_atexit_wrapper, entryCopy, dsoHandle)`; at finalize the wrapper locks the keymgr state again, calls the function and runs
`run_routines`. The rebuilt `_gld_atexit_shim` is `__cxa_atexit((void(*)(void*))f, 0, &__mh_bundle_header)` straight into libSystem (issue #69 criterion 3). Both are therefore libSystem registrations with the image
as owner, finalized LIFO by libSystem; the stock adds a copy, a wrapper and keymgr lock/unlock round trips per registration.

## 2. Destructor order (static + measured)
* Static: `order_static.py` extracts the 253 `atexit` argument addresses of the stock function (`addis r3,r31 / addi r3,r3 / bl 0x2748`, r31 = 0x115fa8), maps them to corpus names, and compares with the 253
  `atexit(X)` calls of `part_036.c`: **253 of 253 positions identical** (`order_static.out`, `stock_order.txt`, `rebuilt_order.txt`), same set.
* Measured (`order_runs.txt`: four handlers, shim H1, libSystem atexit H2, shim H3, libSystem atexit H4): stock `dlclose` runs H3 then H1 (the shim's handlers, LIFO), exit runs H4 then H2; the Nov 8 rebuilt image
  prints exactly the same sequence; without `dlclose` all four run at exit LIFO H4 H3 H2 H1 in both. Interleaving with the application's own `atexit` handlers is the same in both (one libSystem registry).
  **The HEAD image differs in WHEN, not in order**: see section 5 (its handlers are not owned by the image).

## 3. Cost of the registration phase (`atexit_probe init`, 25 fresh processes per image, mach_absolute_time around the single call to `Compiler__initStaticLocals`)
| image | init call, us (min / median / mean / max) | mallocs in the call | bytes requested | `malloc_zone_statistics` delta (blocks / bytes in use) | dlclose, us (median) |
|---|---|---|---|---|---|
| stock | 349 / **381** / 399 / 671 | 261 malloc + 1 calloc (253 x 0xc, 7 x 0x208, 1 x 0x3c, calloc 0x14) | 6756 | **261 / 10288** | 291 |
| rebuilt, installed Nov 8 | 136 / **141** / 147 / 238 | 7 x 0x208 | 3640 | **6 / 6144** | 1928 |
| rebuilt HEAD (h23e0) | 131 / **142** / 145 / 178 | 7 x 0x208 | 3640 | **6 / 6144** | 1827 (dtors NOT run, section 5) |
The very first run of the stock in a cold cache took 167 ms (page-in of the 34 KB function and the dyld binding of its stubs); all numbers above are warm repeats. The stock registers 253 handlers in ~0.38 ms,
the rebuilt in ~0.14 ms (2.7x faster); the stock uses 4144 more bytes in 255 more blocks (253 x 16-byte malloc(0xc) chunks + the keymgr struct + 0x3c). The rebuilt `dlclose` is slower than the stock's by
~1.6 ms in a fixed cost that is not the registry (the HEAD image runs no destructors at dlclose and costs the same); not investigated further. Absolute cost is negligible in both (once per process).

## 4. Keymgr key 14 shared between images (static, `get_globals`/`atexit_common`)
The key-14 struct is created by the FIRST stock-crt image that registers (`calloc(0x14)`, mode byte decided once by `check_cxa_atexit`) and reused by every later image; this is the intended design: all images
that statically link this crt registry (GLDriver, GLEngine, GA, VA, libGLProgrammability) share one state. A second COPY of the stock image (hot-swap of two stock GLDriver bundles) would
 * reuse the same struct (same layout, same mode), register its own entries with its own dso handle - no collision;
 * serialise on the keymgr lock held between `get_and_lock` and `set_and_unlock` (taken around each registration and around each finalize wrapper call; a destructor that registers or exits from another thread waits);
 * share the `running` flag at +2 (set by the first wrapper while a handler runs): a registration made from inside a handler goes to the private list (mode checks at `atexit_common`), not to libSystem.
A rebuilt image never touches key 14 (its shim calls libSystem directly), so stock + rebuilt in one process cannot collide in the registry. What a different-layout key-14 owner would break: any other image
that stores its own struct under key 14 (not present here; Apple's libgcc crt uses this same layout).

## 5. FINDING: the HEAD rebuilt `_gld_atexit_shim` passes dso handle 0 (regression of #69 criterion 3, introduced by #315's code model)
`unload_runs.txt` (`Tests/userspace/unload_test`, registration through the image's own shim, then `dlclose`):
| image | handler runs |
|---|---|
| stock | **during dlclose** |
| rebuilt installed (Nov 8, built `-fPIC`-style: `lwz r5,0xb438(r5)` = non-lazy pointer to `__mh_bundle_header`) | **during dlclose** |
| rebuilt HEAD (`lis r5,__mh_bundle_header; addi r5,r5,__mh_bundle_header` = absolute 0) | **at exit** (after the image is unmapped) |
`shim_dis_head.txt` / `shim_dis_inst.txt` show the two instruction sequences. `build_gld_image.sh` sets `LINK_PIC=-fno-pic -mno-dynamic-no-pic` by default since 71e3a6a2 (#315, 2026-12-06); under that model the extern
`gld_mach_header asm("__mh_bundle_header")` in `gld.json`'s `extra_c` compiles to an absolute address that the link resolves to 0 (nm: `__mh_bundle_header` at 00000000) and nothing slides it, so
`__cxa_atexit(f, 0, 0)`: the registrations belong to no image. `unload_test ... dso 0x64b0` (the real header as handle) on the same HEAD image runs the handler during dlclose, so the contract itself is right.
Consequence measured with the real 253 destructors (`series_head_close.txt`): `atexit_probe init` with `dlclose` and normal exit ends **rc 139 (SIGSEGV) in `__cxa_finalize` at exit in 25 of 25 runs** (calling a destructor
inside the unmapped image, pc 0x52f2d8); stock and the Nov 8 image: rc 0 in 25 of 25. With the image left mapped (`noclose`) the HEAD image exits cleanly (rc 0, 25 of 25).
Not a problem while the renderer bundle is never unloaded (the normal case), but it is exactly the dangling-call defect #69 fixed, and `unload_test`'s documented expected result no longer holds on current builds.
Proposed fix (not applied): take the header at run time instead of a link-time absolute, e.g. in `extra_c`: `Dl_info d; dladdr((void *)gld_atexit_shim, &d);` and pass `d.dli_fbase` (cache it in a static), or force the access through a PIC
non-lazy pointer for this one symbol. Verification = `unload_test` (handler during dlclose) + `atexit_probe init` with dlclose rc 0, on a rebuilt image. Needs its own issue (a Phase R defect; #69 stays closed).

## 6. Trade-off summary (system `__cxa_atexit` direct vs the stock's private registry on top of it)
| | stock registry | rebuilt shim |
|---|---|---|
| dlclose runs the image's destructors | yes | yes if the dso handle is the header (Nov 8 image); **NO on HEAD (section 5)** |
| destructor order | LIFO, same 253-call sequence | identical sequence and LIFO |
| registration cost (253 calls) | ~381 us, 261 allocations, +10288 B | ~142 us, 7 allocations, +6144 B |
| shared process state | keymgr key 14 (shared with other stock-crt images, lock held per call) | none |
| re-entrancy | wrapper takes the keymgr lock around every handler, tracks `running` | libSystem's own |
| effect on the #332 digest | 253 extra 16-byte chunks + keymgr/dlopen/dlsym allocations shift every later heap address | none of those |
The remaining #332 divergence is therefore a heap-history difference of 4144 B / 255 blocks created by the stock's private layer; matching it would mean re-adding that layer (keymgr + wrapper), which is dropped
as toolchain code on purpose (`link_corpus.py` `toolchain_addr_ranges`). Not proven here: that these 255 blocks are the whole cause of the six words of trial 150 (only that the allocation counts/sizes differ by exactly that).
