# OpenGL 2.x backport: who sets the extension bitmask (Dec 7 2026)

Static analysis only (corpora + capstone on the pulled Tiger/Leopard binaries). Nothing run on the G5.

## Mechanism (Tiger, established)
- `_glGetString_Exec(GL_EXTENSIONS)` (GLEngine, part_001.c) loops idx 0..0x4e and tests bit `idx` of the 3-word array at `*(ctx+0x468c)+0x124`; a jump table maps idx to the extension-name literal. `ctx+0x468c` = `ctx+0x85b0` (set in the context-create path, part_000.c:1345).
- That record (`ctx+0x85b0`) is passed as the 5th argument (`stateBlock`) of the plugin's `_gldCreateContext` (via plugin dispatch +0x12c) and is filled by GLDriver `gld_fillCapsBlock` (part_002.c, 0x17750).
- The three words are set by constants: `stateBlock[0x49] |= 0xffb7ffff`, `[0x4a] |= 0x0447f9e7`, `[0x4b] |= 0x74fc` (assembly at GLDriver 0x179dc..0x17a20: oris/ori pairs then `stw` to 0x124/0x128/0x12c). Verified in the Tiger binary, not only the decompile.
- The record is zeroed beforehand, so the bits not in a constant stay clear. (The zeroing is assumed from the context allocation; not separately proven.)

## Result: 22 of 79 table entries are OFF on Tiger
Full list: `Tests/evidence/dec07_ogl2/tiger_ext_bits.txt`. GL2-relevant:
- idx 19 `GL_ARB_texture_non_power_of_two` (bit 0x80000 of word0) OFF
- idx 22 `GL_ARB_draw_buffers` (bit 0x400000 of word0) OFF
The other off entries are NV_*, ATI_pn_triangles, EXT_paletted_texture, EXT_stencil_two_side, EXT_depth_bounds_test etc. (not GL2 items).

## What GLEngine already does with those bits
- NPOT: bit 0x80000 at record+0x124 is tested at 4 sites that validate texture image sizes (GLEngine part_002.c:1857/1861, part_003.c:5406-5412, part_008.c:3742/3746). With the bit clear, a non-power-of-two width/height/depth takes the `errorInvalidValueSize` path (GL_INVALID_VALUE). With it set, they are accepted up to the max size at record+0xbc. This is the GLEngine half of issue #9.
- draw buffers: `_glDrawBuffersARB_Exec` (part_014.c:826) is implemented. It limits n to 4 and checks `record+0x14` (max draw buffers) and `record+0x18` (colour attachments). `gld_fillCapsBlock` already writes `stateBlock[5]=4` (+0x14) and `stateBlock[6]=4` (+0x18).

## Not established
- Whether GLDriver and the kext can actually handle NPOT textures (pitch/mip layout/tiling) or write more than one colour target. Setting the bits is only the advertise/validate gate. Needs a read of the GLDriver texture-create/level path and the kext stream handling.
- Whether a draw-buffers call reaches hardware MRT state or only fills the draw-buffer state words.
- Leopard comparison: Leopard's record is a different layout (words at 0x178/0x17c/0x180; 0x17c = `|= 0x7f0fbe7f`, 0x180 = `|= 0x074fc044`, 0x178 stored directly), so its bit indices cannot be compared without Leopard's GLEngine table.

## Kext comparison (issue #2)
`dec07_ogl2/{tiger,leo}_kext.syms`, `syms.py`: Tiger 1215 symbols, Leopard 1377, 1150 common. Leopard has per-token `process_*` handlers (FBO, DrawBuffer, FSAAResolve, PixelObject, GenerateMipmaps...), Tiger has `process_command` only.
