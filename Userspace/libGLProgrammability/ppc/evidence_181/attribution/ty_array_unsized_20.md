# ty_array_unsized.vert (#20) - evidence without a control image
Source: `uniform float u[]; ... float(u.length())` (array `.length()`).
- Stock binary (md5 7f9f4e4e...): `strings` has "cannot apply dot operator to an array" (the diagnostic stock prints for `.length()`) and **0** occurrences of "this syntax requires".
- Rebuilt binary: " this syntax requires #version 120" is present; it is emitted by the check added in f4335532 (`TParseContext__error(...," this syntax requires #version 120",...)`, `git show f4335532 -- Userspace/libGLProgrammability/ppc/part_027.c`), and `.length()` on arrays is parsed by the actions added in 9564d8e9 (part_006.c grammar actions + 323 lines in part_027.c).
- Output difference: stock rejects with 'cannot apply dot operator to an array' (+ 2 follow-on errors); rebuilt prints exactly the #20 gate message. A control image with #20 reverted was not built: the revert of 9564d8e9/f4335532 conflicts with the later #21/#24 hunks in part_027.c/part_006.c (git apply -R --3way left conflict markers).
Classification: the #20 backport change; not a transcription difference.

## Disassembly evidence (added): the stock grammar has no rules 216-220
`yyparse` reduction switch bound: stock `0x97ba39a4  cmplwi cr7,r29,0xd7` (rules up to 215); rebuilt image `cmplwi cr7,r29,0xdc` (rules up to 220: the five rules added by 9564d8e9, rule 218 = `postfix_expression DOT FIELD_SELECTION LEFT_PAREN RIGHT_PAREN`, array.length()). A single-branch control copy is not possible: the behaviour comes from the added grammar rules/tables, not from one check; the gate message comes from f4335532. Stock's text path for the same input: 'cannot apply dot operator to an array' (string present in stock, absent 'this syntax requires').
