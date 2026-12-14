# Final glprog image us_b7f2a7aa (branch fix-338-v4-column-hash b7f2a7aa = 119bd566 + #338 v4 + #336 v7) - fork F, Dec 13
sbs `libGLProgrammability.dylib` md5 b3f46dfbbbe17245aae7cc804f003549, glprog md5 d78e4e503816697e9c22547c1cde0010. Built 18:34:40-18:36:59 (G5 clock), rc 0.

## Image
`final_b7f2a7aa_vs_119bd566.txt`, `shift_119bd566_vs_b7f2a7aa.tsv*`: 1930 functions both images; instruction sequence differs in 7 = FindAttribBindingLocationByName (156 -> 180 bytes), FindClientUniformBindingLocationByName (200 -> 196 bytes), 5 pure shifts (_CPPpragma, _eval, addConstMatrixNode, yy_get_next_buffer, yyparse). Shift classifier: SHIFT 824 functions, 0 unexplained lines, OTHER 2 (those two), data-symbol shifts 0x0, 0 lines explained only by the +-8 window. `trap_nmu_check.txt`: `grep -c '<TAB>trap'` on `otool -tV` of the sbs image 0 (119bd566: 0); `nm -u` symbol lists identical (64 symbols).

## HARNESS DEFECT found in this work: inline strings were cut at 95 characters
`fnfuzz` stores `istr`/`str` text in `char text[96]` (Tests/userspace/fnfuzz.c lines 420, 423, 600, 632, 654, 664, 687; same in F21/F22). Every `istr` longer than 95 characters was silently cut to 95. Proof: MALLOCLOG of the #336 "name length 600" spec on F22 shows R malloc sizes 56 (probe), 96 (SetName of a 95-char name), 99 (+"[0]"): `mlogLong_F22_600_1000_TRUNCATED_95.log`, `long2_F22_600_1000_TRUNCATED_95.log`. The #336 long specs for 116, 117, 118, 200, 501, 502 are `u8` field lists (u8=L lines, no istr) and ran at their real length (malloc size L+1 seen). Only `glp_findbind_utab_long600.txt` and `long1000.txt` (istr) were really 95-character names.
- VOID (names were 95 chars): every result for lengths 600 and 1000 produced with fnfuzz_F21/F22: #336 comments 7683408060 ("600 PASS, 1000 PASS", MALLOCLOG 600/1000) and 7685586275 ("lengths 116..1000"); NOTES/logs of v6 and final_119bd566 for 600/1000; the first #338 long-name run (`../final_b7f2a7aa/` run with F22, never completed). Results for 116..502 stay valid. #338 comment 7682264821 made no long-name claim.
- Repo-wide scan (tracked .txt/.spec) for istr/str > 95 chars: Tests/userspace/gleng_graph_spec.txt:471 (174 chars, a `|` list of paths: everything past char 95 is cut), v6/glp_findbind_utab_long600.txt and long1000.txt. G5 ~/rung3: those, my 11 long_* specs, and copies of gleng_graph_spec.txt in src_9e87623c, src_fa67f4e6.
- Fix: `fnfuzz_F24.c` = F22 with text[2048]/txt[2048] (F23 text[640] was used for the <=130-char #338 specs). All "F24"/"F23" numbers below were made with these.

## gl2_attribColumnName (part_027.c:3291) - what the long-name specs must register
```
n = _strlen(str);
if (n > 100) { n = 100; }
buf[0] = '_'; buf[1] = 'b'; buf[2] = 'k'; buf[3] = 'a'; buf[4] = (char)('0' + cols); buf[5] = '_';
_memcpy(buf + 6,str,n);
buf[6 + n] = '_';
buf[7 + n] = (char)('0' + col);  buf[8 + n] = 0;
```
The STR is capped at 100 characters, not the column name: for ownLen >= 100 the column is `_bka<C>_` + str[0..99] + `_<J>` (108 chars; hash = sum of those chars). `equiv_v4.c` (standalone, verbatim copy) shows the arithmetic hash/len differs from the built name in 144000/144000 cases for ownLen 101..130 -> v4 builds+sums the name when ownLen > 100.

## F24/F23 long-name results on us_b7f2a7aa (all complete)
- #338, 18 specs (`specs338/`, `gate_long.sh`, `long338.log`): lengths 1, 2, 5, 7, 50, 91, 92, 93, 99, 100, 101, 102, 130 (+ column variants C2J0, C4J3, and 4 collision specs: same hash+length, two chars swapped): new vs old k325 0/600 differing seeds, new vs 119bd566 0/600 on every spec; the new image returns a column hit in 600/600 seeds on every non-collision spec (stock: 0), including 100 (arithmetic path, ownLen=100), 101, 102, 130 (fallback path ownLen>100); collision specs: 0 hits in both (strncmp mismatch path). Size proof: name SetName malloc = L+1 (`SIZEPROOF` lines in longctl24.log: 51, 92, 93, 94, 100, 101, 102, 103, 131 ...).
- Controls (`longctl24.log`): stock-copy control (ledger = stock addresses, image = copy of stock) PASS for each of the 18 #338 specs and the 8 #336 long specs; mismatch control (rebuilt column = other function's address) FAIL (differs) for each - required.
- #336 long names, real lengths 116, 117, 118, 200, 501, 502, 600, 1000 (`longctl24.log`, `long2_24.log`, `mlogLong24.log`): stock vs new PASS (0 differ, 200 trials) at every length; SetName malloc size L+1 present at every length (OK, 40 mallocs of L+1 each); MALLOCLOG 3.00 malloc / 3.00 free per trial and live bytes 0 on both images at every length. The current rebuilt (k325) FAILS at 600 and 1000 (200/200 differ, status 10 where the stock returns -1).

## Benches (finalbench.sh, load1 1.10, S/R interleaved, 2 runs, us/call stock -> rebuilt)
`bench4.log`, `bench128.log`, `bench338.log`, `load*.txt`.
| case | stock | rebuilt | ratio |
|---|---|---|---|
| #336 4-bucket miss zzz | 0.960 / 0.967 | 1.840 / 1.838 | 1.92x / 1.90x |
| #336 128-bucket miss zzz | 0.894 / 0.889 | 1.485 / 1.512 | 1.66x / 1.70x |
| #336 mvp (match) 4b / 128b | 0.559, 0.566 / 0.562, 0.562 | 0.488, 0.490 / 0.480, 0.480 | faster |
| #336 arr (retry) 4b / 128b | 1.004, 1.053 / 0.933, 0.961 | 0.907, 0.915 / 0.873, 0.890 | faster |
| #336 m4 (suffix class) 4b / 128b | 0.935, 0.941 / 0.925, 0.952 | 0.964, 0.978 / 0.946, 0.942 | +3.1%, +3.9% / +2.3%, -1.1% |
| #336 gl_x | 0.033 | 0.037 | |
| #338 128-bucket miss zzz | 0.462 / 0.451 | 0.621 / 0.629 | 1.34x / 1.39x |
| #338 direct `_bka3_m_1` | 0.564 / 0.563 | 0.478 / 0.475 | faster |
| #338 `m` (column class) | 0.483 / 0.484 | 0.639 / 0.644 | 1.32x / 1.33x |
m4 and `m` are the intended-difference classes: stock returns -1, the rebuilt image performs the #15 column lookup.

## Other gates (complete, short names)
`g336.log`, `g336_controls.log`: utab spec stock vs new 0 differ / 600 (old k325: 333 differ = 227 digest + 106 r3, as before); new vs old r3 0/600; no-match spec 0 differ; stock-copy 0 differ / 1200 trials; mismatch control differs (79/600 and 600/600). `g338.log`, `returns338.log`: glp_findbind_spec, hit_m, hit_n 0 differ vs stock, copy 0 differ, mismatch differs, new vs old r3 0/600 each. MALLOCLOG (`mlog.log`, `mlog338*.log/txt`): zzz 3.00/3.00, mvp 2.29/2.29, br 2.00/2.00, gl_x 0.00/0.00 (no probe before the gl_ return), live 0; #338 miss 2.00/2.00 12000 B malloc = 12000 B freed, hit 11600/11600, _bka 13200/13200, live 0 B, rebuilt == stock.

## Note (Dec 13, from coordinator)
us_b7f2a7aa also contains a separate defect in _lAddToTree (G's batch, see issue to be filed by G); findbind results above concern only these two functions; fixed final image sha to follow
The glprog rz/imp/ctx reruns on this image (d_b7 on the G5) are labelled "image us_b7f2a7aa incl. _lAddToTree defect".
