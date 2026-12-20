# D40 dynamic check on the G5, Dec 20 (atlog, built `gcc -arch ppc -O1`, nice, load ~3; dlopen only, no swap)
Images: stock = /Library/ATIRadeonX1000-Rebuilt/stock/{gld,va,libGLProgrammability}; head3xx7 = ~/rung3/swap_head/head3xx7 (gld 20782dd9, va 9765732e, glprog 076704cf). Logs in this directory (out2; out1 was the first pass, before dso printing).
- GLDriver registrations: stock 253 (read from crt3's 253 malloc(0xc) entry copies: crt3 reaches libSystem through a pointer, so the interposer sees no stock REG lines) vs head3xx7 253 `__cxa_atexit` REG lines: identical sequence by ledger-row name, and equal to the static order list.
- head3xx7 dso handle: IMGBASE (the image header) for all 253.
- head3xx7 destructor runs: dlclose mode 253 RUN during dlclose, 0 deferred; exit mode 0 during dlclose, 253 at exit (+1 process-level atexit from a dependency, same fn in every image incl. stock).
- CONTROL (registration 57 swallowed): REG lines 253 but RUN during dlclose 252 -> the comparison on run counts detects it.
- VA, glprog: no image registrations in stock or head3xx7 (only the dependency's process-level atexit, 1 in all four).
- LIMITATION: stock destructor runs / stock dso cannot be observed by this interposer (crt3 bypass). Stock dlclose-runs-destructors with dso = image is the #334 result (evidence_334_dso.md); not re-measured here. Not claimed.

## Stock half (gdb-696 route, Dec 20)
dlprobe + stock.gdb (Tests/userspace/atlog/gdbroute; logs stock_close.txt / stock_exit.txt here): breakpoints on libSystem `___cxa_atexit` (0x90101fa0), on the stock image's `cxa_atexit_wrapper` (image+0x20f4) and on markers around init/dlclose.
- Stock registrations: 253 `__cxa_atexit(wrapper, entry, dso)` calls from crt3 with dso == the image base (relative 0 = image header); the destructor function in each entry, mapped to ledger rows, is the same sequence as the head3xx7 registration sequence (253/253).
- Stock destructor runs: close mode 253 wrapper runs during dlclose, none before; exit mode 253 runs at exit; the run order is the exact reverse of the registration order.
- Head3xx7 (atlog out2): 253 runs during dlclose in close mode (0 deferred), 253 at exit in exit mode, dso = IMGBASE, run order == reverse registration order (checked on the dlclose-phase RUN lines).
- Control: the registration-57-swallowed head3xx7 run has 252 runs (RESULT above); the same comparator on the stock list with one entry removed differs by construction.
=> registration set/order, dso handle, dlclose-time and exit-time behaviour identical stock vs head3xx7 for GLDriver; VA/glprog: no registrations either side. D40 DEVIATION-TESTED.
