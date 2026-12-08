# OpenGL 2 backport #9 - NPOT GL_TEXTURE_2D REPEAT (Dec 8 2026)

Leopard reverse engineering (static): Leopard's gldTextureMakeResident has the same wrap restriction (REPEAT/mirror on NPOT) and no hardware NPOT enable bit; it returns 1 and leaves such textures non-resident. Mesa r300 (open source, read this session) sets npot_textures=false even on R500 and emulates NPOT wrap in the fragment shader (REPEAT = fract(coord)). Tiger implementation follows the Mesa design.

Implementation (GLDriver, commit 726cf2dc): gld_npotRepeatMask (part_005.c) = REPEAT axes of an NPOT non-mipmapped 2D texture; sampler programmed CLAMP_TO_EDGE for those axes; ilEmitNpotWrap (part_018.c, hooked in ilRewriteForTextureState, NOT ilAssembleProgram) emits [rcp/mul if projective | mov] + frc before the fetch; recompile keys: FF key word B bits 8-9 (gld_updateTextureUnitState), ARB per-unit key bits 8-9 (gldValidateTextureUnits + store at compile). Caps bit for ARB_texture_non_power_of_two set.

Results (redirect harness, env ut_env_npot4): Tests/gl/npot_probe.c - FF R1-R5 and ARBfp P1-P4 all 0 mismatches (REPEAT first, CLAMP after, REPEAT again, POT control). Before the hook the same REPEAT rows showed 161/225 mismatches (coordinates clamped).
GL suite: 83/84 identical to glpi6_gl; the one difference is gl_feature_texture_fbo_quirks_test quirk3 "NPOT glTexImage2D no longer rejected" - the intended change.
Not done: mirrored wrap modes and mipmapped NPOT filters stay unsupported (texture non-resident); GL_EXTENSIONS string entry.

## Mipmapped NPOT 2D: hardware path found and implemented (Dec 8)

First attempt (Mesa-style per-level strides, own uploader copied from the single-level path) failed for every layout, even for a POT chain forced through it. Static reading of the stock POT mip loop (part_005.c, gldTextureMakeResident) showed what that uploader lacked: per level it writes a render-target packet and a texture-state packet into the backing (record +0x00/+0x18 = dword offsets, +0x04 data offset, +0x08/+0x0c/+0x10/+0x14 sizes, +0x1c ptr), and sets backing +0x35/+0x34/+0x17 and header sizes.

Experiment that fixed the design (hardware behaviour, commit 3b21e6f7, `NPOT_W/NPOT_H` overrides of TX_FORMAT0 on the stock path, now removed): a stock 128x64 POT chain with TX_FORMAT0 reprogrammed to 100x60, 100x64, 128x60 and 127x63 samples levels 0-5 correctly. So the hardware derives mip level offsets from the power-of-two padded layout; the programmed TXWIDTH/TXHEIGHT only set the real size (coordinate scale, clamping, minified level sizes).

Implementation (commits 091b117e and predecessors): mipmapped GL_TEXTURE_2D with a non-power-of-two base size (`gld_npotMipChain`) goes through the stock POT mip upload loop unchanged except that
- the log2 size fields (+0x60..0x62, +0x64..0x66) are replaced by the log2 of the size rounded up (`gld_texLogField`), so strides/rows/offsets/backing size are the POT-padded ones;
- each level's real size (`gld_npotMipLevelDim`) is copied into its padded slot, never through the contiguous block-copy (first run crashed in memcpy, EXC_BAD_ACCESS, because the block copy used the padded size);
- texture+0x3e (pitch) = 0, so TX_PITCH_EN stays off; TX_FORMAT0 keeps the real size (gld_buildTextureHardwareState NPOT branch);
- gldTextureMakeResident no longer flags mip filters; mirrored wrap still flags (software fallback);
- the REPEAT shader emulation (`gld_npotRepeatMask`) now also applies to mipmapped textures.

Results (Tests/gl/npot_probe.c, redirect harness, gld_091b117e): L2/L4/L5/L6 explicit per-level colours correct for every level whose draw size has an unambiguous LOD (the remaining mismatches are probe LOD-rounding artefacts: 1-texel-high levels and the L1 POT control also mismatch there); M2-M7 (LINEAR_MIPMAP_LINEAR/NEAREST, GENERATE_MIPMAP, glGenerateMipmapEXT, CLAMP and REPEAT x2, minified) 0 outside tolerance; R1-R5, P1-P4 0 mismatches; renderer stays "ATI Radeon X1900 OpenGL Engine" (no software fallback).

### Upload cost of the NPOT mip path (Tests/gl/npot_upload_bench.c, Dec 8)

Full RGBA8 chain re-specified + one draw per iteration (the driver uploads lazily at the draw), ms per iteration, redirect harness, G5:

| size | generic converter (091b117e) | row-by-row memcpy (1e4192a8) |
|---|---|---|
| POT 1024x512 (block-copy path, control) | 49.70 | 49.65 |
| NPOT 1000x500 | 47.96 | 47.66 |
| POT 256x128 | 3.28 | 3.16 |
| NPOT 250x120 | 3.09 | 2.93 |

NPOT uploads cost the same as POT; the row-copy fast path is ~1-5% faster than the generic converter (near the noise level), so the skipped contiguous block copy has no measurable impact. The dominant cost is elsewhere (engine-side image handling in glTexImage2D). The block copy itself cannot be used for NPOT levels: destination rows are padded to the power-of-two stride while source rows are the real width.

### Caps check after a software fallback: reproduced (Tests/gl/npot_fallback_probe.c, Dec 8, gld_1e4192a8)

```
[F1] NPOT CLAMP before any fallback:   glTexImage2D 100x60 ok, draw on "ATI Radeon X1900 OpenGL Engine"
[F2] NPOT MIRRORED_REPEAT:             glTexImage2D ok, draw renderer "Apple Software Renderer"  (fallback)
[F3] NPOT 80x40 CLAMP afterwards:      glTexImage2D -> error 0x0501 (GL_INVALID_VALUE)   <-- the defect
[F4] NPOT 90x50 REPEAT afterwards:     glTexImage2D ok, draw back on the X1900 renderer
```
So the mirrored NPOT draw switches the context to the software renderer, the first NPOT glTexImage2D issued while it is active is rejected (software renderer caps lack ARB_texture_non_power_of_two bit 19), and the context returns to the hardware renderer at the next draw.
