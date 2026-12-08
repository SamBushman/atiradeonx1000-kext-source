# OpenGL 2 backport #9 - NPOT GL_TEXTURE_2D REPEAT (Dec 8 2026)

Leopard reverse engineering (static): Leopard's gldTextureMakeResident has the same wrap restriction (REPEAT/mirror on NPOT) and no hardware NPOT enable bit; it returns 1 and leaves such textures non-resident. Mesa r300 (open source, read this session) sets npot_textures=false even on R500 and emulates NPOT wrap in the fragment shader (REPEAT = fract(coord)). Tiger implementation follows the Mesa design.

Implementation (GLDriver, commit 726cf2dc): gld_npotRepeatMask (part_005.c) = REPEAT axes of an NPOT non-mipmapped 2D texture; sampler programmed CLAMP_TO_EDGE for those axes; ilEmitNpotWrap (part_018.c, hooked in ilRewriteForTextureState, NOT ilAssembleProgram) emits [rcp/mul if projective | mov] + frc before the fetch; recompile keys: FF key word B bits 8-9 (gld_updateTextureUnitState), ARB per-unit key bits 8-9 (gldValidateTextureUnits + store at compile). Caps bit for ARB_texture_non_power_of_two set.

Results (redirect harness, env ut_env_npot4): Tests/gl/npot_probe.c - FF R1-R5 and ARBfp P1-P4 all 0 mismatches (REPEAT first, CLAMP after, REPEAT again, POT control). Before the hook the same REPEAT rows showed 161/225 mismatches (coordinates clamped).
GL suite: 83/84 identical to glpi6_gl; the one difference is gl_feature_texture_fbo_quirks_test quirk3 "NPOT glTexImage2D no longer rejected" - the intended change.
Not done: mirrored wrap modes and mipmapped NPOT filters stay unsupported (texture non-resident); GL_EXTENSIONS string entry.
