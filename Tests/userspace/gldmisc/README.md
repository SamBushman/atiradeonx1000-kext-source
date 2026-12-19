# gldmisc - GL-API regression cases for dispatch-only GLDriver entry points (fork G, Dec 19)

`gldmisc [bitmap|query|fence|dxt|all]` runs on a CGL pbuffer context (plain ssh, no window) and prints one deterministic checksum line per case.
`GLMISC_STKFILL=<hex>` fills 64 KB of stack before every GL entry the cases make; `GLMISC_DUMP=1` lists every lit pixel of each bitmap case.
Build on the G5: `gcc -std=gnu99 -o gldmisc gldmisc.c -framework OpenGL -framework ApplicationServices`.

Expected output = the STOCK userspace set (swap_head/stock) at every fill: `bitmap.stock.expected` (183 glBitmap cases: 9 widths x 5 heights x 4 unpack alignments + skip/rowlen/blend, fog, invalid raster),
`query.stock.expected` (occlusion query), `fence.stock.expected` (APPLE fence). Compare the output after dropping the `renderer` line.

* **xorig/yorig spec (#380):** `glBitmap(w,h,1.5,0.5,2,1,bm)` at raster (3+wi, 2+hi) must light exactly the pixels stock lights; the head3xx4 image (xorig/yorig = 0.0 locals) differs in 122/183 cases, head3xx5 (fix) in 0.
* `dxt` has no golden file: stock and rebuilt both depend on the stack fill (stock defect, see the stock-driver-bug issue) and stock rejects non-multiple-of-4 sizes where the rebuilt accepts them (D01 NPOT backport).
