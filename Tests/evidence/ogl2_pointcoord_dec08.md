# #14 gl_PointCoord (Dec 8 2026, commit 4aae93f4)

## Mechanism
- libGLProgrammability `_yylex_CPP` (part_003.c) is the one place source text reaches the flex scanner (one token per call). Under `#version 120` the token `gl_PointCoord` is replaced by the text `gl_TexCoord[7].xy`. `#version 110` is untouched, so it still reports `undeclared identifier`.
- GLDriver, point-sprite routing for programs (part_015.c, the `0x20000` branch): coord-replace mask `ctx+0xec` is OR'd with 0x80 (unit 7) when point sprites are on; the existing `unitEnableMask` test limits it to programs that actually read unit 7. `gld_updatePointState` (part_016.c): the point-sprite scale (ctx+0x190/0x194) is now also computed when sprites are on with an empty mask.
- Fixed-function path (first branch) is not touched: unit 7 textures in fixed function are not replaced.

## Result (redirect harness, GLDriver 4aae93f4 + GLEngine 82f193f6 + glprog gpc1)
`Tests/gl/pointcoord_probe.c` 7/7: `gl_PointCoord` sampled at left/right/top/bottom of a 32px sprite equals the output of a 1.10 shader reading `gl_TexCoord[0]` with GL_COORD_REPLACE (36,124 / 227,124 / 131,28 / 131,219), varies across the sprite, and 110 rejects it. GL feature suite 84/84 identical to glpi6 baseline (gld_redirect lines excluded). Output: `dec08_pointcoord/pointcoord_probe_4aae93f4.txt`.

## Known limitation (design trade-off)
Texture-coordinate unit 7 is reserved for gl_PointCoord when point sprites are enabled: an ARB fragment program or 1.20 GLSL shader that reads gl_TexCoord[7] as an ordinary varying while GL_POINT_SPRITE is on and points are drawn gets the sprite coordinate instead. Leopard uses a dedicated input kind ("pointCoord"); that was not transcribed. Not tested: the combination with GL_COORD_REPLACE enabled on unit 7, GL_POINT_SPRITE_COORD_ORIGIN (not in 2.0 core as implemented on Tiger; not checked).
