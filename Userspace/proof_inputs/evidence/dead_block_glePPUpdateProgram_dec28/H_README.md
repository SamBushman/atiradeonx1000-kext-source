# Independent re-verification: 3 dead blocks of stock `_glePPUpdateProgram` (H, G5 Dec 28)

Claim (G, afeab7758 `dead_block_dec28/README_PPUpdateProgram.md`, `prove_dead_ppup.py` md5 dcb943b3...): stock GLEngine 02f4a285 blocks 0x25cf8, 0x25f08, 0x25f1c are unreachable. Own code, capstone, no use of G's script (`H_verify_dead_block_ppup.py`, `H_ppup_tables.py`, outputs `.out`).

Conditions of the coordinator ruling:
1. Static proof with md5'd evidence: G's (z3 unsat, G's evidence dir).
2. Independent re-verification (this directory):
   - Ladder 1 (0x25cd8..0x25cf8): `r2 = rlwinm(r0,0x17,0x1e,0x1f)` (0..3), `cmpwi r2,1; beq; bgt; cmpwi r2,0; beq; b 0x25f90@0x25cf8`. Fall-out needs r2 signed <=1, !=1, !=0, i.e. r2<0: impossible for a 0..3 value. No branch, anywhere in the stock __text, targets 0x25cdc..0x25cfc (nothing can bypass the rlwinm); r2 is not written between 0x25cd8 and 0x25ce0.
   - Ladder 2 (0x25eec..0x25f20): `r0 = rlwinm(r8,0x12,0x1e,0x1f)` (0..3). 0x25f08 needs r0<=1,!=1,!=0 (impossible); 0x25f1c needs r0>1,!=2,!=3 i.e. r0>=4 (impossible). The only branch into 0x25ef0..0x25f20 is the ladder's own `bgt` 0x25efc -> 0x25f0c.
   - No direct branch in the whole __text targets 0x25cf8, 0x25f08 or 0x25f1c; no aligned image word equals any of them.
   - The 4 `bctr` (0x25bb0, 0x25c44, 0x25d7c, 0x25e94) use relative tables at bctr+4 (17+7+6+6 = 36 entries, target = table address + signed entry); none targets a dead block (`H_ppup_tables.out`).
3. Dead in STOCK: yes (above). Head has no counterpart (G's manual disassembly: failing compares branch to the common exit 0x28b20); head analysis not required by the ruling.
4. Row note and disclosure counter: added at the native ingest of the `_glePPUpdateProgram` rows.

Image: stock GLEngine md5 02f4a2854a95be1f2853baeb99ae22b3 (`~/g5logs/fnf_237/gleng_bins/GLEngine_stock`).
