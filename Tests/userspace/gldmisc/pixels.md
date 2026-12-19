# gldmisc pixels case: expected output (fill 0)

`pixels.stock.expected` = stock Tiger GLDriver/GLEngine/libs, `GLMISC_STKFILL=00000000 gldmisc pixels` (G5, Dec 19).
`pixels.head3xx6.f0.txt` = head3xx6 (GLDriver 1d30c6ac, #383 fix). Byte-equal except 3 `pxv` rows (t=8032/8362/8363, f=80e0 GL_BGR packed) which come from libGL.dylib (mixL_libGL. swap isolates them), not GLDriver.
Fill-5a rows differ in stock itself (uninitialised stack, same class as #384): compare at fill 0.
