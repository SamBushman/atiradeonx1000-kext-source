## Symptoms
glTexSubImage2D into a 4x2 GL_RGBA8 texture (sub-rect x=1,y=0, 2x2) with a non-RGBA client format (GL_RED/GREEN/BLUE/ALPHA/RGB/BGR/LUMINANCE/LUMINANCE_ALPHA/ABGR/BGRA, all client types 0x1400-0x1406, plus packed types) reads back different texels on the rebuilt GLDriver than on stock. Example t=GL_BYTE f=GL_RED: stock `0e0000ff 0f0000ff 490000ff bd0000ff f70000ff 830000ff bd0000ff a30000ff`, rebuilt `0e0000ff 480000ff 000f0000 000f00ff f70000ff 800000ff 00830000 009300ff` (bytes land at wrong offsets / shifted, as if row pitch or component stride of the converted upload is wrong). 95 of 450 (type,format) rows differ; RGBA/GL_RGBA8 pair equal.
## Data collected
- Harness Tests/userspace/gldmisc `pixels` case (branch gleng-texenvf-param-381), stock vs head3xx5, fills 0/5a5a5a5a/a5a5a5a5: stock is fill independent and stable; rebuilt is stable (not fill dependent).
- Mix matrix: stock GLDriver + head3xx5 GLEngine (mixTE) == stock (0 differing rows); head3xx5 GLDriver + stock GLEngine (mixTG) differs. So the defect is in the rebuilt ATIRadeonX1000GLDriver, not GLEngine.
- Same 92 rows differ on GLDriver images bb5744bd, 2f9b2c2f, 7b1e5f11, d8246b31, 1d4ef550 and the installed gl2 set: pre-existing in the rebuilt corpus, not a recent regression.
- glTexSubImage_impl is the entry (part_005.c:5824).
## Success criteria
pixels case byte-equal stock vs rebuilt for all rows; root cause found by decode of the rebuilt vs stock conversion/upload path, no guard.
## Prior progress
Located by cmpimm residual rows for pixel type/format constants (0x8033/0x8034/0x8361-0x8368). Root cause not yet decoded.
