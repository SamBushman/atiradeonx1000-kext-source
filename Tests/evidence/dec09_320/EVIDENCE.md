# #320 — r7 returned (0,38,38) instead of (0,38,77) (Dec 9)

Shader: `vec3 c=vec3(0.25,0.0,0.5); vec3 a=c*0.6; vec3 b=c*2.0; gl_FragColor=vec4(b.y,a.x,a.z,1.0);`
Present in stock and rebuilt; exposed once #318 fixed the other 11 px variants.

## Root cause (corpus defect, decompile dropped a call argument — not a guard)
Option-0x3a path of the FudoPs peephole (`Inst__tryMix` / `Inst__insertMovForExtraSource_0015f44c`) builds op-0xa2 (IRMix) temp copies
via `IRInst__createWithConstantOperands` (found by logging the creator of the wrong 0xa2 nodes: caller = insertMovForExtraSource).
In the lane loop it calls IRInst vtable slot 0x88 (set lane select) as `(newConstInst, 1, lane)` — **3 args**. Stock disassembly
(`stock_Inst__insertMovForExtraSource_0015f44c.dis` @0x15f8dc..0x15f904): `lbzx r6,r29,r13` loads the source-lane select byte and passes it as r6 (4th arg). With r6 stale the
temp copy selected the wrong source lane (z read c.x). Same dropped-r6 defect at a second site in
`Inst__tryComposeSelectWithProducer_00149de4` (stock @0x14a078 `lbz r6,0x10(r29)` then call @0x14a098, `stock_..._00149de4.dis`).
Fix: pass the lane byte at both sites (part_044.c, part_043.c). A grep for any other 3-arg `+ 0x88))(` calls finds none left.
Bisect trail: options 7/9/26/27 off fixed r7; GLD_COMP_OFF=58 (0x3a) fixed r7; sub-skips inside the 0x3a block isolated insertMovForExtraSource.

## Verification (G5, image gld_6c9b8b59, md5 0fcc5d2ab78c026b6b6fd46185a3fe1f, built from the committed tree)
- glsl_px r7: 0,38,77 (was 0,38,38).
- px matrix, all 112 variants vs the #318 image: only r7 changed (`glsl_px_matrix_fixed.txt`). 105 checkable variants now all correct;
  the other 7 (d1-d4 etc., not the c*scale pattern) are unchanged and not auto-checkable.
- glsl_probe (255 rows incl. new q320-r7): q320-r7 OK; the 16 non-OK rows are the expected must-fail compile rows, identical to the #318 baseline.
- GL feature suite: 86 programs, 0 non-zero (`gl_feature_suite_summary.tsv`).

## Parity classification
Neither function is covered by fnfuzz (test_coverage.tsv: "indirect call"). Trace-diff census: tryComposeSelectWithProducer 309/309 IDENTICAL but all runs end FAULT/FAULT
(never reach the call site); insertMovForExtraSource is not in the census. So parity is established statically (Capstone stock disasm vs the fix), not dynamically.
