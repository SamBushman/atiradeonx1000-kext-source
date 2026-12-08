# OpenGL2 backport: live probe on the STOCK driver (Dec 7 2026)

Program: `Tests/gl/ogl2_probe.c` (GLUT client, no driver or install change). G5 on stock kext (md5 9c7a9fff, loaded at 0x541000), stock GLDriver (md5 5d63b5e3) and stock GLEngine (md5 02f4a285). Run through Terminal in the Aqua session. Output: `dec07_ogl2_probe/stock_final.txt` (final run). Earlier runs are in `~/g5logs/final_eval/dec07/ogl2_probe/` on the dev machine.

## Results (final run)
`GL_VERSION 1.5 ATI-1.4.19`, GLSL `1.10`. Advertised: EXT_framebuffer_object yes, ARB_draw_buffers no, ARB_texture_non_power_of_two no.

**A. MRT (ARB_draw_buffers behaviour) WORKS on the stock driver although it is not advertised.**
- `GL_MAX_DRAW_BUFFERS` = 4, FBO with two RGBA8 texture attachments complete (0x8cd5).
- `glDrawBuffersARB(2, {COLOR0, COLOR1})`: no GL error; `GL_DRAW_BUFFER0/1` read back as 0x8ce0/0x8ce1.
- GLSL 1.10 shader writing `gl_FragData[0]=(1,0,0,1)`, `gl_FragData[1]=(0,1,0,1)` compiles, links, draws with no GL error. Each attachment sampled onto the window: attachment0 = 255,0,0,255; attachment1 = 0,255,0,255. Both targets received their own output.

**B. NPOT 2D textures are rejected by GLEngine, as the static trace predicted.**
- 100x60 `glTexImage2D` returns GL_INVALID_VALUE (0x0501) for all four cases (NEAREST/clamp, LINEAR/clamp, NEAREST/REPEAT, mipmapped/clamp); the texture then samples as white (255,255,255,255).
- Control 64x64 2D samples correctly (0,0,255,255).
- NPOT RECTANGLE (GL_TEXTURE_RECTANGLE_EXT, 100x60, NEAREST/clamp) is accepted and samples correctly (0,0,255,255).

## Harness notes (so nobody repeats them)
- `glReadPixels` against an FBO returned nothing (sentinel untouched) or white, even for the control. This is the known stock quirk (ati-x1900-driver-quirks #4/#6). The probe therefore samples FBO attachments onto the window and reads the window.
- A plain `glClear` into an FBO texture did NOT show up when sampled (white), while a shader draw did. Not investigated; the MRT result above is from a draw, not a clear.
- GLUT tests must run inside the display callback after `glutMainLoop` starts.
- Run 3 aborted once with `malloc: vm_allocate(size=2496557056) failed` (rc 138) with the same binary logic as later runs; not reproduced in later runs, cause not established.
- Not run: NPOT cases that GLEngine would accept (needs the bit set), so the GLDriver NPOT path (clamp accepted, REPEAT/mipmapped flagged) is still untested live.

## What this changes
- #8: the whole MRT path works on stock. The only missing piece for GL_ARB_draw_buffers is the advertise bit (idx 22), at least for the 2-target FBO shader case tested. 3-4 targets, non-FBO draw buffers and the fixed-function path were not tested.
- #9: GLEngine's bit 0x80000 is the gate (stock rejects NPOT 2D with INVALID_VALUE). Whether GLDriver then renders NPOT 2D textures is the next live question and needs the bit set in a rebuilt GLEngine or GLDriver.

## Rebuilt GLDriver with the two bits set (Dec 7 2026, later) - redirect harness, nothing installed
Image: GLDriver `gld_c485a339` (commit c485a339: `gld_fillCapsBlock` word0 `|= 0xffffffff`, i.e. only bits 19 and 22 added) + GLEngine `gleng_p315b`, loaded through `gld_redirect.dylib` (env `~/rung3/ut_env_ogl2_c485a339`, G5). Build: 0 compile failures, code-model gate OK (0 nl_symbol_ptr). Control: the same probe under `ut_env_2593a8cd` (unchanged rebuilt pair) reproduces the stock results exactly. Outputs: `dec07_ogl2_probe/redirect_control_2593a8cd.txt`, `redirect_caps_bits_c485a339.txt`. Kernel and system install untouched; panic.log unchanged (243419).

| check | control (2593a8cd) | new (c485a339) |
|---|---|---|
| GL_ARB_draw_buffers / GL_ARB_texture_non_power_of_two advertised | no / no | yes / yes |
| MRT, 2 targets, gl_FragData[0..1] | correct | correct |
| NPOT 100x60 NEAREST/CLAMP: accepted; 225 pattern sample points | rejected 0x501 | accepted; 0 mismatch |
| NPOT 101x61 NEAREST/CLAMP: 225 pattern sample points | rejected | 0 mismatch when run first |
| NPOT 100x60 LINEAR/CLAMP | rejected | accepted, centre value plausible (not checked per texel) |
| NPOT 100x60 NEAREST/REPEAT, texcoord 0..2 | rejected | accepted but WRONG: 218 of 225 sample points mismatch (rows read as texel row 0) |
| NPOT 100x60 mipmapped (LINEAR_MIPMAP_LINEAR, GENERATE_MIPMAP) | rejected | still rejected, GL_INVALID_VALUE at glTexImage2D |
| size scan 12 widths x 6 heights, none a power of two, NEAREST/CLAMP | all rejected | all accepted |
| NPOT RECTANGLE | ok | ok |

Observed, not explained: in one run, 101x61 NEAREST/CLAMP raised GL_INVALID_VALUE at glTexImage2D when it came after a REPEAT texture (E3), but not when run first (E1) or in the size scan; 100x60 after the REPEAT texture was fine (E4). Cause not established.

Conclusions the data supports:
1. Setting the two bits is enough for MRT (#8) and for NPOT 2D with NEAREST/LINEAR + CLAMP_TO_EDGE (#9).
2. #9 is NOT done: REPEAT-wrapped NPOT textures sample wrongly, mipmapped NPOT is rejected, and one state-dependent GL_INVALID_VALUE is unexplained.
3. Advertising GL_ARB_texture_non_power_of_two while REPEAT is wrong could make applications that test the extension render incorrectly. This image must not be installed as is; it is a test image only. Not tested: the GL suite or any game against this image.

## Draw buffers only (#8): bit 22 set, bit 19 left clear (Dec 7 2026, later)
Images (all via the redirect harness, nothing installed, panic.log unchanged at 243419): GLDriver `gld_5595339f` (word0 `|= 0xfff7ffff`: GL_ARB_draw_buffers advertised, NPOT not) with GLEngine `gleng_p315b` (A) and with GLEngine `gleng_64fe7bdf` (B, adds the attachment-limit fix below). Outputs: `dec07_ogl2_probe/db_only/`.

| check | A: 5595339f + p315b | B: 5595339f + 64fe7bdf |
|---|---|---|
| GL_ARB_draw_buffers / NPOT advertised | yes / no | yes / no |
| 2 targets | correct | correct |
| 3 targets (gl_FragData[0..2]) | correct | correct |
| 4 targets (gl_FragData[0..3]) | glDrawBuffersARB(4) raises GL_INVALID_OPERATION (0x0502); only target 0 written | correct: 255,0,0 / 0,255,0 / 0,0,255 / 255,255,0, no error |
| sparse list {A0, NONE, A2, NONE} | A0 and A2 written, A1/A3 untouched | same |
| default framebuffer: glDrawBuffersARB(1,{GL_BACK}), GL_NONE | correct (GL_NONE clear leaves the buffer unchanged) | same |
| NPOT 2D | rejected (GL_INVALID_VALUE), as stock | same |
| GL feature suite (84 programs): exit codes and FAIL lines vs Dec 7 arm U (`rebuiltU_gl`) | identical; 0 non-zero exits | identical; 0 non-zero exits |
| suite outputs, byte compare after dropping the `gld_redirect:` stderr lines | all 84 identical | all 84 identical |

Stock defect found and fixed in the corpus: `_glDrawBuffersARB_Exec` tests `max <= count` after incrementing the colour-attachment count (stock instructions 0x634b4 `addi`, 0x634b8 `lwz 0x14`, 0x634bc `cmplw`, 0x634c0 `bge`), so the 4th attachment is rejected while `GL_MAX_DRAW_BUFFERS` reports 4. `part_014.c` now tests `max < count`. This is a deliberate deviation from stock and is recorded in `Userspace/GLEngine/ppc/EVIDENCE_fnfuzz.md`. Not run: a fnfuzz pass of this function against the new image (it will show the intended DIFF for exactly-`max`-attachment inputs), so no other behaviour change of the function is proven beyond the probe and the GL suite.

Not tested: draw buffers with the fixed-function pipeline or with blending/alpha per target; the 'BACK+FRONT on the default framebuffer' case returned no error (I did not establish what the spec requires there); games or the soak against these images; install on the G5.
