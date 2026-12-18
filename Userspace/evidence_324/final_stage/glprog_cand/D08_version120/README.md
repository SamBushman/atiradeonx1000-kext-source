# D08 directed test: `#version 120` (fork G, head d230ada0)

Spec (documented behaviour, Userspace/DEVIATIONS.md D08 + 291ebc70, backport #12): stock accepts only `#version 110`
and rejects 120 ("Version number not supported by GL2"); the head accepts {110,120}, keeps the accepted value in
`_cpp+0x158` (initial 110, set by `_InitPreprocessor`), and `__VERSION__` expands to 120 instead of 100 when the
value is 120. Rejected numbers (100, 130) leave 110.

Method: row `yylex` (imp mode), `gcall` runs each image's own `_InitPreprocessor`, `_InitCPP`, `_ScanFromString TEXT`
(`%`=`#`, `~`=space, `^`=newline), hand-built parse context (`gpoke _cpp 0x2c PCXY`). The `#version` state is set by the
shader text itself (no poke needed: the head's own `_CPPversion` writes `_cpp+0x158`); `gwatchp ... nodigest` prints
`_cpp+0x158` (stock: the 8 slack bytes after its 0x158 struct, never read by stock) without entering the digest.
Run: `python3 dr_drive.py d08 spec_d08_tpl.txt led_d08i_d2.tsv <d230ada0 image> yylex 1 e850 80` with STACKFILL2=0
(second stock run uses fill 0 so stock-vs-stock agrees; with fill 5a5a5a5a every trial is discarded as nondeterministic).
Harness additions (fnfuzz-solo-mode): `nodigest` token on gwatchp, `%` in gcall strings.

## Results (head d230ada0 vs stock; first yylex token r3, `_cpp+0x158` after the call)
| case | stock r3 | head r3 | head _cpp+0x158 |
|---|---|---|---|
| `#version 120` + `__VERSION__` | 0x12d | **0x117** | **0x78 (120)** |
| `#version 120` + `1` | 0x12d | **0x117** | 0x78 |
| `#version 120 x` + `1` | 0x12d | **0x117** | 0x78 (garbage after number: head still accepted 120 before the extra token error) |
| `__VERSION__` (no version) | 0x12d | 0x12d | 0x6e (110) |
| `#version 110` + `__VERSION__` | 0x12d | 0x12d | 0x6e |
| `#version 100` / `130` | 0x12d | 0x12d | 0x6e (rejected, stays 110) |
| `#version` + `1` (no number) | 0x12d | 0x12d | 0x6e |
Stock for 120 behaves as documented (rejects; token stream unchanged from the no-version case, 0x12d); head accepts and
changes the token (0x117). Only the 120 cases change r3: consistent with the D08 spec.

Controls (60 trials, the 8 inputs as `|` alternatives): real: yylex differs; **sc (stock vs stock copy): 0 differ; rot
(head rotated to _CPPdefine): yylex differs**, as required.

## Not established (stated, not hidden)
* Arena digest also differs for the no-#version/110/100/130 cases although r3 is equal (words at arena+0x510d4.. are
  stock-nonzero/head-zero; arena+0x4d000 is the malloc header 0x158 vs 0x160 = D08, arena+0x4d168 is `_cpp+0x158`).
  Hypothesis: 8-byte shift of every later heap chunk from the D08 struct size (residue of freed chunks lands at other
  offsets). Not proven; therefore this test gives D08 evidence for the 120 paths only and does not close `yylex` data flow.
* One token per yylex call: the value text of `__VERSION__` (yylvalpp[3]: "100" vs "120") is not read here;
  the token-code change 0x12d->0x117 and the `_cpp+0x158` value are the observed effects.
* Which D08 functions this test reaches (behavioural evidence, no coverage run by me): `_CPPversion` (head writes
  +0x158 only on 110/120: seen), `_InitPreprocessor` (+0x158=110 init: seen as 0x6e), `_MacroExpand` (r3 changes with
  `__VERSION__` present only? case 1 `#version 120` + literal `1` also changes r3, so r3 is set by the `#version` line
  handling in `_yylex_CPP`/`_CPPversion`; the `__VERSION__` branch of `_MacroExpand` is NOT separately shown by this run).
  `_InitCPPStruct` / `addConversion`: not reached by this test. H should measure coverage with its fnfuzz_gcov2.
