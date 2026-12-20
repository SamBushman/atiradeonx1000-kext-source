# Hole isolation: what counts (G, Dec 20, coordinator ruling)
Credited as ISOLATION-TESTED: only the 51 `identical` + 22 `identical excluding layout-dependent trials` rows of holes_isolation.tsv (73 rows).
NOT credited: 83 single-word holes (static compare only), 7 no-h7-location rows, 3 candidate rows below (unless shown otherwise here).

## The 3 candidate rows (exit-label difference only; per case, resolved targets in both images)
- unsym_dc7ac (stock 0xdc7ac, 12 B) vs h7 0xf4188: words 1-3 identical (`rlwinm r4,r4,6,0,25; stmw r30,-8(r1); add r3,r3,r4`). Stock: execution falls through to 0xdc7b8 = stock `_gleInvertMatrix_601_body` entry (ledger row GLEngine _gleInvertMatrix_601_body 0xdc7b8, 1320 B). h7: word 4 is `b _gleInvertMatrix_601_body` (0xf4194 -> 0xf9500 = h7 body entry, nm). The tool stops at pc outside the hole: stock at the body (body,0), h7 at the `b` word still inside the h7 function (_gleInvertMatrix_601,12). Same register/memory state at the hand-over; the body itself is a separate function (stock 0xdc7b8 / h7 0xf9500, ledger NO-EVIDENCE DIFF-LEN) and is NOT claimed here. So: hole prologue identical; continuation target = the body entry in both images. State: isolation-tested for the 3 words only.
- unsym_f3c54 (stock 0xf3c54, 12 B) vs h7 0x1157f0: same structure (`rlwinm r5,r5,8,0,23; stmw r26,-24(r1); add r5,r4,r5`), stock falls through into 0xf3c60 = stock `_gleSelectLineLoop_body` (ledger row 0xf3c60, 112 B); h7 word 4 `b _gleSelectLineLoop_body` (0x1161b0). Same conclusion.
- unsym_dd9c0 (stock 0xdd9c0, 12 B) vs h7 0xf4198: `addi r4,r4,0xf; rlwinm r4,r4,0,0,27; b <stub>`: stock `b 0x108338` and h7 `b 0x12ca84`: both are the dyld symbol stub `_realloc` (stock dis line `bl 0x108338 ; symbol stub for: _realloc`, h7 dis line `bl 0x12ca84 ; symbol stub for: _realloc`). The tool labelled the two stub addresses by nearest symbol (stock `_gliSwapBuffers+2136`, h7 `restFP+3508`), which is why they looked different. Resolved target in both images = `_realloc` stub. Isolation-tested (same 3 words, same stub).
(Residual: for dc7ac/f3c54 the continuation into the body is not exercised; if the coordinator wants those two held back, treat as static-class only.)

## The 7 no-location rows -> NOT-ESTABLISHED unless noted
- _raw_entry_5da00, _raw_entry_5dbf0: decoded (README.md line 12): differ in 3 words by PIC-relative vs absolute access to one `__literal8` constant (same value); static argument, no isolation run -> NOT-ESTABLISHED for isolation.
- _raw_entry_f9f90: extent corrected to 208 B, word compare identical (static); no isolation run.
- unsym_25f34, unsym_52e80, unsym_cc1f8, unsym_fa060: no h7 match found -> NOT-ESTABLISHED.
