# OpenGL 2 backport #9 - NPOT GL_TEXTURE_2D REPEAT (Dec 8 2026)

Leopard reverse engineering (static): Leopard's gldTextureMakeResident has the same wrap restriction (REPEAT/mirror on NPOT) and no hardware NPOT enable bit; it returns 1 and leaves such textures non-resident. Mesa r300 (open source, read this session) sets npot_textures=false even on R500 and emulates NPOT wrap in the fragment shader (REPEAT = fract(coord)). Tiger implementation follows the Mesa design.

Implementation (GLDriver, commit 726cf2dc): gld_npotRepeatMask (part_005.c) = REPEAT axes of an NPOT non-mipmapped 2D texture; sampler programmed CLAMP_TO_EDGE for those axes; ilEmitNpotWrap (part_018.c, hooked in ilRewriteForTextureState, NOT ilAssembleProgram) emits [rcp/mul if projective | mov] + frc before the fetch; recompile keys: FF key word B bits 8-9 (gld_updateTextureUnitState), ARB per-unit key bits 8-9 (gldValidateTextureUnits + store at compile). Caps bit for ARB_texture_non_power_of_two set.

Results (redirect harness, env ut_env_npot4): Tests/gl/npot_probe.c - FF R1-R5 and ARBfp P1-P4 all 0 mismatches (REPEAT first, CLAMP after, REPEAT again, POT control). Before the hook the same REPEAT rows showed 161/225 mismatches (coordinates clamped).
GL suite: 83/84 identical to glpi6_gl; the one difference is gl_feature_texture_fbo_quirks_test quirk3 "NPOT glTexImage2D no longer rejected" - the intended change.
Not done: mirrored wrap modes and mipmapped NPOT filters stay unsupported (texture non-resident); GL_EXTENSIONS string entry.

## Mipmapped NPOT 2D: investigation and result (Dec 8, later)

Mesa r300 reference (r300_texture_desc.c, r300_texture.c fetched to ~/g5logs/mesa_r300): NPOT 2D textures use stride addressing (TX_PITCH_EN, format2 = stride-1) and mipmaps are laid out per level with pitch = align(minify(width)*bpp, 32) and each level's height padded to a power of two. AMD R3xx register doc (TX_FORMAT0 TXWIDTH/TXHEIGHT): "When mipmapping, must be a power of 2 or padded to a power of 2 in memory". 3D/cube NPOT in Mesa are padded to POT and sampled with a TEXSCALE constant in the shader.

Experiment (commits 2186ddef..ff7646f2, reverted; source of the experimental uploader `gld_uploadNpotMips` is in that history): a copy of gld_uploadTextureLevel that uploads the whole chain with env-selectable layouts (NPOT_MODE), optional TX_PITCH_EN off (NPOT_NOPITCH), padded POT size in TX_FORMAT0 (NPOT_PAD), data-region fill pattern + decode probe (NPOT_FILL, Tests/gl/npot_probe.c D cases) and hw-state/backing dumps. Probe L1-L6 (explicit solid-colour levels, NEAREST_MIPMAP_NEAREST).

Results:
- Level 0 always correct (pitch = 416 bytes for 100 texels verified by the decode probe: offset = y*416 + x*4).
- Levels >= 1 never correct for ANY layout: Mesa layout (A X 0), padded pitch, POT-padded rows, POT-padded TX_FORMAT0 size, with and without TX_PITCH_EN. Even a 128x64 POT texture forced through the experimental uploader (layout identical to the stock POT chain: level offsets 0, 0x8000, 0xa000 ... verified against a dump of the stock POT backing) fails. So the failure is not the layout formula.
- Hardware state is fine (NUM_LEVELS = levels-1 in TX_FORMAT0 bits 29:26, matches the stock POT texture).
- Diff of the backing header against the stock POT path shows what the experiment lacks: the stock chain writes per-level packet streams (level table entries +0 and +0x18 point into per-level state packets, header region 0x1420 instead of 0xda0) and sets backing+0x35 (level count) and +0x15 (tiling flags 0x0c). The single-level template has none of these; adding the level count made the process hang in the GPU (killed, G5 stayed up). Continuing means hand-building per-level packet streams for a surface the hardware ignores for sampling: not worth the GPU-hang risk.

Conclusion: mipmapped NPOT 2D stays on the existing fallback (texture not resident -> software renderer, correct but slow). A hardware path would be Mesa's 3D/cube approach: physical POT padding through the proven stock POT upload/state path plus a per-sampler coordinate scale constant in the shader. That needs (a) engine log2 fields rounded up for NPOT, (b) padded source buffers, (c) a shader scale constant per unit (IL literal keyed in the variant key or a new state constant). Not started.
