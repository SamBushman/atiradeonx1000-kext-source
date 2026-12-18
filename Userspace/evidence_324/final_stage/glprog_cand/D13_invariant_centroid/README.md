# D13 directed test: `invariant` / `centroid` qualifiers consumed in `yylex` (fork G, head d230ada0)

Documented behaviour (DEVIATIONS.md D13, 1229d0ad, backport #21): stock yields `invariant`/`centroid` as ordinary identifier
tokens (-> syntax error later); the head consumes them in `yylex`: `centroid` (only under #version 120) is dropped, `invariant`
is dropped and, unless the next token is `varying`/a dropped `centroid`, everything through the `;` is discarded.
Method: yylex (imp) row, gcall init + `_ScanFromString`, `gpoke _cpp 0x154 0x40000000` (marks the D14 helper line as already
injected so the first token is not the 6235-byte helper; stock never uses bit 30), version from the text. Token codes: 0x12a =
identifier, 0x11e = VARYING, 0x12d = the `7`. Digest masks: `maskheap.txt` (see below).

| input | stock r3 | head r3 |
|---|---|---|
| `#version 120 / centroid varying vec2 v;` | 0x12a (centroid) | 0x11e (varying) |
| `#version 110 / centroid varying ...` | 0x12a | 0x12a (centroid not dropped < 120) |
| `invariant varying vec2 v;` | 0x12a | 0x11e |
| `invariant gl_Position; 7` | 0x12a | 0x12d (statement discarded, `7`) |
| `#version 120 / invariant centroid varying ...` | 0x12a | 0x11e |
| `#version 120 / invariant gl_Position, x; 7` | 0x12a | 0x12d |
| `#version 120 / varying vec2 v;` (control) | 0x11e | 0x11e |
| `float f;` (control) | 0x104 | 0x104 |
Controls (60 trials, 8 inputs as alternatives): sc 0 differ; rot differs.

## Digest mask (coordinator 00:30), written here as data
`FNFUZZ_MASKHEAP=` contents of `maskheap.txt` = `158:0,160:0,158:168,160:168` (malloc header word and the +0x158 slack/#version word of the
`_cpp` struct: D08 0x158 vs 0x160) + `ac:54..ac:a8` (the 22 words of the 0xac `_UngetToken` record at yylvalpp+0x28..+0x7c: stock
copies leaked stack of its yylvalpp local - proven by the two-fill test in the D08 README - head copies zeros). Every other
word is compared. Only 8 entries fit the old harness mask table and the block walk could wrap on a garbage size word and loop until
the alarm: fixed in fnfuzz-solo-mode f4b085f3 (32 entries, wrap guard, cached walk).

## Results with the mask
* D08 inputs (see D08_version120/out/summary_masked.txt): every non-120 input (no version, 110, 100, 130, bare `#version`) is now
  **0 differ** in the digest (r3 equal); `#version 120` inputs differ in r3 (0x12d vs 0x117), as documented.
* D13: rows with the changed behaviour differ in r3 as above; non-D13 controls `#version 110 centroid`, `float f;` 0 differ.

## Not established
* `#version 120 / varying vec2 v;` (control, r3 equal 0x11e) still shows a digest difference: with VERBOSE the words differ in a heap
  block near arena+0x51060 (stock 000003c0 50051088 ..., head f2aa8feb 9b390d33 ... ff7fffff) in addition to the already-masked
  words. Any `#version 120` input takes the head's accept path while stock logs a rejection, so some difference is expected, but the
  head words look like uninitialised residue and I have not shown what they are. Open; not claimed.
* `invariant` re-declaration discard state (`yylexInvState`) is exercised only for the first token of one call; the multi-token
  swallow through `;` is shown by the `7` appearing as first token (cases 4-5), not by a token-by-token trace.
* yyparse side of D13 (the parser accepting the qualified declarations) not tested here.
