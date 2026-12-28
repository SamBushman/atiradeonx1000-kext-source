# ModifyPixel / CullQuad verified jobs (G, Dec 28)
Emulator (unicorn, prediction only; credits come from native runs). Image 6a22a35c, ARENA_KB=256, blocks_cf_all.tsv.
- Job A: spec auto_mp06.spec (ec1a65de08ba186f2579ea8a28cfc98b), ledger_mp08.tsv (b3d12f04f3e9c71d03625f190baf5c98): ModifyPixelDSDTMagVib(v), ModifyPixelHILO(v), CullQuad(i). 300 trials: all EMU-CREDITABLE, blocks 15/15, 8/8, 3/3, rot both-normal 300 each. (row order matters: rot partner = next row.)
- Job B: spec auto_mp03.spec (8088b7406e3149dd33bc799261ceec11), ledger_mp07.tsv (e9550cf44db93bf343c210a831dec19b): ModifyPixelDepth(v) with ModifyPixelR as partner only (R not creditable: 6/11 blocks). 300 trials: Depth 6/6 blocks, rot both-normal 271, diffs 0.
- r3 whole-function check (eyeret_audit_dec28/r3_provenance.py, mp_rows.txt): Depth/HILO/DSDT write no r3 (arg0 passthrough, typed v correct); CullQuad `li r3,0` constant, ret_need i.
- Not ready: ModifyPixelR/G/B/A/RGB/RGBA/SignedRGBA/SignedRGB_UnsignedA (block gaps), ModifyPixelStencil (0/15 blocks, 100 diffs: not yet investigated), RGBAIndex, GetFrac/PolyArea/PolyAreaPtr/CullTriangle/CreateGlobalLevel (weak partner / low informative).
