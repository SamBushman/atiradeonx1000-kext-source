# findFunction (j275): rebuilt st=10 on all 9 stock-normal trials; initializeExtensionBehavior r3 differs 18/18 (fork G, Dec 27)

## findFunction = designed divergence (OpenGL 2.x backport #20), reached only through an unmodelled global
- Stock findFunction (0x97b9da08, 356 B) on "symbol not found" prints "no matching overloaded function found" and returns 0.
- The rebuilt source (libGLProgrammability/ppc/part_005.c:1847-1855) deliberately adds, before that error: `if (*(*(PTR__cpp_a7b7c0a4)+0x158) == 120) foundSymbol = TParseContext__findFunctionImplicit(...)` (GLSL 1.20 implicit int->float, tiger-opengl2-backport #20; the comment above findFunctionImplicit says so). Rebuilt disassembly confirms (head libGLProgrammability +0x140: lwz r2,-0x1ff8(r2); lwz r9,0(r2); lwz r11,0(r9); lwz r0,0x158(r11); cmpwi 0x78; bl findFunctionImplicit).
- The data cell a7b7c0a4 holds a7b7b014 = the `_cpp` variable. Its page is NOT in H's data-file mapping (SRD_a7b7ba1c a7b7ba1c eb840 starts above a7b7b014), so the rebuilt read of `*_cpp` hits unmapped memory => st=10 (and if mapped, `_cpp` is 0 => st=11). Stock never reads it => stock st=0. So the rebuilt-only SIGBUS in the not-found path is a harness-model artefact, plus a documented intended difference when `_cpp->+0x158 == 120`.
- Model fix: spec v5 `gset SRD_a7b7b014 &CPPCELL` (CPPCELL{ptr0 CPPST}, CPPST.+0x158 = 0) and add `SRD_a7b7b014 a7b7b014 10` to the data file. With +0x158 != 120 the rebuilt path is identical to stock; with 120 it intentionally differs (a deliberate feature, not stock parity). No defect issue.

## initializeExtensionBehavior r3 (stock 50001600, rebuilt 1a6e0002; st and dg equal)
r3-only. The source caller (part_005.c:4423) discards the result, no direct stock `bl` to 0x97b9fcd8 exists (vexit_scan: SLOT-ONLY). Inclusive RETURN-UNCOMPARED candidate (void-leftover class: stock leaves a pool pointer in r3, rebuilt a different leftover).
