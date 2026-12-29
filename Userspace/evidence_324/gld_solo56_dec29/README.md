# GLDriver solo batches 5 and 6 (G, Dec 29 08:2x PST)

Same form as batches 3/4 (`../gld_solo34_dec29/README.md`): selection by `selbatch.py` (changed only: exclusions now include ledgers of batches 1-4; batch numbers 5,6), `mkgld_solo5.py`/`mkgld_solo6.py` (ids 50100..50199 and 50200..50299), argshape/pc by base-register scan.
Pool: 1824 NO-EVIDENCE GLDriver rows - 300 already used in batches 1-4 - 40 head-name mismatches - 11 need-d = 1473 rows; ordered shape then size; batch 5 = pool[0:100], batch 6 = pool[100:200]; all shape `calls`.
Typed per exact2 ret-need (need '-' -> v, i/iu -> i; need d excluded).
Head addresses: all 200 equal the head image symbols by name (`emu/gld/h7_gld` md5 20782dd9; 0 mismatches). Stock image `stock_gld` 5d63b5e3.
Blocks: stock true-extent leaders via mkleaders.py (batch 5 = 200 leaders, batch 6 = 206). Anchor `_gldAllocVertexBuffer 1b1e0 1b090`. No spec (use `../dash168_dec29/empty.spec` 00bb6193), typed a/b, 300 trials, gates real/same DT 0, rot both-normal >= 20, blocks hit == total.
Rows that fault before covering all blocks will fail the blocks gate and need specs (as batches 3/4).
