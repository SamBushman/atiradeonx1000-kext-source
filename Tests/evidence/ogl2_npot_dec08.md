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

### Mirrored wrap in hardware: implemented (Dec 8, commit a4fa6786 + test commits)

The IL (opcode table recovered from the driver's own IL disassembler, part_020.c ildis*) has source constants and modifiers, so no shader constant register is needed: swizzle selector 5 reads 1.0 (4 reads 0.0); source modifiers `_bias` (bit 17, x-0.5), `_x2` (bit 18), `_abs` (bit 20), per-component negate (bits 3/7/11/15). GL_MIRRORED_REPEAT on an NPOT axis is `|frc(t) - 2*frc(0.5*floor(t))|`, emitted by `ilEmitNpotWrap` as: `frc f,t ; add h,t,-f ; mul h,h,(1.0)_bias ; frc h,h ; add h,f,-(h)_x2 ; mov t.axes,|h|` (36 words), then the existing FRC for REPEAT axes. The hardware sampler is programmed CLAMP_TO_EDGE for mirrored axes (mirrored neighbours at the seam equal the edge texel, so linear filtering is exact there, unlike REPEAT). `gld_npotRepeatMask` now returns bits 0/1 = REPEAT S/T, bits 2/3 = MIRRORED_REPEAT S/T; the key words (glContext unit +0x18ac bits 8-11, program record +0x16f4+unit*4) carry the 4-bit mask. MIRROR_CLAMP* modes (0x8742/0x8743/0x8912) still fall back to software.

Bug found on the way (existing since the REPEAT work): an ARB fragment program compiled once for one NPOT wrap mask was never recompiled when the bound texture's mask changed (gld_compileFragmentProgram only recompiled on instance flag 0x119; the part_007 key compare sits on a path ARBfp does not take). The earlier "CLAMP after REPEAT" ARBfp cases passed only because their coordinates stay below 1.0. Fixed: gld_compileFragmentProgram compares each unit's current wrap mask with the mask baked into the compiled program and forces a recompile; the compile now always records the mask (it skipped zero, leaving stale values).

Results (gld_a4fa6786 redirect harness): FF R1-R9, Ra and ARBfp P1-P9, Pa all 0 of 225 mismatches, including strict switching sequences (REPEAT -> MIRROR -> REPEAT -> CLAMP x2, clamp must not wrap); M2-M7 and L cases unchanged. npot_fallback_probe: the mirrored draw stays on the X1900 renderer and the following NPOT glTexImage2D succeeds (error 0x0000), so the caps-after-fallback rejection no longer triggers for NPOT textures.
