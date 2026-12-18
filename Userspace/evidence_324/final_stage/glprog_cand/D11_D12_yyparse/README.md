# D11/D12 directed test: yyparse under #version 120 (fork G, head d230ada0)

Documented behaviour (DEVIATIONS.md D11 f4810431 08c02686; D12 9564d8e9 0ca927f2, backport #20): head accepts implicit int->float
(assignments, binary ops, call arguments) and array constructors/initialisers/length(); stock rejects them. Method: yyparse
(imp) row, gcall init + `_ResetPreprocessor` + `_ScanFromString` (global declarations), `gpoke _cpp 0x154 0x40000000`, FNFUZZ_MASKHEAP
as in D13. r3 = yyparse status (0 ok, 1 syntax error).

| input | stock r3 | head r3 | digest |
|---|---|---|---|
| 120 `float f = 1;` | 0 | 0 | differs (see below) |
| 110 `float f = 1;` | 0 | 0 | 0 differ |
| 120 `float f = 1.0;` (control) | 0 | 0 | differs only in the 0x51060 region |
| 120 `float a[2] = float[2](1.0,2.0);` | **1** | **0** | differs (D12) |
| 110 same | **1** | **0** | differs: head accepts the array constructor at 110 too (grammar tables are not version-gated) |
| 120 `int i = 1;` / `float f;` controls | 0 | 0 | 0x51060 region only |
| 120 / 110 `void g(float x){} void h(){g(1);}` | 0 | 0 | 120 differs, 110 0 differ |
sc 0 differ, rot differs (60 trials).

Findings:
* D12 shown at the status level: stock refuses the array-constructor initialiser (r3 1), head accepts it (r3 0) at both versions.
* D11: yyparse returns 0 in both images for `float f = 1;` (stock logs a semantic error and recovers; the status does not show it).
  The difference is in the tree: with `float f = 1;` the head's arena has extra changed words at arena+0xf2b4/0xf2cc/0xf414/0xf430
  (e.g. 0xf430 stock 0x00000009 vs head 0x3f800000 = the constant 1 converted to 1.0f) that the `1.0` control does not have.
  So the int->float conversion of the constant (addConversion/getAsConstantUnion path) is visible; the info-log text of stock's error is not read here.
* Every `#version 120` input also differs near arena+0x51060 (stock: a chain of 0x18-byte nodes with `000003c0`, `7fc00000`, `303a3f20`
  ( " ?:0" ) vs head words of other data), 110 inputs do not. The two-fill test (fill 0/5a5a5a5a/ffffffff, D13 control `#version 120 / varying vec2 v;`)
  gives identical words in all three runs: **not stack residue**. Most likely the info-log entries the stock writes for the rejected
  `#version 120` line (head accepts it) - NOT proven: the node text was not read.

## Not established
* The info-log text itself (a gwatchp through ctx+8 sink -> string was not built).
* Which of `extensionErrorCheck`, `findFunction`, `convertImplicitCallArgs`, `getAsConstantUnion`, `yy_create_buffer` are reached: the function-argument
  case (`g(1)`) has r3 0/0 and I did not separate its tree words from the 120 info-log residue; `findFunction` overload-retry not shown.
* Only global-scope declarations (empty symbol table in the hand-built context); no expression-position array constructors (D12 says not covered).

## Update (coordinator 01:20)
* **D12 gating, quoted:** DEVIATIONS.md D12: "array constructors, initialisers, length() (parser tables part_006.c, regenerated grammar rules 216-220) |
  BACKPORT | absent | works under 120 (initialiser forms; expression-position constructors not covered)". The probe rows (Tests/gl/glsl_probe.c
  lines 96, 97, 120) are all `#version 120`; no row and no text says the grammar must REJECT them at 110. The head accepts at 110 as well (r3 0 at both
  versions; the rules 216-220 are plain grammar-table entries, not read from `_cpp+0x158`). So: documented only as "works under 120"; acceptance at 110 is an
  **undocumented widening**, not contradicted by any documented row. Recommend: reword D12 ("accepted at any version") or gate it; not filed as a defect.
* **The 120 digest difference near arena+0x51060 (proved, partly):** MALLOCLOG on `#version 120 / varying vec2 v;`: stock allocates one extra **960-byte
  block (0x3c0)** during yylex (sizes: stock 40, 16386, 960; head 40, 16386), at arena+0x51060 (size word 0x3c0, data +0x51070, a chain of 0x18-byte nodes). The head
  accepts the `#version 120` line, stock takes the rejection path, so the block is stock's rejection-path allocation (D08). Its content is not text (no message
  string in the arena; two-fill test: identical in 0/5a5a5a5a/ffffffff, so not stack residue). I did not read what the node chain is (info-log structure presumed, not proven).
  Two more words differ (arena+0x18334/0x18338: stock 1, head 0; presumably error flags set by the rejection, not proven) and are left unmasked.
  `FNFUZZ_MASKRANGE=51050:3e0` (harness 560a7934, FNFUZZ_MASKRANGE) masks that block in both images; with it the only remaining diff on that input is
  the two words above.

## Update 02:30: static + dump proof of the stock `#version 120` rejection residue
* The extra 960-byte block's word `303a3f20` is the ASCII `0:? ` that `TParseContext__error` (part_004.c:5450) formats with `_sprintf(locTextBuf,"%d:? ",..)` when
  the source line is 0 before appending `ERROR: ` + location + message to the info sink: it is the info-sink text path of stock's rejection error (`_CPPShInfoLogMsg` ->
  `TParseContext__error` + `TParseContext__recover`, part_007.c:428, part_004.c:5442).
* arena+0x18334/0x18338 are parse-context +0x14 and +0x18: the arena dump (ctx at arena+0x18320: +0 YINTER, +4 symbol table, +8 sink, then 1,1 in stock / 0,0 in head)
  matches `TParseContext__recover` (`this+0x14 = 1`) and the `this+0x18 += 1` error counter at the end of `TParseContext__error` (part_004.c:5503).
* With FNFUZZ_MASKHEAP + FNFUZZ_MASKRANGE=51050:3e0 + FNFUZZ_MASKWORDS=18334,18338 no arena word differs for `#version 120 / varying vec2 v;`; the digest still differs
  because it also covers the import-call trace: stock 7 calls, head 2 (the error formatting calls: vsnprintf/sprintf/append...). So the whole 120-input digest difference is stock's
  logged rejection of the `#version 120` line (D08), now explained and masked except the call trace.
