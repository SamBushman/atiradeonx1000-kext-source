# #384 DXT closeout evidence: head3xx7 vs stock (Dec 19 22:39 G5 swap window, gl2 restored + md5-verified)
`gldmisc dxt` (134 result rows) at fills 00000000, 5a5a5a5a, a5a5a5a5 on the stock set and on head3xx7:
- stock: fill 5a5a5a5a differs from fill 0 in 94 rows; fill a5a5a5a5 equals fill 0 (0 rows)  [same as the issue's data]
- head3xx7: 130 rows differ between fill 0 and 5a5a5a5a; a5a5a5a5 equals fill 0.  130 = 94 + 36 (the 36 NPOT rows below, which only the rebuilt accepts)
- head3xx7 vs stock at EACH of the three fills: 36 of 134 rows differ, ALL of them 7x5 and 13x17 images: stock rejects non-multiple-of-4 sizes (err 0501, comp=0) where the rebuilt compresses them (D01 NPOT backport, documented). The other 98 rows are byte-identical to stock at every fill, including the 94 fill-dependent ones: the rebuilt reproduces stock's uninitialised-padding dependence exactly (same rows, same values).
Not established: which padding word reaches the compressor output (libGLImage is Apple code; no watchpoint run).
Decision (coordinator, Dec 19): stock behaviour preserved; no zero-init in the head; experiments gld-readback-desc-pad-383 / gld-makeresident-lookupblk-383 documented only.
