# _glDrawRangeElements_{,VBO_,VAR_,CVA_}_Exec : RUC evidence item (not a native retype row)
Emulator (200 trials, plain, sd_out/gle38): 272 r3 DTs, all of one form: stock r3 == ctx (arg0), head r3 == ctx+0x7574; digest equal in every trial.
Cause: error branch (end<start), stock 0xa92b4 leaves r3; head 0xbf5dc `addi r3,r3,0x7574` reuses r3 as address base. Same store (0x501 to ctx+0x7574).
Main path: both tail-call with r3==ctx. ledger_ret v; exact2 need i only via tail-call class (SC). Void GL entry, no known r3 consumer.
Route: RETURN-UNCOMPARED-NO-CONSUMER (needs numeric credit via F's ctx family spec + consumer closure), not typed-v. Emulator coverage 0/16 is an artifact (random ctx faults at lwz 0x4a60(r3)).

# Fog/TexRect native job (G, Dec 28)
ledger_fog_texrect.tsv (order FogExp2 -> TEXTURE_RECTANGLE_EXT, cyclic partners), blocks_fog_texrect.tsv, empty.spec (plain mode; typed d / i).
Emulator at 600 trials: FogExp2 inf 452 rot_dt 261 rot_both_normal 368 blocks 1/1; TEXRECT inf 179 rot_dt 68 rot_both_normal 179 blocks 5/5; specdev verdict ROT-WEAK-DTB for both (numeric gate counts met, 0 diffs). Partner search (pairs.py): FogExp2 with TEXRECT as partner EMU-CREDITABLE+ASU-DROPPED (68 rot).
