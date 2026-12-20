# D39 evidence: pixels case, head3xx7 vs stock, three stack fills (G5 window 22:41:28-22:41:43, gl2 restored and verified)
450 rows per run (`gldmisc pixels`, GLMISC_STKFILL = 00000000 / 5a5a5a5a / a5a5a5a5), files pixels.<set>.<fill>.out, log win_px.log.
- fill 00000000: head3xx7 == stock on 447/450; the 3 differing rows are t=8032/8362/8363 f=80e0 (stock bug #385, preserved).
- fill a5a5a5a5: identical result to fill 0 in both images (same 447/450, same 3 rows).
- fill 5a5a5a5a: stock differs from its own fill-0 run in 99 rows; head3xx7 differs from its own fill-0 run in 101 rows.
  head3xx7 vs stock at 5a: 109 rows differ = the 3 #385 rows + 106 rows differing only in the ti=/ts= (texture-image readback digest) fields.
  In those rows stock's ti= varies from row to row (stack-garbage dependent); head3xx7's ti= is the constant e4a32a45 (zeroed descriptor word).
- So the statement "no tested behaviour differs from stock" holds at fills 0 and a5a5a5a5 and does NOT hold at 5a5a5a5a: there stock's readback result depends on stack contents.
  Whether the 4th descriptor word (+0x1c) is the cause is not established (other uninitialised words of the #384/#385 family are in the same path).
