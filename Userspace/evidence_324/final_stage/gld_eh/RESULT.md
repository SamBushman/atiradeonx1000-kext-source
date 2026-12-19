# GLDriver rebuilt has no EH unwind data (#356): observability analysis

Static only (stock images, otool/nm/lsda.py). Nothing was run on the G5.

## Facts
1. Stock GLDriver LSDA (`gld_stock_lsda.tsv`, from `Tools/userspace/lsda.py`): 720 cleanup call sites, 832 no-handler, 0 catch (action>0).
2. GLDriver undefined symbols: no operator new, `__cxa_throw`, `__cxa_allocate_exception`, `__cxa_begin_catch`; only `__ZdlPv`, `__Unwind_Resume`, `___gxx_personality_v0`, `___cxa_pure_virtual`, `___cxa_guard_*`, plus CF/IOKit/libc/libm/dlopen. GLDriver cannot start an exception.
3. (a) GLDriver -> libGLProgrammability: exactly 5 imports (`_glpPPShaderLinearize`, `_glpFreePPShaderLinearize`, `_glpPPShaderToProgram`, `_glpFreePPShaderToProgram`, `_glpUniformToFloat`). All call sites (stock GLDriver 0x2616c, 0x26598, 0x265b4, 0x3ba20, 0x3dc58, free sites 0x25c2c/0x25c44/...) pass ints and data pointers; no function pointer is passed.
4. libGLProgrammability's only dependency is libSystem (`otool -L`), so it has no symbol path to GLDriver (no callback by name).
5. Static call graph from the 5 exports (`glprog_reach.py`, output `glprog_reachable_from_gld_imports.txt`): 276 functions, external callees only libc/libm (`_malloc _free _calloc _realloc _mem* _str* _sprintf _strtol` and math). No EH-ish symbol (`throw`, `cxa`, `Unwind`, `terminate`, `_Znw`) is reachable: no exception can be raised in this subgraph. Indirect calls (bctrl) in it are the in-library handler/hash tables (listed in the output); none can target GLDriver because glprog is never given a GLDriver function address (fact 3).
6. GLEngine, libGL, GA, VA have no `__eh_frame`/`__gcc_except_tab`.
7. (b) With no thrower there is no unwind to observe. For completeness, libgcc `unwind-dw2.c` `uw_frame_state_for`: if no FDE is found for a frame (and no MD fallback applies) it returns `_URC_END_OF_STACK`, so phase 1 of `_Unwind_RaiseException` finds no handler and `__cxa_throw` calls `std::terminate`; phase 2 (cleanups) never runs. Source reference, not a run.

## Conclusion
The absence of `__eh_frame`/pads in the rebuilt GLDriver is unobservable: there is no throw source in or below GLDriver (GLDriver itself, its 5 glprog exports' reachable code, libc/libm/CF/IOKit) and no catch clause in or above it (0 in GLDriver; none of the upper images has unwind data). Cleanup pads in stock only run when an exception passes through GLDriver frames, which cannot happen.

## What would invalidate this
- A catch clause (action>0) or a throw source (operator new / `__cxa_throw` / `__cxa_allocate_exception`) appearing in GLDriver, or code above it carrying unwind data and a catch.
- glprog gaining a path that throws and calls back into GLDriver, or GLDriver passing glprog a function pointer.
- A re-decompile of stock GLDriver showing exception-throwing library calls through indirect/lazy imports not in `nm -u`.
