# gcall init step (fork G, Dec 17): objects from the image's OWN init code

Harness (fnfuzz-solo-mode branch, commit 495d87ff + follow-up; existing specs byte-identical: 156 AT/DIFF/UNINF lines of led_ctx x 8 trials, base build == new build, same flags):
- `gcall @CELL FUNC [arg..]` (inside a `func` block): before each trial, in EACH image, FUNC (a ledger row, resolved per image) is called with the args (number | @CELL | `s:TEXT`, `~` = space, `^` = newline, `|` = alternatives drawn per trial); r3 -> @CELL. `dval OFF @CELL D` / `gptr @CELL TYPE` use the cell.
- `gpoke SYM OFF TYPE|NUMBER`: after the graph is built, store a TYPE object (or a number) at +OFF of the object that the word SYM (`_cpp` or an @cell) points to. NULL base -> message + exit 9.
- `gwatchp @CELL|SYM chain|- FINALOFF WORDS`: after the call, digest WORDS words reached by following the pointer chain (heap objects the arena digest cannot see).
- Glob directives (gcall/gptr/gpoke/gwatchp) apply to every `func` block of a name, not per alternative: use `|` alternatives inside one block.
- Init calls allocate from the real libc heap in both images (same addresses seen: 0x01d00400); each trial is a fresh fork, so state is reset per trial. A fault inside an init call shows as that trial's status (st=10/11) in the image that faulted.

Results (b7f2a7aa head, 150 trials per row, stock vs head / stock vs stock copy / head offset rotated):
| row | real | sc | rot | note |
|---|---|---|---|---|
| TPPStreamCompiler__constructReplicate | 0 differ, 150/150 complete r3=1 | 0 differ | 150/150 differ | PPStream from each image's own `_PPStreamCreate`; digest includes the stream's chunk count and the first operation record (14 words) via gwatchp |
| _CPPerror | 0 differ, 150/150 complete r3=10 | 0 | 150/150 differ | `_InitPreprocessor`, `_InitCPP`, `_ScanFromString` per image; `_cpp` struct (0x158 bytes) digested |
| _CPPif | 0 differ, 94 r3=10 + 56 r3=-1 | 0 | 150/150 differ | 8 expression strings; same init |

Not compared: `_cpp+0x158` (the #version word, D08: rebuilt struct is 0x160 bytes, stock 0x158; with it watched real shows 2 DIFF rows = D08), image globals such as `_ifloc`.
Not done: yyparse / yylex (need a constructed TParseContext, symbol table and the flex state; reachable by gcall of the C++ constructors but a larger spec), d230ada0 image re-run (ledger offsets +0x20).
Scripts: cr_run.sh / init_run.sh MODE TRIALS (real|sc|rot, binary ./fnfuzz_gcall2 built with `gcc -arch ppc -w -std=gnu99 -O1 fnfuzz.c -ldl`; F's fnfuzz_F343 digests differ from this build for every row because of build flags, so compare within one binary), one_cr.sh / one_init.sh (single trial under gdb).

## Closure image and d230ada0 (Dec 17)
- **Closure image of constructReplicate, _CPPerror, _CPPif: b7f2a7aa** (head sbs image ~/rung3/us_b7f2a7aa/sbs, ledger offsets of full_glprogb7_ctx.tsv).
- **Instruction stream on d230ada0:** otool -tV of both images, split per symbol (1930 common functions, none added or removed): the mnemonic sequence differs ONLY in `_PopEofSrc` and `_lAddToTree`. All seven functions used here (the three rows plus `_PPStreamCreate`, `_InitCPP`, `_InitPreprocessor`, `_ScanFromString`) have identical mnemonic sequences (40/180/72/96/228/36/44 instructions). Operand text differs in many functions only through the text shift (pc-relative data references), so it is not a usable comparison. `_yylex_CPP` has the SAME mnemonic sequence on both images by this test; the coordinator's note that it differs is not reproduced here (its operands differ through relocation like most others).
- **Offsets are NOT a uniform +0x20** (text moves by function): on d230ada0 `_PPStreamCreate` 43c0 (+0x20), `_CPPerror` e630 (+0x20), `_CPPif` 105d0 (-0x10 vs b7: 105e0), `constructReplicate` 5d4e0 (+0), anchor `_AddAtom` dcb0. led_*_d2.tsv take every offset from `nm` of the d230ada0 image (nm_d2.txt); a first attempt with a flat +0x20 faulted in the rebuilt image for constructReplicate (wrong entry), which is why.
- **Re-run on d230ada0** (cr_run_d2.sh / init_run_d2.sh, 150 trials/row): constructReplicate, _CPPerror, _CPPif real 0 differ, sc 0 differ, rot differs (150/150). Same result as on b7f2a7aa, so the closure also holds on d230ada0.

## yylex and yyparse (Dec 17, imp mode, glp_yy2_spec.txt, led_yy.tsv / led_yy_d2.tsv)
Harness additions (fnfuzz-solo-mode 2642690f): `FNFUZZ_GMHEAP_KB=N` (bigger graph-mode malloc heap: the preprocessor/scanner init allocates > 36 KB; run with `FNFUZZ_ARENA_KB=512 FNFUZZ_GMHEAP_KB=200`), `FNFUZZ_GCALL_REALHEAP=1` (the gcall init functions allocate from the REAL libc heap and are not counted or traced, so their objects are outside the digested arena heap and the D08 size difference of the cpp struct, malloc 0x158 vs 0x160, does not shift anything). Run: `IMP=1 FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_ARENA_KB=512 FNFUZZ_GMHEAP_KB=200 LED=.. SPEC=glp_yy2_spec.txt OUT=.. ROTNAMES=yylex|yyparse ROTOFF=e830 sh gc_run.sh real|sc|rot N` (yy_chain.sh does b7f2a7aa then d230ada0).
Setup per trial, in each image's own code: `_InitPreprocessor`, `_InitCPP`, `_ScanFromString` (a string drawn per trial), then a hand-built TParseContext (`PCXY`: +0 TIntermediate (zeroed 0x80), +4 symbol table with ONE EMPTY level - an empty std::map whose header node points at itself, +8 info sink, +0x48 the pragma map (pool + header), +0x58/0x5c the token TString). No stock constructor exists for TParseContext (inlined into `_ShCompile`), so this part is a hand-built graph, documented as such.
Inputs: yylex 93 alternatives (keywords, operators, number forms, directives, comments, invalid characters; ONE token is returned per call, so a trial exercises the first token only), yyparse 41 programs (declarations, initialisers, struct, arrays, functions, calls, for/while/do/if, expressions, constructors, swizzles, directives, plus syntax and semantic errors).
| row | image | real | sc | rot |
|---|---|---|---|---|
| yylex | b7f2a7aa | 0 differ (200 trials) | 0 | 200/200 differ |
| yylex | d230ada0 | 0 differ | 0 | 200/200 differ |
| yyparse | b7f2a7aa | 0 differ, 400/400 complete both | 0 | 400/400 differ |
| yyparse | d230ada0 | 0 differ, 400/400 complete both | 0 | 400/400 differ |
Not part of the verdict: the lookup row `_InitPreprocessor` (random arena, no spec) shows DIFF in real (not sc) in every run: stock `_InitCPPStruct` mallocs 0x158 bytes, the rebuilt one 0x160 (D08, the #version word at +0x158); under the harness heap that is a different block header. `_InitCPP` and `_ScanFromString` rows are uninformative lookup rows.
Limits: yyparse bodies that need `TIntermediate` state beyond the zeroed object (it parsed every one of the 41 programs without a fault, so none of them hit a NULL-field path, but node semantics that read intermediate fields would see zeros in both images) and a symbol table that starts empty (built-ins are not declared; a use of `vec3`'s functions would report an undeclared name, both images alike). Coverage of yylex/yyparse by these inputs is for H to measure; this is differential agreement under the three controls.
