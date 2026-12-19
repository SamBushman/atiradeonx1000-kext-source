## Symptoms
libGLProgrammability (rebuilt) `TPPStreamCompiler::IndirectAddressHandler(ParseOperand**, ParseOperand**, int)` (stock 0x97bc8258, 188 bytes; head f360 0x5ae30; `Userspace/libGLProgrammability/ppc/part_012.c`) emulates `alloca((n+1)*4)` with a fixed frame: `*(&STACKARG(0xffffffa0) + allocaAdjust) = frame_address(0)` and a pointer computed into the frame. The head prologue is `stwu r1,-0xf0(r1)` and SP never moves; stock does `stwux r1,r1,r2` (SP = SP - ((n*4+0x22)&~0xf)). The operand-copy buffer therefore sits at a fixed distance from SP in head: for extraOperandCount >= 21 it overlaps r1+0..8 (back chain / CR / LR slots, which the callee prologue overwrites), for >= 25 it lies entirely below SP and is clobbered by the callee's frame. The copied operand pointers handed to the n-operand IndirectAddressHandler (and written back to the caller's array afterwards) are then corrupt. Callers pass childCount (part_011.c:3443, 3466, 3488, 3639; fixed counts 2/3/4 in the wrappers), so >=21 needs a wide indirect-addressed construct, but it is a real divergence from stock (found by H, proof ledger, in the head-vs-stock stream diff).

## Data collected from prior investigation
- stock disassembly: `stwu r1,-0x60(r1)`, `addi r2,r2,0x22; rlwinm r2,r2,0,0,27; neg r2,r2; ... stwux r1,r1,r2` (dynamic allocation).
- head disassembly: `stwu r1,-0xf0(r1)`, no `stwux`, `stwx r1,r11,r2` stores the back chain at the emulated address.
- systematic audit (`Tools/userspace/alloca_audit.py`, all six binaries, stock vs head f360, every function present in both images, count of `stwux rX,r1,rN`): GA 0, GLDriver 3 same (extvsDeclareProgramVariables, gld_uploadParamConstants, ilRewriteForTextureState), VA 0, GLEngine 0, libGL 0, libGLProgrammability 2 same (yyparse; IndirectAddressHandler = the only MISSING). Stock `save_world` is not in the head image. Corpus `STACKARG(0xffff....)` + variable emulations: 3 sites, 1 is this function (the other two are indexed frame-local arrays, checked separately).

## Success criteria
- corpus allocates the array with a real `__builtin_alloca((extraOperandCount + 1) * 4)` (SP moves like stock).
- graph spec (extraOperandCount 0..40, `Userspace/evidence_324/final_stage/indaddr/specs/indaddr_N.spec`): stock vs head f360 differ for the N where the fixed frame overlaps (expected >= 21), stock vs fixed image identical for 0..40.
- image diff vs f360 shows IndirectAddressHandler (this function) as the only changed function from this fix.

## Prior progress
Fix on branch `fix-glprog-indirect-alloca` (real alloca). Not yet built or run; waiting for the stability windows to close.
