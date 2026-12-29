# j525: GLDriver dash168 solo, 106 rows typed i (fork H, Dec 29)

Run tags gld_dash168r_{a,b} (G5 ~/rung3/fnf_F/h7/), one launch per leg (j525 job), 300 trials, head+same+rot (rot partner = next ledger row), anchor _gldAllocVertexBuffer 1b1e0 1b090, binary fnfuzz_stubfn_cov10 d8322550, stock 5d63b5e3 vs head 20782dd9, ledger md5 7b529b42 (led.tsv, retchk: 0 retyped, 0 missing), blocks md5 1b7ef45d. a and b are byte-identical on head, same and rot; eval_a.tsv == eval_b.tsv.

Result: 23 PASS, 83 fail. Recorded as run gld_h7_f525_dash168r_a (PASS rows only): SUPPLEMENTARY native evidence (coordinator Dec 29). The 23 rows are already PROVEN-STATIC (14) or PROVEN-SEMANTIC (9; kept by smt_label_keep.tsv, same precedent as ParseSymbolTable__ChangeChunk). No state change, strict unchanged.

## The 83 failures by gate (eval_a.tsv; gates: real/same DT 0, stock-normal >=20, rot both-normal >=20, blocks hit == total, a/b identical)
| gate failures | rows | list |
|---|---|---|
| rot both-normal <20 only | 32 | list_rot_lt20_ring_candidates.tsv (first 32) |
| rot <20 + blocks incomplete | 8 | list_rot_lt20_ring_candidates.tsv (last 8), list_blocks_incomplete.tsv |
| blocks incomplete only | 7 | list_blocks_incomplete_only.tsv |
| stock-normal <20 + rot <20 | 4 | list_stock_normal_lt20.tsv |
| stock-normal <20 + rot <20 + blocks incomplete | 32 | list_stock_normal_lt20.tsv, list_blocks_incomplete.tsv |
| real or same DT | 0 | - |
| a/b differences | 0 | - |
Requests to G: partner rings for the 40 rot-only rows (32 + 8; the 8 also need block specs), specs/args for the 47 blocks-incomplete rows, and a way to reach a normal exit for the 36 stock-normal<20 rows. No real-DT row exists in this run.
