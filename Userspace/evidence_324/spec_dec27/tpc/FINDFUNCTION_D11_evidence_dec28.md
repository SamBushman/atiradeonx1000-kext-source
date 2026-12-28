# TParseContext::findFunction rebuilt st=10 — D-entry evidence (fork G, Dec 28) — STATUS: candidate DEVIATION-TESTED, closes only when the j285 native test below passes

Correction of my Dec 27 note: the rebuilt read does not hit an unmapped page. It faults because `**_cpp` is 0 in the harness (ba = 0x158), see (3).

## 1. Backport issue
tiger-opengl2-backport #20 "GLSL compiler: implicit int-to-float conversion rejected under #version 120" (CLOSED); commit 08c026865 (kext-source, Dec 8); existing deviation row D11 in Userspace/DEVIATIONS.md (implicit int->float in assignments, binary ops, function arguments, part_003/005/006.c) cites #20 f4810431 08c02686. The findFunction hunk is part of that backport.

## 2. Exact rebuilt code change (source lines, wt Dec 28)
Userspace/libGLProgrammability/ppc/part_005.c:1849-1850, inside TParseContext__findFunction (not-found branch, before the stock "no matching overloaded function found" error):
    if (*(int *)(*(int *)PTR__cpp_a7b7c0a4 + 0x158) == 120) { foundSymbol = TParseContext__findFunctionImplicit(this,function,builtInOut); ... }
(TParseContext__findFunctionImplicit is the backport-added function at part_005.c:1634; a second gated use at part_005.c:1751.) Stock findFunction (0x97b9da08, 356 bytes) has no such read.
Compiled head (libGLProgrammability, md5 17b6fbb0583d1ae108e00a0e9f4421c4) findFunction @0x2a0a0: +0x140 `lwz r2,-0x1ff8(r2)` (cell a7b7c0a4), +0x148 `lwz r9,0(r2)`, +0x14c `lwz r11,0(r9)`, +0x150 `lwz r0,0x158(r11)`, +0x154 `cmpwi cr7,r0,0x78`, +0x158 `bne` , +0x168 `bl findFunctionImplicit`.

## 3. Test: the fault is exactly that read (existing data, j259_tpc_dec27/bc.log, fork H j275 v4 run)
All 36 rebuilt-side fault breadcrumbs of the findFunction row are identical: `W fault 10 pc 1d471f0 ba 158` (rebuilt image base 0x01d1d000 -> pc offset 0x2a1f0 = 0x2a0a0 + 0x150 = the `lwz r0,0x158(r11)`), fault address 0x158 = 0 + 0x158, i.e. r11 = **_cpp = 0. Stock-side findFunction faults are elsewhere (pc 97b9dad8/97b9dae8/97b9db44 inside findFunction, rb-tree/random-arg faults, different trials).
Predicted and pending native test (j285, spec fam_glp_TParseContext_v5.spec md5 443f8c6232d92fa0f32425defc4346de + data line `SRD_a7b7b014 a7b7b014 10`): v5 makes **_cpp a valid object with +0x158 = 0, so the gate is false, findFunctionImplicit is not entered, and the rebuilt path equals stock: expected rebuilt st=0 on the 9 trials where stock st=0 and no fault at +0x150. A trial set with +0x158 = 120 (not in v5) would exercise the intended divergence.
Close as DEVIATION-TESTED (D11 note) only if j285 shows: findFunction DT 0 and no `pc ...2a1f0` fault. If rebuilt still differs, it is a rebuilt-kext-defect candidate and I file a new issue.
