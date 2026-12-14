# #324: the 8 "no hunk" functions and the +4/+8 data displacements (final image 108004e8 vs F's a42e8658/bea55b33)

F's images a42e8658 (origin/main + #336 v6) and bea55b33 (origin/main + #338 v3) are built from trees WITHOUT the earlier #324 corpus commits (v18 base aa04025b, #335 1aa06811, fix_identity rounds), which are unpushed on this branch. Final 108004e8, b3 ce5aa0b2, a90b6fcc and v18 514feb7f all share them.

## 1. The 8 functions
For seven of them the corpus text changed under the CORPUS name (it differs from the symbol name, which is why a symbol-name hunk match finds nothing). `git diff origin/integ-glprog-336-338 HEAD`, per function body:

| image symbol | corpus name | hunk | in 514feb7f/a90b6fcc/ce5aa0b2/108004e8 | F13 ledger row |
|---|---|---|---|---|
| _InterpreterLoadSource | same (part_013) | `return;` -> `return (int)machine;` | identical in all four | rz |
| _InterpreterTextureSamplerWrapCoordinate | same (part_014) | 5x `return;` -> `return (int)sampler;` | identical | plain, rz |
| _PPCRuntimeCompilerSwizzleRegisterAV | same (part_015) | 7x `return;` -> `return (int)compiler;` | identical | plain, rz |
| __ZNSs12_M_leak_hardEv | std__string___M_leak_hard (part_020) | `rr_ = this; rr_ = _M_mutate(...); return rr_;` | identical | none |
| vector<TIntermNode*>::_M_insert_aux | std__vector_TIntermNode__pool_allocator_..._M_insert_aux (part_027) | rr_ tracks this / allocate / memmove results, return rr_ | identical | none |
| vector<int>::_M_insert_aux | std__vector_int_pool_allocator_int_____M_insert_aux (part_029) | same pattern | identical | none |
| TFunction::TFunction(copy,map) | __ZN9TFunctionC4ERKS_RSt3map... (part_006) | rr_ = this; rr_ = TSymbol ctor; GetGlobalPoolAllocator via rr_ (43 changed lines) | identical in a90b6fcc/b3/final (+ v18) | imp |
| _Rb_tree<TTypeLine..>::find | std___Rb_tree_TVector_TTypeLine... (part_029) | 6 changed lines | identical | none |
| yylex (REGALLOC only) | yylex (part_006) | IDENTICAL text | n/a | n/a |

They are #324 return-value edits from the earlier rounds (not among the 47 glprog batch rows of EVIDENCE_324_batch_classes.tsv). They are identical in v18/a90b6fcc/b3/final, so nothing in the 47-row batch or in the rebase changed them.

yylex: its corpus text is identical to integ. Compiling part_006 with both trees (part_asm_diff before = a42e8658 tree, after = final tree) gives a yylex that differs only in (a) gcc-internal L<number> local labels (shifted by 5 by the changed TFunction C4 earlier in the same part) and (b) two PIC-address temporaries swapped r21/r22 (`addis r22,..L_yy_accept$non_lazy_ptr` vs `addis r21,...`). Register choice only; no instruction added or removed.

## 2. +4/+8 data displacements
Section layout (otool -l), 108004e8 vs a42e8658: __nl_symbol_ptr 0x1000 vs 0xff8 bytes (1024 vs 1022 entries), __eh_frame 0x29bc vs 0x29b8; __const, __data, __bss, __cstring, __gcc_except_tab sizes identical (no new static/global/string/const object). Non-lazy pointer targets (value read from the section, resolved with nm -n): the two extra entries are `guardBlockSize` and `guardBlockEndVal`. They are referenced from part_005.o: otool -Iv of the part object shows 1 guardBlock indirect entry in a42e8658's part_005.o and 3 in 108004e8's. The difference in part_005.c between the two trees is the earlier-round rr_/identity edits in TPoolAllocator__pop / TPoolAllocator__allocate / GetCompilerPoolAllocator / TParseContext__initializeExtensionBehavior and the #335 argument fix; gcc then references those two extern data symbols through new `L_..$non_lazy_ptr` slots. Entries after them in __nl_symbol_ptr, and everything after it (la_symbol_ptr, __const#2, __gcc_except_tab, __data), move +8 (+4 for the one eh_frame word), which is the +4/+8 added to the +0x1000 page shift in PIC-relative displacements.
The same layout (1024 entries, eh_frame 0x29bc) is present in v18 514feb7f, a90b6fcc and b3 ce5aa0b2: the 47-row batch added no entry.
There is no `rr_` global or static anywhere: every rr_ is an automatic local (`int rr_;` as first declaration); `git diff` of the branch adds no `static`/global definition. The non-lazy pointer slots are linker-shared, read-only, one per referenced symbol, not a per-function return slot, and the linker rewrites every reference consistently.
