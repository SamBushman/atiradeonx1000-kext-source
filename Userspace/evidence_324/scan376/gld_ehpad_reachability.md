# GLDriver eh_pad_* candidates (70): reachability claim with data (fork G, Dec 19)

Images: stock = /Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver (ppc slice), rebuilt = head GLDriver md5 1d4ef550.
Import lists: `gld_imports_stock_nm_u.txt`, `gld_imports_head66207bf2_nm_u.txt` (nm -u, full), `gld_imports_diff.txt` (diff stock -> rebuilt).

## Data
* C++ exception machinery imported by the **stock** GLDriver: `__Unwind_Resume`, `___cxa_guard_acquire/release`, `___cxa_pure_virtual`, `___gxx_personality_v0`.
  Rebuilt: `__Unwind_Resume`, `___cxa_atexit` (libSystem), `___cxa_guard_acquire/release`, `___cxa_pure_virtual`.
* **Neither image imports** `__cxa_throw`, `__cxa_allocate_exception`, `__cxa_begin_catch`, `__cxa_end_catch`, `operator new` (`__Znwm/__Znaj`), `std::terminate`. `otool -tv` of both ppc images: 0 references to begin_catch/throw/allocate_exception, 0 direct `__Unwind_Resume` calls outside the stubs. So **no GLDriver function throws and none installs a C++ catch frame** (a catch needs `__cxa_begin_catch`).
* `__Unwind_Resume` is the cleanup-pad epilogue: it is reached only from a landing pad, and a landing pad is entered only by the unwinder (stock: via `___gxx_personality_v0` and the LSDA in `__gcc_except_tab`, 0x53f9 bytes).
* The unwinder can reach a GLDriver frame only if a callee throws: GLDriver's callees that can throw are the libGLProgrammability entry points (stock glprog imports `operator new` from libstdc++, so a failing allocation can raise `bad_alloc`). Stock glprog imports neither `__cxa_begin_catch` nor the personality; stock GLEngine and GA import neither. A cleanup pad also only runs if some outer frame has a matching C++ catch (phase 1 must find a handler) — none of GLDriver, glprog, GLEngine, GA has one. So the pads run only if an application above libGL installs a C++ catch AND glprog's `operator new` fails (out of memory) mid-call.
* The 343 rows (and every harness in this scan) never fail an allocation, so no pad is entered; that is the reason in `gld_ehpad_candidates.tsv`. It is "not reachable in the tested configuration", not "dead code".

## The stock and rebuilt import sets are NOT identical (`gld_imports_diff.txt`)
stock-only: `___gxx_personality_v0`, `__keymgr_get_and_lock_processwide_ptr`, `__keymgr_set_and_unlock_processwide_ptr`, `_dlopen`, `_dlsym`.
rebuilt-only: `___cxa_atexit`, `_dladdr`, `_strncpy`.
None of the differences can raise an exception. The rebuilt image carries no `__eh_frame`/personality (documented as D35, issue #356, closed, 13 pad rows DEVIATION-TESTED unobservable): the only exception source is `bad_alloc` from glprog's `operator new` under allocation failure, and frames above GLDriver (GLEngine, libGL, GA, VA) have no unwind data in either image, so phase 1 finds no handler and both stock and rebuilt end in terminate without running any pad. (My earlier statement in the first revision of this note that stock would run its pads with an application catch is superseded by #356's analysis: an application catch cannot be reached through the unwind-data-less GLEngine/libGL frames.)
