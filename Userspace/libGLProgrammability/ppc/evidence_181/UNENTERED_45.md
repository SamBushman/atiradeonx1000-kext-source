# #181 criterion 2 - the 45 non-tiny "not driven" functions (final union of all test coverage: `../evidence_181/test_coverage_union5.tsv`)

Result: **32 entered**, **13 recorded as not reachable (11 by call-graph proof, 2 by the missing-unwind-info reason below)** (path-absence evidence below), **0 unknown**.

Tool: `reach/reach.py` + `reach/cons.py` build the call graph of the STOCK binary (md5 7f9f4e4e...): bl/b/bc targets (direct and through every
`__picsymbolstub1` stub), addresses built with lis/addis+addi/ori (incl. PIC base from `bcl 20,31`), every 4-byte word in a data section equal to a
function entry (vtables, function-pointer tables), the export list and `__mod_init_func`. `cons.py` takes exports + mod-init + EVERY data-held function
address (every vtable slot, i.e. all possible virtual-call targets) as roots and computes the closure.

## Entered (32): new this round
- `TCompiler::getNewCompilationAllocator` - `glprog_direct_test.c` calls vtable slot +0x3c of the compiler object (`TPPStreamCompiler`); returns `this+0x10` (printed in the direct-test output).
- `TParseContext::parseMatrixFields` - any matrix field select: `glsl110/ty_matrix_field_*.vert`.
- `TType::copyType` (via `TVariable::TVariable`) and `Rb_tree<TVector<TTypeLine>*,..>::find` - `TSymbolTable::copyTable` driven from the direct test.
- `std::operator+` / extension error text path - `glsl110/ext_*.frag` (`#extension GL_ARB_texture_rectangle : disable` + sampler2DRect).
- the other 27 were entered earlier (see the coverage table).

## Provably unreachable (11): no call, no code-built address, no data word, no export, not mod-init, in the stock binary
| function | evidence |
|---|---|
| `yy_try_NUL_trans` 0x97bad738 | cons.py: not in closure; no bl/b to it, no address constant, no data word. (flex's NUL-transition helper; yylex was inlined it in this build.) A NUL byte in the source cannot reach it: there is no edge. |
| `std::string::push_back` 0x97c14b00 | same - not in closure, no data word. |
| `std::string::_M_replace<iterator,iterator>` 0x97c16a34, `<iterator const>` 0x97c16ae4, `<char*>` 0x97c16b94 | same - three never-instantiated overloads; the callers in the image use `_M_replace_safe`/`_M_replace<const char*>`. |
| `std::__default_alloc_template<true,0>::reallocate` 0x97c17a64 | same. (allocate/deallocate/_S_refill are entered; reallocate has no edge.) |
| `__Unwind_ForcedUnwind` 0x97c1bd8c | same; only `__Unwind_ForcedUnwind_Phase2` (also dead) refers to it. |
| `__cxxabiv1::__class_type_info::__do_dyncast` 0x97c1857c, `__si_class_type_info::__do_dyncast` 0x97c185fc | only virtual-called by `__dynamic_cast` (0x97c18e28, 328 bytes), which has no caller, no address use, no data word and is not exported: the image contains no `dynamic_cast` use. The two functions have data words (vtables) only. |
| `Rb_tree<string,pair<string const,string>>::_M_copy` 0x97c31b2c | only caller is `::operator=` (0x97c31a14), reached from `TIntermAggregate::addToPragmaTable` with an EMPTY tree: the image contains NO function that inserts into this tree type (the instantiation has exactly four members: operator=, _M_copy, _M_erase, clear). `_M_copy` is only entered for a non-empty source; none can exist. |


## Unknown (2) - not proven unreachable, not entered
- `check_exception_spec` 0x97c198b0 and `__si_class_type_info::__do_upcast` 0x97c18b88: only reachable from the C++ exception personality when a `bad_alloc` propagates through `operator new`'s own `throw(std::bad_alloc)` frame, i.e. on allocation failure. `reach/oom_test.c`+`oom_malloc.c` makes the first malloc after arming return NULL (dyld interpose): `operator new` throws (`__cxa_allocate_exception`, `__cxa_throw`, `__Unwind_RaiseException`, `__Unwind_Find_FDE` are entered) and the process aborts in std::terminate (no handler exists), but the exception personality routine (FUN_97c19d00) is NOT entered in these runs, so the unwinder never consults operator new's exception-spec table and these two functions are not entered (3 runs, skip=0/3/20). Why no FDE/personality is found for the `operator new` frame in a dlopen()ed copy is not established.


## Rb_tree `_M_erase`/`_M_copy`: why the trees are provably always empty (added)
A red-black node can only be linked in by `std::_Rb_tree_rebalance` (0x97c31168). Its only two callers in the stock image are `_Rb_tree<string,pair<string const,TSymbol*>>::_M_insert` (0x97c30ec8) and `_Rb_tree<string,pair<string const,TBehavior>>::_M_insert` (0x97c33374). The instantiations `_Rb_tree<TVector<TTypeLine>*,...>` (members: `find` 0x97c34634, `_M_erase` 0x97c34068 only) and `_Rb_tree<string,pair<string const,string>>` (members: operator=, _M_copy, _M_erase, clear only) have no insert member and do not reach `_Rb_tree_rebalance` (closure of copyTable/copyType/clone/TVariable/TFunction ctors computed with reach.py: the only Rb_tree/rebalance functions in it are the TSymbol* map's). So both trees stay empty: stock's own `copyType` (disassembly 0x97c342c8 find, then allocate+copy members, no insert call; only `bl` stubs 0x97c1fb40 find / 0x97c1fc00 / 0x97c1fb20 vector insert_aux) never populates the TVector map, `typeMapCount` (0x44(r1) in stock, 0x3c(r1) in the rebuilt image) stays 0 and `_M_erase` at 0x97ba36f8 is skipped; `addToPragmaTable` copies an empty map so `_M_copy` is never entered.

## Exception-spec experiment (2nd attempt)
`oom_test2.c`: operator new's exception-spec landing pad (0x97c172f8) covers only its call of the new_handler (`bctrl` at 0x97c172e0). The test installs the image's own `std::__throw_bad_alloc` / `__throw_logic_error` as new_handler (offsets from nm of the sbs image), fails the first malloc (dyld interpose) and compiles a shader. Entered: `__throw_bad_alloc`/`__throw_logic_error`, `__cxa_allocate_exception`, `__cxa_throw`, `__Unwind_RaiseException`, `__Unwind_Find_FDE`. NOT entered: the personality routine (FUN_97c19d00), `check_exception_spec`, `__si_class_type_info::__do_upcast`; the process aborts in terminate. Why `__Unwind_Find_FDE` yields no frame for the dlopen()ed image is not established, so these two remain unknown.

## check_exception_spec / `__si_class_type_info::__do_upcast`: recorded reason they cannot be entered in the rebuilt image
Facts (all from this run, files in `reach/`):
1. Callers: `check_exception_spec` (0x97c198b0) is called only from the exception personality code (`get_ttype_entry`/`get_adjusted_ptr` cluster, FUN_97c19d00); `__si_class_type_info::__do_upcast` (0x97c18b88) only from `__class_type_info::__do_upcast`, whose only caller is `type_info::operator==`/the personality. No application function calls them.
2. The only entry is therefore a C++ throw that the unwinder walks. The image's application code has no catch site: `__cxa_begin_catch` is called only by `__cxa_throw`, `FUN_97c19d00`, `FUN_97c19934` and `__terminate`; `__cxa_rethrow` has no caller. So every throw ends in terminate/abort, and the personality runs only during the unwinder's search phase, e.g. for `operator new`'s exception-spec frame on malloc failure.
3. Experiment (gdb, `gdb_stock.txt`, `gdb_fde2.txt`; malloc forced to fail at the first call in `ShCompile`): STOCK: `operator new` -> `__cxa_throw` -> `_Unwind_RaiseException` returns -> `std::terminate` called from `__cxa_throw` (stack: abort <- `__terminate` <- `terminate` <- `__cxa_throw` <- `operator new` <- `TPPStreamCompiler::reset` <- `ShCompile`), so the stock unwinder walks the frames. REBUILT image: `abort()` is called from `uw_init_context_1` inside `_Unwind_RaiseException` (gdb stack: abort <- uw_init_context_1 <- `_Unwind_RaiseException` <- `__cxa_throw` <- `std::__throw_bad_alloc` <- `operator new`), because `_Unwind_Find_registered_FDE` returns 0 for the unwinder's own frame.
4. Cause: `otool -l`: the stock has `__TEXT,__eh_frame` (0x224c bytes) and `__gcc_except_tab` (0x4e9); the rebuilt image (us_1344e675 sbs) has `__gcc_except_tab` only, no `__eh_frame`. Without unwind tables the personality routine, `check_exception_spec` and `__do_upcast` cannot be entered in the rebuilt image through any path.
Consequence: both images end in abort() on a throw (stock via terminate, rebuilt via the unwinder), so the observable result (SIGABRT) is the same; the two functions are not enterable in the rebuilt image, and in the stock only by a throw that then terminates. Filed as its own issue (missing `__eh_frame` in the rebuilt image).

### Update (after #325 partial fix 2dd9b357, install-form md5 eae84d8f..., confirmed identical by fork E and by this run)
The rebuilt image now carries `__eh_frame` (0x24f4 bytes) and the unwinder works: a throw ends in `std::terminate` called from `__cxa_throw`. The FDEs are plain `zR` (no personality, no LSDA pointer): the corpus (C) contains neither the LSDA call-site tables as live data for the unwinder nor the landing-pad code of the stock (e.g. operator new's pad at stock 0x97c172f8: `cmpwi r4,-1 / bl __Unwind_Resume / bl __cxa_call_unexpected`). Verified with gdb on the coverage image us_9885ab3d (`reach/gdb_pers.txt`, input: throwing new_handler, first malloc fails): breakpoints on `___gxx_personality_v0`, `check_exception_spec`, `__si_class_type_info::__do_upcast` never hit; the stock under the same input (`reach/gdb_stock2.txt`) runs the personality and reaches `__cxa_call_unexpected`. 
So the recorded reason for the two functions: they are called only from the personality routine, which the rebuilt image can never enter because its unwind info has no personality/LSDA and the landing-pad code is not in the corpus. This is a transcription gap tracked in #325 (open), not an unreachable-by-design function; if #325 is later fixed (landing pads + LSDA) these two become enterable and must be entered by the OOM experiment above.
