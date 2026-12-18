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
