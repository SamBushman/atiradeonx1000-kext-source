# D06 + D14 directed test: `_yylex_CPP` token rewriting under #version 120 (fork G, head d230ada0)

Documented behaviour (DEVIATIONS.md D06 4aae93f4, D14 7fcd4165): under `#version 120` the scanner callback rewrites the token
`gl_PointCoord` to `gl_TexCoord[7].xy` (D06); renames `transpose`/`outerProduct` to `_bk_transpose`/`_bk_outerProduct` and, once
per compile (flag bit 30 in `_cpp+0x154`, cleared by `_ResetPreprocessor`), prepends the 6235-byte helper-definition line before
the first token (D14). Stock does none of these; under 110/no #version the head equals stock.

Method: row `_yylex_CPP` (outBuf 0x2000, maxLen 8000), gcall `_InitPreprocessor`, `_InitCPP`, `_ResetPreprocessor`
(needed: it clears bit 30 of `_cpp+0x154`, otherwise malloc garbage can suppress the injection), `_ScanFromString TEXT`.
r3 = length written. Helper length 6235 = 0x185b.

| input | stock r3 | head r3 | meaning |
|---|---|---|---|
| `#version 120 / gl_PointCoord` | 13 | 0x186c = 6235+17 | head: helper + `gl_TexCoord[7].xy` (D06+D14 injection) |
| `#version 110 / gl_PointCoord` | 13 | 13 | unchanged |
| `gl_PointCoord` (no version) | 13 | 13 | unchanged |
| `#version 120 / gl_FragCoord` | 12 | 0x1867 = 6235+12 | helper only (control for the rename) |
| `#version 120 / transpose` | 9 | 0x1868 = 6235+13 | `_bk_transpose` |
| `#version 110 / transpose` | 9 | 9 | unchanged |
| `#version 120 / outerProduct` | 12 | 0x186b = 6235+16 | `_bk_outerProduct` |
| `#version 120 / foo` | 3 | 0x185e = 6235+3 | helper before first token |
Earlier run without the injection (maxLen too small, 300): gl_PointCoord rewrite alone gave 17 vs 13; arena words show the
output text `gl_TexCoord[7].xy` (head) vs `gl_PointCoord` (stock), `_bk_transpose`, `_bk_outerProduct` (see out_* history in the first
runs, not kept). Controls (60 trials, 8 inputs): real _yylex_CPP differs; **sc 0 differ; rot differs**.

## Not established
* Arena digest also differs on equal-r3 (non-120) rows in the real run (the D08 heap residue issue; see D08 README); the
  verdicts above rest on r3 and the controls. The helper text content itself was not compared byte-for-byte here (only length).
* `_yylex_CPP` is called once per case (first token); the once-per-compile flag (second call has no helper) is not exercised.
* Functions reached: `_yylex_CPP` (D06/D14 branches), `_ResetPreprocessor` (bit-30 clear; effect seen), `_InitPreprocessor`.
  The D14 `_ResetPreprocessor` hunk is exercised only through its effect. No coverage run by me.
