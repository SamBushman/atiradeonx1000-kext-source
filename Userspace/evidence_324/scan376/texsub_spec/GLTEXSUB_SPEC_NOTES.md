# glTexSubImage_impl directed spec notes (fork G, Dec 19)

Function: stock 0x369f0, 9972 bytes (ledger), corpus Userspace/ATIRadeonX1000GLDriver/ppc/part_005.c (1565 lines). Static read of the corpus C; NOT yet validated by a run. `branch_conditions.txt` lists every top-level condition with its corpus line number (line numbers of /tmp extraction of the function, offset 0 = `int glTexSubImage_impl`).

Signature: (ctx, texture, face, level, xOffset, yOffset, zOffset, width, height, depth, pixelFormat, pixelType, pixels, rawTransfer, sourceSurface).

## Required objects
- ctx: `GLD_mutex` (pthread mutex locked/unlocked at entry/exit), stream callbacks `GLD_streamAllocate`, `GLD_streamSetCurrent` (called through function pointers at ctx offsets), `GLD_commandStream`, `GLD_streamCurrent`, `GLD_dataCursor/GLD_dataLimit/GLD_dataBase/GLD_dataRefillCount`, `GLD_lastHeader`, `GLD_engineState`, `GLD_colorFormatIndex`, `GLD_updateFlags`, `GLD_contextBufferMap`, `GLD_ringMap/GLD_writeCursor`, `GLD_connect` (IOConnect handle for `_io_connect_method_scalarI_scalarO` selector 0x12), plus the 40 saved-register mirrors (`GLD_gb_*`, `GLD_vap_*`, `GLD_tx_*`, `GLD_us_out_fmt_*`, `GLD_rs_*`, `GLD_sc_*`, `GLD_zb_*`, `GLD_rb3d_*`, `GLD_ga_*`, `GLD_fg_*`) read and re-emitted around the blit (65 distinct GLD_ names).
- texture: `texture[0xc]` (+0x48 bit 0x8000, +0x6d byte), `texture[0xd]` storage record (+0x15 flags 0x4/0x18, +0x16 kind: 6 = shared/skip), `texture[0xe]` byte = hw format code, `texture+0x39` bits 7 (residency: nonzero -> gldTextureMakeResident), `texture+0x3e`, `*texture`+0xc (size).
- level record (gldTextureFormatEntryForLevel(ctx,texture,face,level,0)): +0x10 (bits >>27), +0x14 (low 3 bits = bpp shift; bit 8 = tiled), +0x18 (>>30 swap mode), +0x20 (0x400000 flag). Returns 0 -> early exit.

## Paths (entry condition -> body)
1. `sourceSurface == NULL` (lines 246-1090): CPU/streaming upload.
   - requires levelRecord != 0, storage kind != 6 (after optional MakeResident), `depth == 1`, `width <= 0x1000`, (`width <= 0x800` or bpp shift < 4), level record tiled bit clear.
   - sub-path A: `gldTextureFormatCodeFromFormatType(pixelFormat,pixelType) == texture byte 0xe` and bpp shift < 3: chunked loop, `chunkRowsHw = 0x10000/rowPitch`, rowPitch = (width<<bppShift)+0x23 &~0x1f; per chunk the data buffer refill (dataLimit <= cursor+chunkBytes+0x80) calls `_io_connect_method_scalarI_scalarO(connect, 0x12, ...)` and, after 2 refills, `gld_submitRing`.
   - else: fall through to the generic path below.
2. generic / surface path (lines 1092-1558): `srcHwFormat == 0` exit; `height <= 0x1000`; level-state record dims `+0xa4/+0xa6 <= 0x1000`; `levelRecordB+0x18 & 0x10000` must be set; float edge tests (xBegin/xEnd/yBegin/yEnd conversions through fctiwz, 2147483648.0 clamps); `pixelFormat == 0x1908` requires `pixelType == 0x1406` (GL_RGBA/GL_FLOAT) else exit; `alignedOk` required; destination storage flags (+0x15 & 0x18, 0x4); format-table lookups through the PIC base (`0x352c`, #383); blit packet emission with the saved-register mirrors; final `texture[0xc]+0x48 & 0x8000` tail.

## Mocks the harness needs (fnfuzz graph spec)
`gldTextureFormatEntryForLevel`, `gldTextureMakeResident`, `gld_emitSingleUnitBinding`, `gldTextureFormatCodeFromFormatType`, `gld_submitRing`, `_pthread_mutex_lock/unlock`, `_io_connect_method_scalarI_scalarO`, libGLImage `glgProcessPixels` (ctx+0x31a8 pixel-op block, see #384 for the descriptor layout), ctx stream-allocate/set-current callbacks. The stock/rebuilt `#383` difference sits in the PIC-base table reads (0x3c00/0x3c14/0x3544), so a spec that reaches the blit packet emission must also supply `textureFormatTable` data at the corpus anchor (stock anchor 0x1d6a08 = table - 0x352c).

## What I could not establish statically
- Which of the 43 top-level branch targets gldmisc `pixels`/texsub cases reach (needs a gdb coverage run on G5; I am not launching on G5).
- Reachability of the surface path (`sourceSurface != NULL`) from the public API: only the QE/surface-backed texture paths set it.
