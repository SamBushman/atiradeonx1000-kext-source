# Coverage-gap specs for H (fork G, head d230ada0 / stock; same method as the D-row tests)

Two specs, measured by me only as stock-vs-head agreement (r3 + digest with the masks in maskheap.txt); **stock-side block coverage is for H to measure** (fnfuzz_gcov* from fnfuzz-solo-mode 560a7934+).
Run: `IMP=1 STACKFILL2=0 MH=$(cat maskheap.txt) python3 dr_drive.py TAG SPEC LED IMAGE ROW 1 e850 ""` (see the D-row READMEs); `cases_<tag>.txt` lines are substituted for `@@` (`%`=`#`, `~`=space, `^`=newline).
Gate: STACKFILL2=0, FNFUZZ_GCALL_REALHEAP=1, FNFUZZ_ARENA_KB=512, FNFUZZ_GMHEAP_KB=200, imp mode, FNFUZZ_MASKHEAP from maskheap.txt (+ MASKRANGE=51050:3e0 and MASKWORDS for 120 inputs).

## cov1: `yylex` row, spec_cov1_tpl.txt (= D13 template), led_d08i_d2.tsv, 39 inputs in cases_cov1.txt
Targets: `_CPPversion` (97b876f4, 97b8772c: version after another token, non-number after `#version`, bare), `_CPPelse` (97b86a90.. nested/else/elif/endif/error paths),
`yylex` 97bad36c/97bad378 (EOF while `invariant ...` statement is being discarded: inputs 37, 38), `_MacroExpand` (function-like macros with 1/2/0 args, too few/too many args, EOF in args, recursion, chained, `#undef`, redefinition, `defined`),
`_yylex_CPP` directive-error paths (`#` after a token, EOF after directive).
Result (stock vs head r3; 300 trials controls): sc 0 differ; rot differs. **Every input agrees (r3 and digest) except**: #2 `#version 120` (digest only: stock's rejection, D08),
#13 `#if 0 / #if 1 / #else / x / #endif / #else / 7 / #endif` (stock 0, head 0x12d: **D09 nested-#else behaviour: stock mis-tracks the else level in a skipped region**, a second D09 witness for the stale-else half),
#37/#38 `invariant gl_Position<EOF>` (stock 0x12a, head 0: D13, head consumes to EOF and returns 0).
Notable agreeing inputs: macro arg-count errors (#21, #22), EOF inside macro args (#23), recursion (#24), `#define F(x) (x)` with nested parens (#26), #undef / redefinition, `#line`, `#pragma`, `#extension`, `#error`.

## cov2: `_yylex_CPP` row, spec_cov2_tpl.txt (outBuf 0x100, maxLen 6), led_d06r_d2.tsv, 11 inputs
Targets: `_yylex_CPP` 97b89d50, 97b89d74, 97b89d80, 97b89df8, 97b89e28 (token text longer than the buffer, directive errors, EOF returns).
Result: all inputs agree (r3 6 for tokens longer than maxLen; 1 for the numeric `7`/`1`; 0 for EOF/directive-only text) except `#version 120 / gl_PointCoord` (digest, D06/D08).

Not measured by me: which blocks these hit (H's coverage run decides). `_MacroExpand` __VERSION__/__LINE__/__FILE__ are in the D08 cases (D08_version120/cases_d08.txt, with the _UngetToken-record mask).
