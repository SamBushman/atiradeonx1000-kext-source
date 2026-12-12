# #324 - static triage of the 52 READ rows (fork G, Dec 11)

Inputs: stock libGLProgrammability (md5 7f9f4e4e...), `ledger.tsv` as INDEX, `stock_glprog.dis`, `../r3_live_ret_candidates.tsv`.
`readers.py` lists, for every direct call site of each READ function, the first instruction that reads r3 after the call (111 sites: 95 `blr`, 13 `bctr`, 3 `stw`).
`chain.py` follows `blr` pass-throughs (the caller returns the callee's r3 as its own result) up the direct-caller chain until a real reader or a function with no direct caller.

Result (`chain.tsv`): of 52 rows, **24 UNUSED** (every reader chain ends without any instruction consuming r3), **15 UNKNOWN** (chain ends in an exported/vtable/indirectly-called function whose caller is outside this static view), **13 USED**
(`bctr` right after the call with r3 live, 11 rows, and `save_world` stw r3,0xfe50(r1) in `__Unwind_RaiseException/ForcedUnwind/Resume`).
This is a screening result, NOT a fix verdict: UNUSED rows still need no change; UNKNOWN and USED rows need per-row disassembly (is the stock r3 a value the reader needs, and does the rebuilt image leave the same value in r3).
Caveat: `bctr` is counted as a reader conservatively (r3 may only be the indirect callee's first argument); the `?` owners are code outside the INDEX.

## Correction and extension (fork G, Dec 11 evening)

* **`bctr` is not a reader here.** All 13 `bctr` "readers" in `readers.tsv` are PIC jump-table dispatches (`lwzx`/`add r0,r0,r2`; `mtctr`; `bctr`), where r3 is not an argument. With `bctr` ignored (`chain2.py`, `chain2.tsv`): of the 52 READ rows **33 UNUSED, 18 UNKNOWN, 1 USED**. (The earlier 24/15/13 split overstated USED.)
* The single USED row, `save_world`: its callers `__Unwind_RaiseException/ForcedUnwind/Resume` `stw r3,...` right after the call, but stock `save_world` never writes r3 (register-save millicode), so that is the caller's own argument, not a returned value. The rebuilt `__Unwind_*` functions do not call `save_world` at all (inline prologue); not an r3-return defect.
* The 18 UNKNOWN: the pass-through chain ends in a function with no direct caller (C++ ctor/dtor alias entries, `TSymbolTable::dump`, `std::string` internals, `_BlockAddSuccessor`'s caller ...): whether anything reads r3 is not visible statically. Not established.
* **External readers** (`ext_callers.tsv`): 16 candidates are imported by other stock binaries (GLEngine 14, GLDriver 2: names in `ext_names.txt`); every stock call site in `gleng` / `gld` disassembly overwrites r3 or calls again before reading it (0 readers). libGL, GA, VA import none of the candidates.
* **Stock vs rebuilt r3-source structure** (`r3flow_compare.py` on the head sbs image us_7851ee80, `r3flow_compare.tsv`): for 439 candidates, 361 have the same set of r3 sources (ENTRY/CALL/TAILCALL) at `blr` in the rebuilt image, 27 SUB, 23 OTHER, 27 not mapped (long std:: names), 1 ambiguous. SUB/OTHER are mostly -O0 copies through r0 (`return callee()` = `mr r0,r3 ... mr r3,r0`) or tail-call vs call differences and have NOT been individually verified. No row was found where a stock reader consumes r3 and the rebuilt callee provably returns a different value; no corpus change was made.
* `classification_all439.tsv`: basis per row. 37 void-by-evidence (not exported, no data word, all direct call sites ignore r3), 16 external (no reader), 212 direct callers ignore r3 but the function is exported or data-referenced (external/indirect readers not excluded; the stock binaries do not import them), **174 NOT ESTABLISHED** (no direct caller, or chain ends in one).
* Criteria 2 and 3 of #324 (apply `fix_identity_ret.py` to GLEngine/GLDriver/GA/VA/libGL with fnfuzz unchanged; COVERAGE=1 image of each corpus runs its suite identically) were not started.
