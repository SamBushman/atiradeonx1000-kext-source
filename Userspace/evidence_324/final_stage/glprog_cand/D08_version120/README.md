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

## Update 23:40: digest-difference bisection (supersedes the heap-residue hypothesis above)
* The arena diff on non-120 inputs is NOT specific to D08: with the old yy2 spec (93 token strings, 40 trials, STACKFILL2=0,
  FNFUZZ_MASKHEAP=158:0,160:0,158:168,160:168) `yylex` has 0 differ. In my D08 spec it appears only for the **builtin macros**
  `__VERSION__`, `__LINE__`, `__FILE__` (plain tokens `foo`, `1`, `x + y` and a user `#define X 1`/`X` give 0 diff).
* Masking the malloc header word and the +0x158 slack word (MASKHEAP, the allocator already rounds both struct sizes to 0x160, so
  placement is equal) removes the `_InitPreprocessor` row diff; it is not what causes the yylex diff.
* The words are inside the 0xac block `_UngetToken` allocates (memset 0, then memcpy of 0x90 bytes of `yylvalpp` to +0x1c): stock has
  8 nonzero words (00ee02a2 a0001b94 00004000 5004d010 1a6e0001 x3 00004eac) at yylvalpp+0x28..+0x7c, head has zeros.
  r3 (0x12d) is equal. Those yylvalpp bytes come from yylex's own (stack?) local, not from the harness YSTYPE (growing it to 0xb0
  changed nothing). NOT established whether this is stack-frame residue that differs between the two compilations or a real
  difference in what stock writes; the builtin-macro branch of `_MacroExpand` is a D08 hunk site (`yylvalpp[3] = ...`), but
  `__LINE__`/`__FILE__` take the same `_UngetToken(0x10f)` exit. Needs a trace diff (unicorn trace-diff tool) of
  stock vs head for input `__LINE__^` at a stack-clean start.

## Update 00:20: two-fill test settles the 172-byte-block difference (stack residue, #350 class; not a head defect)
Input `__LINE__^` (same for `__FILE__`, `__VERSION__`), yylex row, STACKFILL=STACKFILL2 = 0 / 5a5a5a5a / ffffffff, one trial each:
* stock: the nonzero words in the `_UngetToken` record (yylvalpp copy, arena+0x510d4..0x5111c) **track the fill word** (words
  510f0, 510f8, 510fc, 51100.. = 00000000 / 5a5a5a5a / 7fc00000(NaN-canon of ffffffff) with the fill); the rest (00ee02a2 a0001b94
  00004000 5004d010 1a6e0001 x3 00004eac) are residue of earlier frames of the same call and do not change with the fill.
  The stock second run disagreeing with the first (ND) is the same observation.
* head: those words are 0 under every fill (head copies a deterministic, zeroed region).
* Source: `_yylex_CPP` (part_003.c:604) keeps the token value in locals `tokenValueWords[8]`, `tokenAtom`, `tokenTextBuf[136]` (8+4+136 =
  148 >= 0x90 bytes) and `_UngetToken` (part_003.c:1526) memcpy's 0x90 bytes from the yylvalpp pointer: the stock struct is one 0x90-byte
  stack local whose unwritten fields (text after the NUL) are leaked stack; the head's separate locals are laid out differently.
So stock reads/copies leaked stack words (the same class as #350); the head does not. The words are the unused tail of the token text
buffer, not a field the compiler reads. Document, not a defect. Consequence for the D-row tests: builtin-macro inputs differ in the
digest by this residue only; r3 equal. (A trace diff would only re-show this; not run.)

## Update 02:50: `__VERSION__` text at 120 read directly (unmasked record words +0xc..)
Arena dump of the `_UngetToken` record (0xac block; token word 0x10f in both) for `__VERSION__`, yylex row, head d230ada0 vs stock:
| input | image | yylvalpp[0] (value) | text at yylvalpp+0xc |
|---|---|---|---|
| `#version 120 / __VERSION__` | stock | 0x64 (100) | "100" (stock rejects 120, `__VERSION__` stays 100) |
| `#version 120 / __VERSION__` | head | **0x78 (120)** | **"120"** |
| `#version 110 / __VERSION__` | stock / head | 0x64 / 0x64 | "100" / "100" |
D08's `__VERSION__` branch of `_MacroExpand` is thereby shown at both versions (value and text); the `_MacroExpand` branch itself is reached (token 0x10f record built).
