# #358 fix (fork G, Dec 19) - fragmentInstructionToIL opcode 0x40 frame-offset access

Branch fix-358-fpil-tempword (part_006.c). Image: G5 ~/rung3/gld_f358/gld_link/ATIRadeonX1000GLDriver_renamed md5 7b1e5f114ff913ba942d148336be875e (set ~/rung3/swap_head/head358 = head355b + this GLDriver).

## Proof (swap window Tests/userspace/glsl_cc/swapwin9.sh, log exec/swapwin9.log, gl2 restored and md5-verified)
- 108_bi_common.frag renders, all pixels 255 (= stock). smoothstep(0.0,1.0,u) repro (min108/sm.frag) renders (37,226,240,255); smoothstep+step and mix+step+smoothstep variants render.
- whole exec corpus (172 files) stock vs head358: 90 both render, 88 pixel-identical, the 2 differing (069_agg_struct_member, 141_decl_uniform_struct) are the same two as stock-vs-head355b (RESULT_exec.md); 137/138 compile-error->render as before; 085 crash same as stock. 108 moved from "render -> none" to identical.
## image_stream_diff 2f9b2c2f (head353/354/355b) -> 7b1e5f11 (d_gld.tsv, changed_names.txt)
4,470 functions: 4,466 SAME, 4 differ. fragmentInstructionToIL (SIZE 1952 -> 1932 insns) is the only code change; _gldUpdateDispatch, dyld_stub_binding_helper, gld_buildHardwareStateBuffer differ only in data displacements shifted by the 0x50 text shrink.
## Corpus-wide audit (Tools/userspace/frame_localptr_audit.py, new; raw output frame_localptr_audit_raw.tsv)
Pattern: pointer initialised with &LOCAL / &LOCAL[k] / array, then indexed or offset past that local's extent, and direct (int)&LOCAL+K / LOCAL[k>=extent]. The old tools (frame_adjacency_audit, frame_ptrarg_audit) return 0 / 1 unrelated hit on this idiom; the new tool flags the unfixed #358 code (11 hits) as a control.
Run on Userspace/*/ppc: 250 raw hits, 55 functions, 67 (function,local) groups: GLDriver 121 hits, GLEngine 73, libGLProgrammability 56, GA 0, VA 0, libGL 0.
Triage against the LINKED trees (what is compiled: GLDriver f358, GLEngine ev_ge_352 = 11fe9981, glprog ev_all17):
- 1 group real: fragmentInstructionToIL (fixed here).
- 56 groups: the base local is a Ghidra-stack-named variable that rewrites.mirror_frame puts into ONE ghidra_frame[N] array at the stock offsets: layout is the stock's by construction (not subject to compiler placement).
- 9 groups: base is a function parameter (detector false positive): gld_sumQueryCounters, extvsComputeStateKey, ffvpEmitFogExp/Exp2/Linear, gld_scalePointSizeToPixels, ConstRecord__findInTable, Program__translateILStream, Program__insertPhiNodes.
- 1 group: text of the #358 comment itself; 1 group: gl2 code TIntermConstantUnion__getAsConstantUnion `cols[4]` pointer array (false positives).
Not done: a disassembly check of the frame of the 56 mirror_frame groups (they are one object by construction; the audit does not prove stock offsets are right, the fnfuzz rows do).
## IL stream compare (Tests/userspace/glsl_cc/swapwin7.sh = stock via mixA, swapwin10.sh = head358; gdb dump of the 257 token words at the entry of ilRewriteForTextureState for 108_bi_common.frag)
il108_stock.txt and il108_f358.txt are byte-identical (257 words). The unfixed head stream (il108.bin, 20 words zero: 182,189,196,198,199,201,203,204,206,208,209,211,213,214,216,218,220,225,226,227) is the #358 symptom.
