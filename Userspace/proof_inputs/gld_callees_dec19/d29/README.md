# D29 / #305 stock control: `_PPParserGetPart` with a >= 260-byte macro replacement text (fork F, Dec 19)
Files: gen_d29.py, fr_d29_L{250,259,260,261,296,300,324,1000}.spec (8), helpers_d29_f360.tsv (_PPParserCreate, _PPParserAttachString, _PPParserParseAliasDeclaration: the real runner resolves gcall callees only from HELPERS; row added by H after the first run),
d29_cmds_f360.tsv (24 rows = 8 lengths x real/sc/rot, ctx, 100 trials, cov17 binary, FNFUZZ_GCALL_REALHEAP=1, `solver_run_gcall_f360.sh` with HELPERS=helpers_d29_f360.tsv copied to d_solver/specs/), EXPECT.tsv.
Copy the .spec files and helpers_d29_f360.tsv to ~/rung3/fnf_F/d_solver/specs/.

## What the spec builds (the image's own code, stock and head alike)
`_PPParserCreate(0)`; `_PPParserAttachString(parser, "MAC = ab QQQ.. QQQ.. ; MAC", 0)`; `_PPParserParseAliasDeclaration(parser)` reads MAC, `=`, the body tokens and `;` and registers macro MAC (param count 0, replacement text of exactly L bytes
= "ab " + Q-tokens, every token < 0xff chars so the token reader accepts it) in the parser's scope. Row call: `_PPParserGetPart(parser, partBuf[0x110], 1)`; the next token is `MAC`, FindMacro hits,
GetReplaceString formats the L-byte text + NUL into the callee's buffer. New parser text = "MAC = .. ; " + replacement; the recursive GetPart reads the first token `ab`: **both images return r3 = 2 for every L** (emulator, below).

## Documented expectation (corpus part_000.c + issue #305 body; stock disassembly 0x97b7d288)
Stock: buffer = sp+0x50, 260 bytes (up to sp+0x153), frame 0x170. Saved r25..r31 = sp+0x154..0x16f (stmw r25,-0x1c(r1)), caller back chain sp+0x170, CR slot sp+0x174, saved LR sp+0x178. GetReplaceString writes L+1 bytes (text + NUL), no size limit.
Head: length-only call first; `replaceLength >= 0x104` -> `malloc(L+1)` + free, else the 260-byte local. Head threshold = stock overrun boundary (L+1 > 260 <=> L >= 260).
| L | stock | head | what the harness should show |
|---|---|---|---|
| 250, 259 | text+NUL fit (251/260 bytes) | local buffer | stock == head, r3 = 2, no DIFF (these are the "short text: both return the same" rows) |
| 260 | NUL byte lands on the MSB of saved r25 (sp+0x154) | malloc(261)+free | stock returns normally r3 = 2 but r25 high byte cleared; head returns normally. Visible only if the harness compares/uses r25 afterwards: UNKNOWN until run |
| 261 | bytes 0x20 0x00 into r25 | same as above | same |
| 296 | r25..r31, back chain, CR slot overwritten with 'Q' (0x51), LR byte 0 := 0x00 | malloc, normal | stock returns to LR with MSB 0 (`00` + the harness return address low 3 bytes): fault or wild return; head normal |
| 300 | LR = 51 51 51 20 | normal | stock FAULT (fetch) at pc 0x51515120 |
| 324, 1000 | LR = 51 51 51 51 | normal | stock FAULT (fetch) at pc 0x51515150 (blr clears the low 2 bits of 0x51515151) |

## How a stock fault is recognised
In the real run: the AT/DT digest line `stock st=<10|11> ... rebuilt st=0` (SIGBUS/SIGSEGV on stock, normal on head), and the harness fault trace in the .err/.out (`W fault <10|11> pc 51515150 ba 51515150 ...`; for L=300 pc 51515120). pc = 0x5151515x (Q bytes) is the proof the fault is the return through the overwritten LR and not an unrelated fault; the saved-LR slot value 0x51515151 is the overrun text. A stock row without that pc is not the #305 overrun and must be investigated, not classified.
The `sc` row (stock vs byte copy of stock) must show 0 DIFF (both fault identically, so st equal): it proves the rows are deterministic. The `rot` row must DIFF.
Pass criterion for D29 as a documented deviation: L=250/259 stock==head; L>=300 stock faults at the Q pc while head returns r3 = 2 with the same parser state (gwatchp @A0 +0xc,2 words = parser position/line after the call); L=260..296 documented as above (head normal).

## Emulator prediction (selfcheck_specs.py, stock image and head_glprog, prelude executed; SC_FULL)
Stock: every length returns r3 = 2; L=296 returns to LR 0x00ad0000 (emulator sentinel 0xdead0000 with MSB cleared) -> fetch fault; L=300 fetch fault at 0x51515120; L=324/1000 fetch fault at 0x51515150 (unicorn aligns the pc as the CPU does). L=250..261 return normally.
Head (head_glprog, entry 0x4890): all 8 lengths return normally, no fault.
UNKNOWN until the G5 run: whether the real harness reports the L=260..295 r25 clobber; the real LR value for L=296 (low 3 bytes of the harness return address); whether real libc calloc/malloc of the 1000-byte case behaves as the emulator's bump heap (it only matters for the head).
