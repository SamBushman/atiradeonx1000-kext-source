# D10 directed test: matN(matM) constructors (fork G, head d230ada0)

Documented behaviour (DEVIATIONS.md D10, 9b196ae8, backport #13): GLSL 1.20 `matN(matM)` constructors work under #version 120; stock rejects them.
Method as D11/D12: yyparse (imp), gcall init + `_ResetPreprocessor` + `_ScanFromString`, `gpoke _cpp 0x154 0x40000000`, masks from `maskheap.txt`.

| input | stock r3 | head r3 | digest |
|---|---|---|---|
| 120 `mat2 m = mat2(mat3(1.0));` | 0 | 0 | differs, **calls 14 vs 5** |
| 110 same | 0 | 0 | 0 differ |
| 120 `mat3 m = mat3(mat4(1.0));` / `mat4 m = mat4(mat2(1.0));` | 0 | 0 | differs |
| 120 `mat2 m = mat2(1.0);` (control) | 0 | 0 | differs (**calls 10 vs 5**: only the `#version 120` rejection) |
| 120 `mat2(vec2(1.0),vec2(2.0))` control | 0 | 0 | differs |
sc 0 differ, rot differs (60 trials). The status does not discriminate (stock logs the error and recovers, status 0).

What does: for `mat2(mat3(1.0))` at 120 the stock has 4 more imported-function calls than the same-version control (14 vs 10; head 5 vs 5), and the arena
differs in ~10 words beyond the control's 2 (ctx flag words): stock's parse context error count/recover flag words (arena+0x1044/0x1048 = 1 in stock, 0 in head) and
tree/pool words (arena+0xf638.. head holds node pointers 5000f670/74 where stock has 0). That is the head building the constructor tree and the stock taking an error path.
Not read: the stock error text, the head's tree node types. Therefore D10 is shown at the call-count/tree-word level, not as a decoded constructor tree.

## Not established
* `constructorErrorCheck`, `addConstructor`, `constructElement`, `construct`: no per-function coverage by me; only yyparse-level difference.
* Non-square matrices, matN(matM) in expression position and function arguments.
