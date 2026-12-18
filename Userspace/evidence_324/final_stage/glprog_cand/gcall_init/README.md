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
