# glprog 730e7255 -> 076704cf carry-over: PIC slot normalisation + size-changed functions (Dec 28)

## 1. PIC data-slot normalisation (_FreeCPP, FreeGlobalPools, _ShFinalize)
Method (`slots.py`): PIC base = address after `bdnzl`/`bcl` (mflr r31); `addis r2,r31,N`; slot = base + (N<<16) + disp;
the slot is a pointer cell in the lazy/non-lazy data section; the cell content is the target symbol address. Resolved in both images.

| function | 730e7255 slot (disp) | 076704cf slot (disp) | slot cell | cell content 730e -> symbol | cell content 076 -> symbol |
|---|---|---|---|---|---|
| _FreeCPP | 0xe8050 (-0x60fc) | 0xe8050 (-0x5fbc) | same cell 0xe8050 | 0xf1780 `_macros` | 0xf1780 `_macros` |
| FreeGlobalPools | 0xe822c (0x730) | 0xe822c (0x8a0) | same cell 0xe822c | 0xeb848 `_gPollAllocThreadData` | 0xeb840 `_gPollAllocThreadData` |
| _ShFinalize | 0xe8234 (-0x41a8) | 0xe8234 (-0x4028) | same cell 0xe8234 | 0xeb898 `_PerProcessGPA` | 0xeb890 `_PerProcessGPA` |

The displacement differs only because the function moved (function address minus data address changes); the resolved slot cell is identical
and points at the same-named symbol in each image. Symbol moves are 0x8 (the data layout shifts by 8 after `_macros`).
Init content: `_macros` 16 zero bytes in both; `_gPollAllocThreadData` first words 0, then in-image function pointers that
are the same functions shifted (0x2bdf0/0x2bd90/0x2be60 vs 0x2bf70/0x2bf10/0x2bfe0); `_PerProcessGPA` 0, 0xebec0, 0xebec0, 0xe98d8 vs 0xebec8, 0xebec8, 0xe98e0 (all +8 in the same layout). Same init content modulo the +8 / function-move relocation.
`_FreeCPP` second row in slots.py output (0xe02c/0xe16c) is a false hit: r2 was reloaded by `lwz r2,0(r30)` there, so `0x10(r2)` is a field of the object `*_macros`, not a PIC slot.
Verdict: the three differences are layout-only, so the 18 byte-equal + these 3 are equal in 076704cf.

## 2. The 14 size-changed functions vs credited rows
Ledger (proof-ledger 87e41fc2b): the 10 named functions that have ledger rows are all NOT-ESTABLISHED / NO-EVIDENCE
(`_PopEofSrc`, TPoolAllocator__allocate, executeInitializer, checkAllocList, yyparse, InsertSymbol, TIntermBinary__compileNode,
assignOperands, `_PPEmulatorVariableSwizzleFromMask`, `_RepifyConstantLoopSimple`); `restFP`, `_helperText.5038`, `lbl_Leh_fl_97c13484`, `lbl_LD_97c3adac` have no ledger row (label/helper blocks).
Direct `bl`/`b` call-site scan of the stock image: only 3 functions call any of the 10 stock-named changed functions, none credited.
Limit: indirect (bctrl / vtable) calls are not followed, so a credited virtual caller would not appear; the 21 carry-over rows contain none of the 14.
