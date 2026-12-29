# _glDrawRangeElements_{,VBO_,VAR_,CVA_}_Exec : RUC evidence item (not a native retype row)
Emulator (200 trials, plain, sd_out/gle38): 272 r3 DTs, all of one form: stock r3 == ctx (arg0), head r3 == ctx+0x7574; digest equal in every trial.
Cause: error branch (end<start), stock 0xa92b4 leaves r3; head 0xbf5dc `addi r3,r3,0x7574` reuses r3 as address base. Same store (0x501 to ctx+0x7574).
Main path: both tail-call with r3==ctx. ledger_ret v; exact2 need i only via tail-call class (SC). Void GL entry, no known r3 consumer.
Route: RETURN-UNCOMPARED-NO-CONSUMER (needs numeric credit via F's ctx family spec + consumer closure), not typed-v. Emulator coverage 0/16 is an artifact (random ctx faults at lwz 0x4a60(r3)).

# Fog/TexRect native job (G, Dec 28)
ledger_fog_texrect.tsv (order FogExp2 -> TEXTURE_RECTANGLE_EXT, cyclic partners), blocks_fog_texrect.tsv, empty.spec (plain mode; typed d / i).
Emulator at 600 trials: FogExp2 inf 452 rot_dt 261 rot_both_normal 368 blocks 1/1; TEXRECT inf 179 rot_dt 68 rot_both_normal 179 blocks 5/5; specdev verdict ROT-WEAK-DTB for both (numeric gate counts met, 0 diffs). Partner search (pairs.py): FogExp2 with TEXRECT as partner EMU-CREDITABLE+ASU-DROPPED (68 rot).

# DrawRangeElements ctx-spec native job (G, Dec 28 late)
ledger_drawrange.tsv: 4 rows (ids 46028..46031, VBO->VAR->CVA->plain->VBO cyclic), pc iiiiiii for all (my retype38 pcs for VBO/VAR/CVA were iiiii: wrong, stock reads r3..r9), ret i.
Spec drawrange_ctx2.spec: F's type blocks (f4f58 fam_gleng_exec_00) + DR_CTX/DR_CTX0/DR_OBJ/DR_SUB (ctx+0x4a60 -> obj, obj+0x35c -> sub or 0, sub+0x30 pick; 0x7574 pick 0/0x501/0x500; 0x48dc type latch).
NEEDS FNFUZZ_ARENA_KB=256 (graph pool exhausted at the default 128 KB -> native child _exit(9)/st=99; emulator shows st=9 for every trial without it). Plain-graph mode, no LISTCTX.
Emulator 300 trials, ARENA_KB=256: all 4 rows cov_all 16/16, stock_normal 300, rot both-normal 151-300, same DT 0. r3 DT: error branches (end<start / invalid type) in all rows (head addi r3,0x7574, same store); in VAR/CVA the main path too, because the tail callee _gleDrawArraysOrElements_VAR/CVA_Exec leaves a different junk r3 (void API; the callee row is separate). So credit route = RETURN-UNCOMPARED-NO-CONSUMER, inclusive only.

# DrawElements family + DrawElementArrayAPPLE (G, Dec 28 late)
ledger_drawelem.tsv (7 rows, order IMM,VBO,VAR,CVA,STD,ElementArrayAPPLE,Exec; pc iiiii for the DrawElements rows: stock reads r3..r7, decl lists 3-4), blocks_drawelem.tsv, drawelem_ctx.spec (same DR_* ctx types as drawrange_ctx2.spec), FNFUZZ_ARENA_KB=256.
Emulator 300 trials: VBO, STD, ElementArrayAPPLE, Exec EMU-CREDITABLE (full blocks, 0 DT, rot both-normal 300); IMM/VAR/CVA show the same r3 junk DT (error-branch addi r3,0x7574 + tail callee) -> RUC route like DrawRangeElements.

# _glTranslate_Exec (G, Dec 28 late)
Earlier emulator DIFF (plain spec) was an artifact of ctx-less runs (ASU 388/600; the 'DT' lines were rot-mode comparisons against _glVertex3d). With translate_ctx.spec (TR_CTX: +0x4a10 short, +0x4ff4 <=0x17, +0x4fec matrix ptr, +0x50a8 ptr, +0x4a60 obj, +0x7574 latch; floats pick 1.0/0/2.0/-1.0), ledger [Translate typed d 'ifff', FlushRender partner], FNFUZZ_ARENA_KB=256, 300 trials: 8/8 blocks, informative 237, mode-0 DT 0, same_dt 0/443, rot_dt 291, rot_both_normal 286, UD 1 (rot mode only).

# misc Exec set (G, Dec 28 20:50): ledger_misc.tsv (WindowPos3d/3dv/3fv, FlushRender, ProgramLocalParameter4fvARB/4fARB/4dARB/4dvARB, ConvolutionParameterfv), misc_exec_ctx.spec, blocks_misc.tsv; FNFUZZ_ARENA_KB=256, no LISTCTX.
Emulator 300 trials: Convolution 25/25 blocks, rot_dt 310, rot both-normal 290 (ROT-WEAK-DTB flag only). PLP x4 16/19 blocks in informative trials (all 19 in all-trials; the 3 missing are the 0x501/0x500 error-store blocks in trials where head's addi r3,0x7574 makes an r3 DT), rot both-normal 183-241. WindowPos x3: r3 DT in the blt/tail-callee path (head r3 junk vs stock ctx; callee 0x107590 shared helper, ctx+0x4854 must point 0x400 into a 0x800 buffer, fnd slots +0x4fe0/+0x4fe4) -> void-entry r3 leftover like DrawRangeElements (RUC route). FlushRender 3/4 informative (error-store block in DT trials).

# Typed-v numeric-only ledgers with behaviour-differing rot partners (G, Dec 28 22:00)
H's j455: with r3 not compared, DrawRange partners among themselves differ in nothing -> rot DT 0 (blind). Partners that read the same ctx but differ in status/digest: ledger_drawrange_v.tsv (VBO,VAR,CVA,plain typed v; partners _glDrawElementArrayAPPLE_Exec, _glProgramLocalParameter4fvARB_Exec, _glConvolutionParameterfv_Exec, _glDrawElements_Exec; spec drawrange_ctx2.spec) and ledger_drawelem_v.tsv (IMM,VAR,CVA typed v; same partners; spec drawelem_ctx.spec). Emulator 300 trials ARENA_KB=256: all 7 EMU-CREDITABLE, 0 diffs, full blocks, rot DT 183..300 (VBO 300, VAR 183, CVA 208, plain 183; IMM 300, VAR 222, CVA 261), rot both-normal 300. blocks_*_v.tsv carry only the credited rows.
Vertex rows (9): ledger_vertex_A.tsv (8 rows, cyclic: 3fv,3d,3dv,4d,4dv,2fv,2d,2dv) + ledger_vertex_B.tsv (4fv with partner 3d), spec vertex_ctx.spec, blocks_vertex.tsv; emulator all 3/3 blocks, 0 diffs, rot DT 29..420, rot both-normal 50..600.
