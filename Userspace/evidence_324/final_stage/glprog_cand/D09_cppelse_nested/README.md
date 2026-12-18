# D09 directed test: `_CPPelse` nested #if in skipped region (fork G, head d230ada0)

Documented behaviour (DEVIATIONS.md D09, f3645c52, backport #10): stock ends a skipped `#if 0` region at the #endif of a
NESTED #if/#ifdef/#ifndef (skipDepth `< 1` instead of `< 0`), so text after the nested #endif leaks out; the head skips
to the matching #endif. Second half of the fix: the else-seen slot is cleared when a nested level closes in a skipped region
(otherwise a false '#else after a #else' error on the next construct).

Method: as D08 (yylex imp row, gcall `_InitPreprocessor/_InitCPP/_ScanFromString`, `%`=#, `~`=space, `^`=newline, STACKFILL2=0).
First token of yylex: 0x12d = the `7` (INTCONSTANT-class), 0x12a = the identifier `x`.

| input | stock | head |
|---|---|---|
| `#if 0 / #if 1 / #endif / 7 / #endif / x` | 0x12d (7 leaks) | 0x12a (x) |
| same with `#ifdef A` nested | 0x12d | 0x12a |
| same with `#ifndef A` nested | 0x12d | 0x12a |
| depth 2 (`#if 0 #if 0 #if 1 #endif #endif 7 #endif x`) | 0x12d | 0x12a |
| control `#if 1 / 7 / #endif / x` | 0x12d | 0x12d |
| control `#if 0 / 7 / #endif / x` (no nesting) | 0x12a | 0x12a |
| stale-else cases (nested #else, then second #if/#else) | same first token in both | |
Controls (60 trials): real: yylex differs; sc 0 differ; rot differs.

Stock shows the documented defect (7 leaks out of the skipped region) in all 4 nested forms; the head does not; non-nested
controls agree.

## Not established
* Stale else-slot half of the fix: the false '#else after #else' error is an info-log message, not a token; first-token
  r3 is equal in both images for the two stale-else inputs. Not demonstrated (would need reading the info log or the
  `_cpp+0x38..` slots via gwatchp: next step if wanted).
* Arena digest also differs on agreeing-r3 cases (D08 malloc-size heap residue, see D08 README); r3 is the evidence here.
* Functions exercised: `_CPPelse` (nested skip path; behaviourally shown by the token change), `_yylex_CPP` as caller.
  No coverage run by me.
