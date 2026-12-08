# #16 sRGB: static trace of the TX_FORMAT1 path (Dec 8 2026)

Static analysis only, GLDriver/GLEngine corpora. Nothing run.

## Established
- Per-unit TX_FORMAT1 shadow = ctx+0x1d5c+unit*4, written in gldValidateTextureUnits (GLDriver part_007.c ~1393/1530) as `*(texObj+0x1c)`; later copied into register packets (header 0x1130+unit).
- texObj there is the `hwState` sub-struct (`texture+0x3c`..: `hwState = texture + 0xf` ints) built by gld_buildTextureHardwareState (part_005.c:62). TX_FORMAT1 is `texture[0x17]`.
- texture[0x17] is rebuilt only when format/size/target changes (part_005.c ~262-310). The rebuild masks preserve bit 21 (0x200000: `& 0xffe00000`, `& 0xf93fffff` keep bits 21..) so the GAMMA bit (TX_FORMAT1 bit 21) is not cleared or set by existing code. A hook is possible at the end of that block: OR 0x200000 when the texture is sRGB.
- Format table: textureFormatTable (entries 0x24 bytes, index = scratchUint20 from texture+0x38); word +0x1c and +0x20 provide the TX_FORMAT bits.
- GLEngine: _gleCheckTexImageArgs (part_002.c:1932) rejects unlisted internalformats with GL_INVALID_ENUM; 0x8C40-0x8C43 would need adding. _gleTexLevelStorage (part_007.c:669) and _gleReqToBase (part_002.c:2920) also switch on internalformat.

## Layout relation (derived Dec 8)
GLEngine writes internalformat at its texture-object short +0x78 (`textureObject[0x1e]`), format at +0x7c, type at +0x7e (part_002.c:2831-2834). The driver reads them as `texImages[0x2a]`, `[0x2c]`, `[0x2d]` (bytes 0x54/0x58/0x5a). Constant offset 0x24 for all three, so the driver's `texImages` is the same engine object seen at base+0x24; the engine's requested internalformat reaches the driver unchanged.

## Not established
- (resolved above) Layout relation between the GLEngine texture object and `texImages = texture[0xc]` in the driver (texImages[0x2a]=internalFormat, [0x2c]=format, [0x2d]=type at byte 0x54/0x58/0x5a). This decides where an sRGB flag can be carried from engine to driver (candidate: keep internalformat 0x8C40.. in the stored field and test it in the driver, mapping to RGB8/RGBA8 in gld_selectTextureHardwareFormat).
- Whether gamma-before-filter applies to all sampling paths used by the X1900 driver.

## Implementation and result (Dec 8, commit 6baeda3f)
- GLEngine: `_gleCheckTexImageArgs` accepts 0x8C40-0x8C43; `_gleReqToBase` maps them to RGB/RGBA base; `_gleTexLevelStorage` stores them as RGB8/RGBA8.
- GLDriver: `gld_selectTextureHardwareFormat` maps them to RGB8/RGBA8 hardware format; `gld_buildTextureHardwareState` sets TX_FORMAT1 bit 21 (0x200000, GAMMA) for these internal formats and clears it otherwise (outside the rebuild-on-change block, so format changes always refresh it).
- Probe `Tests/gl/srgb_probe.c` (redirect harness, GLDriver+GLEngine 6baeda3f): 13/13 pass. GL_SRGB8_ALPHA8 and GL_SRGB8 with GL_NEAREST and GL_LINEAR read back v=64/128/200 as 13/55/147 (= sRGB->linear), RGBA8 controls unchanged. Output: `dec08_srgb/srgb_probe_6baeda3f.txt`.
- Regression: GL feature suite 84/84 output files identical to the glpi6 baseline (excluding the gld_redirect path lines).
- Not done: advertising an extension string (no table entry for EXT_texture_sRGB in the 79-entry list), compressed sRGB (S3TC) variants, sRGB luminance formats (0x8C44-0x8C47), copy-from-framebuffer/subimage paths with sRGB, GL_GENERATE_MIPMAP with sRGB (probe uses level 0 only).

## Update (commit 82f193f6): full 0x8C40-0x8C4B family + extension string
- Engine/driver accept GL_SRGB[8][_ALPHA[8]], GL_SLUMINANCE[8][_ALPHA[8]], GL_COMPRESSED_SRGB[_ALPHA], GL_COMPRESSED_SLUMINANCE[_ALPHA] (compressed generic = stored uncompressed, allowed as a hint). Kind table packed in constant 0xe4af50 (2 bits per format: 0 RGB, 1 RGBA, 2 L, 3 LA) -> RGB8/RGBA8/L8/LA8.
- GL_EXT_texture_sRGB advertised: new extension index 0x4f (engine `_glGetString_Exec` loop bound 0x4e->0x4f, case 0x4f), bit 15 of caps word 2 set (`0x74fc` -> `0xf4fc`) in gld_fillCapsBlock.
- Probe (srgb_probe.c, 29 checks) passes 29/29: fixed-function and GLSL texture2D sampling, NEAREST and LINEAR, RGB/RGBA/L/LA/compressed-generic. Output `dec08_srgb/srgb_probe_82f193f6.txt`.
- GL feature suite 84/84 identical to glpi6 baseline (gld_redirect lines excluded) on 82f193f6.
- Not covered: S3TC-specific compressed sRGB (not part of core 2.1), GL_GENERATE_MIPMAP/glGenerateMipmap sRGB (probe is level 0), glCopyTexImage/CopyTexSubImage into sRGB, framebuffer sRGB.
