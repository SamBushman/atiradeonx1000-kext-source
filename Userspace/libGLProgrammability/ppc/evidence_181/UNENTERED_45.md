# #181 criterion 2 - the 45 non-tiny "not driven" functions (final union of all test coverage: `../evidence_181/test_coverage_union5.tsv`)

Result: **32 entered**, **10 provably unreachable** (path-absence evidence below), **3 unknown** (check_exception_spec, si_class_type_info::__do_upcast, Rb_tree<TVector>::_M_erase).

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

## Provably unreachable (10): no call, no code-built address, no data word, no export, not mod-init, in the stock binary
| function | evidence |
|---|---|
| `yy_try_NUL_trans` 0x97bad738 | cons.py: not in closure; no bl/b to it, no address constant, no data word. (flex's NUL-transition helper; yylex was inlined it in this build.) A NUL byte in the source cannot reach it: there is no edge. |
| `std::string::push_back` 0x97c14b00 | same - not in closure, no data word. |
| `std::string::_M_replace<iterator,iterator>` 0x97c16a34, `<iterator const>` 0x97c16ae4, `<char*>` 0x97c16b94 | same - three never-instantiated overloads; the callers in the image use `_M_replace_safe`/`_M_replace<const char*>`. |
| `std::__default_alloc_template<true,0>::reallocate` 0x97c17a64 | same. (allocate/deallocate/_S_refill are entered; reallocate has no edge.) |
| `__Unwind_ForcedUnwind` 0x97c1bd8c | same; only `__Unwind_ForcedUnwind_Phase2` (also dead) refers to it. |
| `__cxxabiv1::__class_type_info::__do_dyncast` 0x97c1857c, `__si_class_type_info::__do_dyncast` 0x97c185fc | only virtual-called by `__dynamic_cast` (0x97c18e28, 328 bytes), which has no caller, no address use, no data word and is not exported: the image contains no `dynamic_cast` use. The two functions have data words (vtables) only. |
| `Rb_tree<string,pair<string const,string>>::_M_copy` 0x97c31b2c | only caller is `::operator=` (0x97c31a14), reached from `TIntermAggregate::addToPragmaTable` with an EMPTY tree: the image contains NO function that inserts into this tree type (the instantiation has exactly four members: operator=, _M_copy, _M_erase, clear). `_M_copy` is only entered for a non-empty source; none can exist. |


## Unknown (3) - not proven unreachable, not entered
- `check_exception_spec` 0x97c198b0 and `__si_class_type_info::__do_upcast` 0x97c18b88: only reachable from the C++ exception personality when a `bad_alloc` propagates through `operator new`'s own `throw(std::bad_alloc)` frame, i.e. on allocation failure. `reach/oom_test.c`+`oom_malloc.c` makes the first malloc after arming return NULL (dyld interpose): `operator new` throws (`__cxa_allocate_exception`, `__cxa_throw`, `__Unwind_RaiseException`, `__Unwind_Find_FDE` are entered) and the process aborts in std::terminate (no handler exists), but the exception personality routine (FUN_97c19d00) is NOT entered in these runs, so the unwinder never consults operator new's exception-spec table and these two functions are not entered (3 runs, skip=0/3/20). Why no FDE/personality is found for the `operator new` frame in a dlopen()ed copy is not established.
- `Rb_tree<TVector<TTypeLine>*,..>::_M_erase` 0x97c34068: needs a struct-typed entry in the table given to copyTable; the direct test's table has none that is copied.
