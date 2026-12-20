# glprog carry rows (Dec 20, fork F)
## _macro_scan (stock 97b87eac, head3xx7 image 0xf740 per nm of the h7 glprog image; PROOF_LEDGER lists 0xf8b0 for an older head — use the address of the image actually run)
Row: led_glp_carry.tsv (id 9180 placeholder, `ppnnnn` ret i). Spec: fr_macro_scan.spec; data: glp_macro.data (`CPPC <stock a7b7c0a4> <head ec128>`; the cell holds &_cpp, a dyld-bound variable, so the spec builds CPPC -> CPPVAR -> CPPN two-level; the first attempt with one level faulted at 97b87f70).
Three runs (imp rows, FNFUZZ_DATA=glp_macro.data, the usual flags) differing only in FNFUZZ_STUBFN (stock=head:value, both images):
- A: `FNFUZZ_STUBFN=97b8a794=13ae0:0x10e,97b8ac04=13f50:0`  (_ReadToken returns 0x10e = identifier -> formal lookup; _ReadFromTokenStream stubbed -> tail call into the saved input)
- B: `FNFUZZ_STUBFN=97b8a794=13ae0:5`    (positive token returned unchanged)
- C: `FNFUZZ_STUBFN=97b8a794=13ae0:0`    (end of macro: clear the formal flag, free the argument streams and the macro, tail call)
Emulator (stock image, `pickcov`-style sampling of every pick, 40 samples per run): A 55 + C 53 instructions, union 84/84 of the 84 instructions. B alone 20. NOT a G5 run.
## Not done (blocked)
TIntermediate__addComma (stock 97b8fae0): needs the pool-allocator gcall bootstrap of the compileNode spec (growAggregate allocates from the global pool) — not emulator-verifiable here. _byte_scan (223 blocks), _InterpreterEmulateOp (918 blocks): lexer / interpreter state objects not modelled yet.
