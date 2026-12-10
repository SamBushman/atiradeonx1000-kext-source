# Reproducing the userspace corpora

Inputs (not in this repo - vendor binaries): `ATI-X1900-Decomp/tiger-hd-pull/*` (GA.plugin, VADriver.bundle, GLDriver.bundle, libGL.dylib,
libGLProgrammability.dylib, ATIRadeonX1000.kext). Ghidra 12.1.3, Apple gcc 4.0.1 on a Tiger PPC machine (the scripts take the SSH host as an argument).

Archived so the corpora can be rebuilt without redoing the decompiles: `Userspace/<bin>/ppc/ghidra/decompile_dump.tar.xz` (main dump `n_*` with
`INDEX.tsv`/`RANGES.tsv`, landing-pad dump `p_*`, orphan dump `o_*`) and `Ledger/ghidra/kext_ppc_decompile_dump.tar.xz` (kext).

## Stage A - corpora from the archived dump (no Ghidra needed)
    tar -xJf Userspace/<bin>/ppc/ghidra/decompile_dump.tar.xz -C $SCRATCH         # -> $SCRATCH/n_<x>, p_<x>, o_<x>
    python3 Tools/userspace/pipeline/extract_slices.py <vendor binary> /tmp/spec/slices
    python3 Tools/userspace/build_corpus.py <slice> ppc $SCRATCH/n_<x> Userspace/<bin>/ppc     # C corpus + compile check on the Tiger machine
    LOOSE_NAMES=1(C++ only) EXTRA=Userspace/<bin>/ppc/extra_decls.h sh Tools/userspace/verify_corpus.sh <name> <slice> $SCRATCH/n_<x>
`run_corpora_and_verify.sh`, `run_landing_pads.sh`, `run_unowned_code.sh` are the exact drivers used (paths are the author's; edit SCR/TG).
Then `raw_blocks.py` -> `raw_emit.py` (data/asm blocks, byte-verified) -> `text_complete.py` (accounting) -> `unowned_blocks.py`.

## Stage B - the Ghidra dumps (what was archived)
1. import the ppc slice into a project and analyse (`analyzeHeadless <proj> <name> -import <slice>`), then `-postScript FindMoreFuncs.java`
   (functions for code a `bl` reaches that auto-analysis missed). `import_rest.sh`/`decomp_rest.sh`/`redump.sh` are the original drivers.
2. `DecompAll.java <out>` and `DumpRanges.java <out>/RANGES.tsv` (`-process -noanalysis -readOnly`).
3. libGLProgrammability and GLDriver only: `FixSwitches.java <addresses>` writes JumpTable overrides for Darwin embedded switch tables Ghidra could
   not recover (`failed_switches.json` = the site lists: dump warning sites that coincide with a `bctr` followed by table words), then
   `RedumpContaining.java <out> <addresses>` re-decompiles the affected functions, then `DumpRanges.java` again. `_ShCompile` additionally needs
   `PatchConstSwitch.java 0x97ba14bc 0x97ba15e0 0x97ba17ac 0x97ba1854` (it removes the function's overrides first - an override under a patched
   instruction kills the decompiler) and a re-dump; its RANGES row was widened by hand to include the four blocks.
4. landing pads / orphan code: `CreatePads.java pads_<x>.tsv <out>` and `CreateOrphans.java orph_<x>.tsv <out>` (the tsv files are here). CreatePads
   marks `_Unwind_Resume` noreturn, which shrinks owner function bodies in the project: keep the pre-pad RANGES for comparisons and
   `RemovePads.java` afterwards.

## Stage B2 - call-accurate dumps (issue #61, second pass)
The archived dumps are made from a COPY of the project with these steps (scripts: `regen_glprog.sh`, `regen_glprog_companions.sh`, `regen_gld.sh`,
`regen_gld_companions.sh`, `regen_32bit_signatures.sh`; `filter_dump.py` restricts a fresh dump to the archived function set; `repo_regen.sh` rebuilds a
repo corpus + verification + archive). They fix defects that made the decompile print calls wrongly (see `Userspace/README.md`, "Call-argument accuracy"):
1. `gs/NopMillicode.java LO HI` - `bl` into the register-save millicode (stfd f14..f31 chain) becomes a `nop` in the analysed copy (the decompiler models it as a
   call that clobbers r3..r10).
2. `gs/CommitLiveSigs.java [OLD_DUMP] ` then `gs/CommitLiveSigs.java EXTEND` - machine-code liveness (registers read before written, closed over calls and
   tail jumps) gives each function's argument registers and return register; EXTEND keeps Ghidra's typed signature and only appends what it lacks.
3. `gs/RemoveExtras.java DUMP_DIR...` - back to the function set of the archived dump (the project also holds the landing-pad/orphan functions and their
   disassembly, which change how main functions print).
4. `gs/UniqueNames.java` (C++: colliding demangled names -> mangled symbol), `gs/ThisToStdcall.java` (`this` explicit), `gs/CopySigToStubs.java` (PIC stubs of
   in-image functions get the real function's signature; matched by mangled name).
5. `DecompAll.java` (retries a function that exceeds the default limits with 256 MB payload / 1800 s: GLDriver `FUN_00115fa0`), `DumpRanges.java`; refresh the
   thunk names of `RANGES.tsv` from the new dump.
Checks: `Tools/userspace/detect_dropped_args.py`, `detect_short_calls.py`, `check_import_binding.py`, callee compare **without** `LOOSE_NAMES` for C++ (the
variable is tested for presence: `LOOSE_NAMES=0` still means loose).

## Stage B3 - targeted re-decompiles (issues #67-#72, 2026-09-25)
`regen_b3.sh OUT` (address lists in `b3/`) works on copies of the B2 projects and re-decompiles only the functions it changes; their files replace
the ones in the archived `n_<x>` dumps. Each step fixes a defect class the GLSL differential test or a link check exposed:
1. `gs/PatchConstSwitch.java` on the seven constant-index switches of the glprog parse helpers (`TParseContext::error`, `ParseBinary` x2,
   `ParseUnary`, `ParseSelection`, `ParseLoop`, `ParseBranch`: an inlined `TInfoSink::prefix(EPrefixError)` compiled to `lwz r0,K(table); add; mtctr; bctr`).
   Ghidra had printed a call through the stock table address (the live case body was never transcribed); the listed `bctr`s become `b target`, the seven
   RANGES rows are widened to the flow-reachable code (`Tools/userspace/flow_ranges.py`, `b3/ranges_widened_glprog.tsv`).
2. `gs/SetValueReturn.java`: functions whose own decompile printed `void` although the stock leaves the result in r3 and callers read it
   (`std::string::_Rep::_S_create` returned the new rep; the C returned whatever r3 held). Candidates = void-printed functions whose callers use the
   value in the C, kept when a stock call site reads r3 after the `bl` (`Tools/userspace/ret_used.py`; gcc never reads r3 after a void call) or the
   function's epilogue sets r3: 13 glprog, 25 GLDriver, 1 GA.
3. `gs/OverrideVariadicCalls.java`: printf-family calls with a literal format get a call-site signature override with exactly the arguments the
   format consumes (46 glprog `sprintf(buf, "%d:%d", line)` calls had lost the column register).
4. `gs/FlattenStructParams.java`: by-value iterator/tag parameters (`__normal_iterator`, the 1-byte `forward_iterator_tag` whose storage was
   UNASSIGNED) become `undefined4` in their argument slot, for all 148 glprog functions that have them (`gs/ListStructParams.java`). Those types made the
   decompiler misattribute call arguments ("WARNING: Heritage AFTER dead removal", 42 glprog functions; `std::string(const char*)` passed
   `strlen(s)` as the string). After it, no dump file carries that warning, and six hand patches of `patches.py` were retired as superseded.
5. `gs/OverrideIndirectCalls.java`: every indirect call (`bctrl`: virtual calls, function pointers; 1288 in glprog) gets a call-site signature: an 8-argument
   override, then the arguments up to the last one that carries a value the caller defines (data flow; the caller's own untouched input registers
   are dropped), bounded by the registers actually set up between the previous call and the `bctrl` (a tail `bctr` keeps the data-flow count), never
   fewer than Ghidra printed. Ghidra had printed virtual calls without their object (`(**(code **)(*p + 8))()`) or with 2 of 5 arguments
   (`TType::setType`).
6. `gs/ExtendParams.java`: functions whose own decompile reads an argument register it does not declare (`in_r4`: TIntermAggregate::setName is
   `addi r3,r3,0x54; b assign`, passing the caller's r4 on) get the parameter, when stock callers set that register before the call
   (`Tools/userspace/param_used.py`) or, for functions reached only indirectly (virtual methods), for every register the body reads; PIC stubs
   of the same name are extended too (callers through a stub print with the stub's signature). b3/extend_*.txt: 59 glprog, 31 GLDriver, 1 GA, 1 VA.
7. `gs/WidenParams.java`: parameters typed narrower than their register although the function rebuilds the whole register
   (`CONCAT31(in_register_0000000c, param_1)`): ParseOperand::GetAsSourceVar(bool) had the demangled `bool` on r3, which carries the hidden
   struct-return pointer, and callers passed that stack address cast to bool (44 glprog functions, b3/widen_glprog.txt).
8. Stack parameters (`gs/ExtendParams.java` again, lists b3/stackparams_*.txt): Ghidra's PowerPC cspec is SysV and never gives a function more
   than the eight register arguments by itself; a 9th+ argument word (stored by the caller at 0x38(r1)) was read by the callee as an uninitialised
   local `in_stack_00000038`, and callers dropped the argument. `_glpDisassemble2Op` takes the address of its caller's flag word as argument 9;
   with the argument gone the word looked unaliased, its tests folded to constants ("Removing unreachable block") and the rebuilt
   `_glpPPShaderToProgramString` never printed "TEMP scratch;". The functions come from `Tools/userspace/instack_table.py` (positive offsets),
   the counts and call sites from `Tools/userspace/stack_params.py`; parameters 9+ get explicit Darwin storage (0x38 + 4k - dynamic storage would
   put them at SysV's Stack[0x8]), `nofp` drops invented float parameters first (`_InterpreterLoadSource`: eleven, the body only writes FPRs).
   Iterated to closure (functions that forward their own stack arguments appear once their callee takes them): 14 glprog, 70 GLDriver
   (FUN_00029290 by hand: its committed signature was `(void)`; its callers are orphan code). After it no dump file reads a positive
   `in_stack_` offset except six glprog and two GLDriver clipped fragments that nothing calls. Not changed: negative `in_stack_` reads are
   over-arity arguments (SysV-stacked fparam_9..13 of 57 signatures, `gs/ListStackParams.java`); 56 are never read, FUN_0002bbc4's goes on to
   FUN_00090470, which uses no FPR.
9. GLDriver's two embedded jump tables that Ghidra never resolved ("Jumptable with 0 entries", the C jumped into the stock table as a call):
   `FUN_000d0488` (0xd072c, 32 entries / 9 targets, `param_8 < 0x20`) and `FUN_000d0888` (0xd0aa0, 4 targets) - `gs/FixSwitches.java`, owners
   re-decompiled; their RANGES rows are widened to the case code by step 10. Every other "indirect jump treated as call" in the five dumps is an epilogue tail call through a
   function pointer (`lmw ...; mtctr; bctr`) or an import stub's jump, which the C prints as call + return - equivalent (`Tools/userspace/jumptable_triage.py`).
   The same step fixes FUN_00002ae0, entry 0 of the dispatch table `_gldInitDispatch` hands out - the driver's glAccum(ctx, op, value): the stock reads
   r3, r4 (the op, `switch` 0x100..0x104 = GL_ACCUM..GL_ADD) and f1; Ghidra had `(param_1, double)` and the C switched on an uninitialised `in_r4`.
   ExtendParams now inserts GPR parameters in front of float ones (Darwin gives an int after a double the GPR the double shadows).
10. Switch owners' RANGES: when Ghidra's decompiler recovers a jump table it transcribes the cases, but the listing's function body - what RANGES
   records - stops at the `bctr`, so the case code counted as unowned ("switch-code", raw asm): FUN_00002ae0's five cases were an 11 KB "orphan"
   region (0x2b38-0x5610). `Tools/userspace/switch_ranges.py` follows every embedded table of each owner (the size from the `cmplwi` guard, words read
   from the binary - otool shows a negative offset as an FP instruction and 0x200 as `attn`; a constant-index table `lwz r0,K(base)` reaches only
   entry K/4) and widens 22 GLDriver and 31 glprog rows (b3/ranges_switch_*.tsv). What stays unowned: in glprog 76 blocks behind unused entries of
   constant-index tables (dead in the stock code, emitted as byte-identical asm), elsewhere only alignment `nop`s; unowned_blocks.py now calls a
   table whose words decode as instructions a table. __text accounting: GLDriver function bodies 1626832 -> 1647352 bytes, glprog 629768 -> 639588,
   0 bytes unaccounted. Side finding for #72: 20 orphan extents of unowned_code (14 GLDriver in 0x1efd0.., 0xc5538.., 0x10b3b4..; glprog one in each of the six
   constant-switch owners of step 3) now duplicate case code their owner transcribes, and 11 glprog landing-pad extents run into the next
   function's entry.
11. `TPPStreamCompiler::error` / `::warning` (glprog): r3 is `this`, Ghidra put the demangled `bool` there; the body read `this` as `in_r3` and
   callers passed `SUB41(this,0)`. WidenParams (now matched by namespace-qualified name, so `TParseContext::error` is not touched; PIC stubs by
   their `<EXTERNAL>::` name) on the two functions and the stub, callers re-decompiled (b3/widen2_redump_glprog.txt). Found by
   `Tools/userspace/inreg_liveness.py` (Userspace/README.md, "Undeclared argument registers").
12. Floating-point arguments and results. Darwin's PPC ABI gives every float argument a slot in the GPR sequence too (a double shadows two GPRs)
   and passes f1..f13 in registers; Ghidra's cspec is SysV. `gs/DarwinStorage.java` lists every signature whose storage differs: only GLDriver's
   `_ecvt(double, int, int*, int*)` had an integer in the wrong register (r3/r4/r5 instead of r5/r6/r7), so its caller FUN_000cdc3c (the driver's
   float formatter) passed `param_2` as the decpt/sign pointers and its minus-sign / negative-exponent code was pruned as unreachable; the others
   only move the unread fparam_9..13. FUN_000cdc3c's own value is an undeclared f1 (`in_f1`) that all 17 stock callers load - `gs/AddDoubleParams.java`
   (found by `inreg_liveness.py ... fpr`, which classifies the 19 functions with `in_fN`: that one real, the rest forwarded garbage). The libm
   imports had no signature, so results were read from r3 / an unassigned `extraout_f1`: `gs/SetLibmSignatures.java` gives them their prototypes
   (GLDriver 11, glprog 17, VA 2 functions + stubs) and their callers are re-decompiled; ghidra2c also declares them with their real return type.
   `Tests/userspace/ftoa_test.c` compares FUN_000cdc3c stock vs rebuilt on 20 values: identical (the build before step 12 died with SIGBUS; with only
   the ecvt/f1 fixes every exponent printed as `e00`).
13. Misplaced function entries. gcc sometimes scheduled the first instructions before `mflr r0` - the entry compare (`cmpwi cr7,r4,0`), the CR
   save and a `cmplwi` (`mfcr r2; cmplwi cr7,r3,5`), or `stmw; or. r29,r4,r4` - and auto-analysis started those functions at the `mflr`. The run
   before it became an orphan and the decompile tested an uninitialised `in_cr7` / `in_cr0` or read `unaff_r29`: GLDriver FUN_0010b334 had five of
   its six switch cases pruned, and glprog's `___gxx_personality_v0` and `_glpDCBRealloc` branched on garbage. `Tools/userspace/fallin_entries.py`
   lists entries that the preceding code falls into; the 19 whose decompile reads a register that run sets (17 GLDriver, 2 glprog - the other two
   glprog hits are FUN_97b88a90/97b89f04, patched in patches.py, and a saveFP piece) are re-created at the true entry by `gs/MoveEntries.java`
   (b3/move_entries_*.txt); `Tools/userspace/apply_moves.py` moves their INDEX/RANGES rows and dump files. Afterwards no GLDriver function reads an
   entry-set register, and `Tools/userspace/prune_orphans.py` drops every orphan whose code a function now owns: glprog 8 (the two moved entries
   and the six constant-switch owners' duplicates), GLDriver 31 (the 17 moved entries, FUN_0010b32c's switch cases, and the FUN_0001ecd0 /
   FUN_000c5460 case-code duplicates) - the #72 duplicate list.
14. Call arguments the decompile dropped. `Tools/userspace/callarg_check.py` compares, for every direct call, the constants the stock caller loads
   into r3..r10 with the literal arguments of the decompile's calls to that callee (10112 GLDriver constants). Two classes:
   * imports without a signature print only the arguments the decompiler happens to see: GLDriver called
     `io_connect_method_scalarI_structureI(connect, 0)` where the stock passes six (the scalar array, its count, the struct and its size reached the
     kernel as whatever r5..r8 held). `gs/SetImportSignatures.java` gives ~100 IOKit / libSystem / CoreFoundation / dyld / C++-runtime imports
     their argument counts (GLDriver 132, glprog 80, VA 40, GA 66 functions incl. stubs); libGL's pthread calls were already right.
   * arguments forwarded, untouched, to a call through a pointer: FUN_000e1564(ctx, size) calls ctx->alloc(ctx->allocctx, size) with the caller's
     r4 - all 20 stock callers load the size - but had one parameter, and the call's override (OverrideIndirectCalls: a caller's untouched input
     register is "not set") one argument. `Tools/userspace/hidden_params.py` lists argument registers live at entry beyond the declared parameters
     that stock callers set (57 in GLDriver: 20 are return pass-throughs, 12 reach no reader, 1 is the patched calloc wrapper); the 19 functions
     whose value reaches an indirect call get the parameters and at least that many arguments on their indirect calls (`gs/ForwardArgs.java`,
     b3/forward_args_gld.txt). Extending their direct callees as well (FUN_001054ec's chain into the same allocator callback) was tried and
     dropped: those callees are called from hundreds of sites that never set the registers, and Ghidra printed junk constants for them.
   glprog (hidden_params.py now resolves the unstripped image's `bl _name` calls): `std::string::_Rep::_M_destroy(const allocator&)` had only the
   demangled allocator in r3 - which is `this` - so its real argument r4, loaded by all 4 stock callers and read further down, was dropped; and
   `_M_replace<const char*>` forwards r8 (4/4 callers). Both extended (function and PIC stub; b3/forward_args_glprog.txt). VA's and GLDriver's
   other hits are dyld helpers inside the toolchain ranges, not linked.
   After both: 29 of 10112 GLDriver constants unmatched (was 154) plus 9 printed as the text address they equal (harmless: ghidra2c turns
   `&UNK_00003754` back into 0x3754), glprog 20 of 777 (no call there lost an argument; string literals with commas had been miscounted). The parameters ForwardArgs adds are `uint`:
   as `undefined4` Ghidra printed FUN_000e1564's allocation size 0x1740 as `FUN_00001740` - the rebuilt function's address - at four call sites
   (callarg_check.py reports such SYMBOLIZED-FUNCTION arguments; the dumps were produced with undefined4 and then `gs/RetypeParams.java`
   b3/retype_forwarded_gld.txt). The redumps also inline values Ghidra now reads from `__const` / `__literal` data (glprog 308, GLDriver 5
   declarations fewer): read-only, so equivalent.
   RedumpContaining now raises the decompiler's payload limit (FUN_00115fa0, 3500 lines, failed with "Response buffer size exceeded").
15. Integers and pointers in float-typed variables. Ghidra types a value by its uses, and a storage it shares with floats (a union array, a
   reused stack slot) makes it `float`; the C then converts the VALUE where the stock moves bits:
   * glprog `TIntermConstantUnion::fold` keeps int, float and bool constants in one `float *` array, and its C converted their values
     (`(int)fVar6` of the bits of a small integer); the function has no fctiw at all. CORRECTION: this step was first reported as fixing the
     wrong vector folding of `Tests/userspace/glsl_intfold2.vert`. That check compared with `diff <(..) <(..)` on Tiger, whose bash
     2.05b exits 0 whatever the contents - it did not. Instrumenting the fold showed its arithmetic right and its INPUT array overwritten: the
     cause was a dropped argument of an indirect call (step 17). The rewrite here stays (it is what the stock does), but it was not the fix.
   * GLDriver FUN_00180830 kept the object pointers FUN_001043f0 returns in float locals (`fVar7 = (float)FUN_001043f0(..)`, `*(T *)((int)fVar7 +
     0x98)`: 24 bits of mantissa); GA `_radeonSolidScanlines` & co. kept IOConnectMapMemory's address/size out-parameters and command counters in
     float stack locals (`local_1a0 = 2.8026e-45` is the integer 2; `puVar40[(int)local_1a0]` indexed 0).
   Fixes: `gs/SetPointerReturn.java` (FUN_001043f0 returns `void *`), `gs/RetypeLocals.java` on the stack locals `Tools/userspace/float_ints.py`
   finds (denormal literal assigned or `(int)local` used as an address: GA 16, GLDriver 12, glprog 1), and in ghidra2c `fix_float_int`: 32-bit
   PowerPC has no int->float instruction (a real conversion is the 0x43300000 magic sequence, printed as CONCAT44), so `(float)<int expression>`
   is always a bit reinterpretation (GH_U2F), and in a function whose stock code has no fctiw/fctiwz `(int)fVarN` is one too (GH_F2U) -
   `Tools/userspace/cvt_scan.py` counts the functions (GLDriver 175, glprog 50, GA 4, VA 1 without fctiw). 263 casts rewritten. GLDriver
   FUN_0009d410 remains: it compares an address with the bits of 1.0f (the stock does that too); same outcome.
16. Arguments still dropped at call sites (#70), found by `Tools/userspace/callarg_check.py`: for every stock `bl`, the argument registers set
   to a constant, an incoming parameter or a stack address, checked against the C call's argument at that position.
   * glprog `_InterpreterEmulateOp`: the noise ops called `InterpreterNoiseGeneratorCalculate1D..4D(param_1 + 1, local_130 + 4, in_r5)` - the output
     float[12] (r1+0x60) went out as an uninitialised register (patches.py); the PIC stubs of `InterpreterNoiseGeneratorCalculate4D` and
     `InterpreterTextureSamplerSampleTexelRECT` had fewer parameters than their definitions read (b3/extend2_glprog.txt).
   * GLDriver: its libGLProgrammability / libGLImage imports had no prototypes (`glgConvertType` printed 3 of its 8 arguments); FUN_00165b7c
     forwards r3..r9 to a call through a pointer (b3/glfix_redump_gld.txt).
   * glprog `_PPCRuntimeCompilerCompileAV` (2026-09-29, computed sources - `callarg_check.py` now compares `addi`/`lwz` of a parameter copy by parameter and offset): the RECT
     texture-sampler call kept `in_r5 = *(param_1 + 0xe30)` but passed two arguments (patches.py). `Tools/userspace/reg_supply.py` classifies every forwarded (PASS-*)
     register by terminal-call arity and by who supplies it: no GLDriver / glprog row is a lost argument (Userspace/README.md, "Who supplies a forwarded register").
   Remaining reports (GLDriver 14 constants, 16 parameters, 37 stack addresses) were reviewed: addresses passed through a variable, an empty
   `get_allocator` class, calls into empty functions - the tool's limits, not dropped arguments.
17. Indirect calls with some arguments dropped (#70). OverrideIndirectCalls.java widened only indirect calls the decompiler printed with NO
   argument; one printed with some kept just those. glprog `TIntermediate::changeAggrToTempConst` printed its first virtual `getType` as
   `(**(code **)(*param_2 + 0x38))(local_60)`: the stock passes the node in r4, the caller's own untouched r4. The rebuilt call built the type of
   a garbage object, the constant's array was allocated too small, and the next pool allocation (a TIntermConstantUnion) overwrote it: every
   folded vector constant came out as garbage (`-ivec4(1,2,3,4)` read `{0x7bb930, 2, 0x7bb600, 0}`; float vectors too), found by printing the
   array from the rebuilt fold. `Tools/userspace/indirect_args.py` lists the argument registers of every stock `bctrl` (written in the call's
   block, except a register that only serves as the base of the call target's load, or still holding an incoming parameter of the caller);
   `gs/ExtendIndirectCalls.java` widens the calls that pass fewer (glprog 61, GLDriver 721, GA 7, VA 7; an over-count is an extra argument the
   callee does not read). Five GLDriver calls with a float argument are left alone: all are `obj->vfunc_0xf0(float)`, the count came from the
   vtable temp. libGL's five (`glMap1d` & co.) are template-generated dispatch stubs that forward every register.
   With it, two link-stage fixes the probes exposed:
   * `rewrites.rewrite_pair_results` (a 32-bit result kept in an r3:r4 pair variable goes to the high word) matched only a call on one line:
     `uVar64 = TParseContext__addConstMatrixNode\n (...)` stayed in the low word, the parser read the node as null and typed `m[1]` of a
     `const mat2` as `const float` ("not enough data provided for construction"). The right-hand side is now parsed, and indirect calls count
     (glprog 100 -> 106 sites, GLDriver 94 -> 104). `Tests/userspace/glsl_constmat.vert`.
   * The re-decompiles inline read-only constants (GLDriver 64 fewer data symbols: `__TEXT,__const`/`__literal`, and 7 `__DATA,__const`
     pointers now printed as the address they hold, `&DAT_001dbd14` - relocated by the linker). An integer or pointer cast of a float literal
     is its bit pattern (ghidra2c): FUN_000a9ac0 `local_54 ^ (uint)1.0` - the stock XORs with the word of FLOAT_001aa0e8, 0x3f800000.
   Checked with `Tests/userspace/glsl_probes.sh` (cmp on files; the pre-fix image fails it), gld/glprog/GA/VA/libGL tests, ftoa_test.
Step 2 was repeated with an exhaustive candidate set - every function whose C returns nothing, checked against every stock call site
(`Tools/userspace/ret_used.py`): `AllocateAtom`, `NewSymbol`, `lNewBlock`, `glpWriteSourceOperand` (214 callers)... (b3/setret_*.txt: 25 glprog, 42
GLDriver, 3 GA, 3 VA; two GLDriver/GA hits are register-save millicode, r3 merely passes through).
18. printf-family calls whose format lives in a global pointer variable (`sprintf(buf, DAT_x)` with DAT_x -> "%s.%s"): `gs/OverrideVariadicCalls.java` reads the pointer
   from the image and now also NARROWS a call that passes more arguments than the format consumes. Run on a copy of glprog-ia (`glprog-vf`) over every function with a
   non-literal printf-family format (`b3/variadic2_glprog.txt`; 8 calls + `TIntermLoop::compileNode`'s literal `"%s%d"` that had lost its counter) and the nine
   functions re-dumped (`b3/variadic2_redump_glprog.txt`). `Tools/userspace/format_check.py LINKED_TREE` audits every printf-family call of a linked tree against its format.
19. `gs/SetPointerReturn.java` on `_glpPPDisassemble` and on its PIC stub (0x97c20720): the function returns the disassembly text in r3, Ghidra typed it `double` and the callers
   (`TGenericLinker::getPPStreamString`, `TPPStreamCompiler::getPPStreamString`) read an uninitialised `extraout_r3` (b3/ptrret_*.txt; project glprog-pr). The same step
   re-dumps the callers of functions with 9+ parameters whose stack arguments were lost (`Tools/userspace/stackarg_calls.py`; b3/stackcallers_redump_*.txt: three glprog and five
   GLDriver functions, from glprog-pr / gld-ia).


## Stage B4 - the patched decompiler and the other corpora (2026-11-10 audit of GLEngine's defect classes #22b / #23 / #24)
The Ghidra decompiler binary in `Ghidra/Features/Decompiler/os/linux_x86_64/decompile` is the PATCHED one (`Tools/userspace/ghidra_patches/`: float compares are not flippable;
md5 32a1a9b8c2a127219594179d930d0e02, the unpatched binary is b69341805caa578be4dbd57ea1c086e2). A dump made with it differs from the archived ones only where a float compare was
printed in the NaN-unsound flipped form (`a < b` instead of `!(b <= a)`). Every archived dump of this directory (`n_*`, `p_*`, `o_*` of GA, VADriver, libGL, libGLProgrammability,
GLDriver) was made with the UNPATCHED decompiler; GLEngine's was regenerated with the patched one (`Userspace/GLEngine/ppc/EVIDENCE_fnfuzz.md` section 18).
 - Which functions differ: a `DecompAll.java` of the final project of each chain (gld-ext / glprog-un / r32-va-ret / r32-ga-ret / r32-libgl, i.e. the B2 projects) with the patched and
   the unpatched binary, text-compared: GLDriver 38, libGLProgrammability 7, VADriver 2, GA 0, libGL 0 functions (`b3/float_compare_redump_{gld,glprog,va}.txt`). Classes #22b (`(double)((ulonglong)hi << 0x20)`)
   found 0 times in any corpus.
 - Re-dump of exactly those functions with the patched binary: `RedumpContaining.java <out> $(cat b3/float_compare_redump_<x>.txt)` on the LAST project of the chain (gld-ia, glprog-pr, va-ia).
   Checked by also re-dumping with the unpatched binary: that re-dump equals the archived text for only 10 of the 47 functions (so the patched re-dump of those 10 IS the archived text with
   the compare form corrected); for 31 of the 47, `diff -u unpatched-dump patched-dump` applies to the archived text with `patch -F0`, for two more with fuzz on context lines only; the others differ in local-variable numbering and in constants Ghidra now inlines instead of printing `FLOAT_001aa0d4` (the archive of those was
   made before the later steps), so a patched re-dump is a hunk source, not a drop-in replacement.
 - The committed corpora (`Userspace/<bin>/ppc/part_*.c`) were generated from the unpatched dumps and then renamed / edited by hand, so they still carry the flipped compare form
   in these 47 functions; NOT yet changed (a NaN operand takes the other branch; found by the GLEngine NaN fuzz, which has no counterpart for these images).
 - Class #24 (call-argument registers lost at an indirect call): `indirect_args.py` / `ExtendIndirectCalls.java` count the INTEGER registers of `bctrl` only. Audit of the stock
   disassemblies (indirect `bctrl`/`bctr` sites with f1..f4 written before the call): libGL's 148 float stubs are written from a template (`fix_gl_stubs.py`) and are right; GA, VADriver, libGLProgrammability
   have none; GLDriver had seven call lines on the object at `compiler + 0x30c` (vtable slot 0xf0, argument `this` in r3 and the float in f1) that either dropped `this` or put the double first
   (which places `this` in r5): `IRInst__canFoldConstantSource` (2), `IRInst__allSelectsAreHwConstants`, `IRInst__foldCompareConstResult`, `ValueKey__mixLiteralSources` (2),
   `PackState__tryPlaceInstructionSources`. Fixed in the corpus with a prototype cast `((int (*)(int *, double))slot)(this, value)`, the form `IrCos__fold` / `IrSin__fold` already use
   (stock: `lwz r3,0x30c(rX); lfs f1,..; bctrl`). The archived dump keeps the old text.

 - Class #25 (float <-> integer: a value conversion printed as a bit-cast, or a bit move printed as a conversion; issue #236). Found in GLEngine by the instruction-count audit
   (`fctiw*` per function, stock vs rebuilt `otool -arch ppc -tV`: 30 functions differed, 2 explained benign after the fixes) and by the fnfuzz differential (`_glCallLists_Exec`
   GL_INT/GL_UNSIGNED_INT read through a `float *` and converted; `_glPixelMapfv_Exec`). Four shapes: (a) `(int)GH_F2U(*(float *)X)` where the stock has `fctiwz`; (b) `GH_U2F((unsigned int)(X))` where the stock has `frsp`
   or the 0x43300000 magic-double idiom; (c) `undefined4` word locals assigned a float and stored as float (`_gleGetHistogram`): the conversions must be bit moves; (d) a callee Ghidra typed `double`
   (an indirect-call tail leaving f1 / r3 as they were) whose call result was assigned to an int local: the caller grew an `fctiwz f0,f1` the stock does not have (20 sites). Root is `ghidra2c.py`
   `fix_float_int` / `resolve_float_casts` (41 functions in `float_cast_residual.txt` are still unreconciled) plus the Ghidra types; the GLEngine sites were fixed by hand in the corpus
   (`EVIDENCE_fnfuzz.md` section 21). NOT yet audited with the same count method: GLDriver, GA, VADriver, libGLProgrammability (the stock/rebuilt `otool` dumps are needed). The int -> float direction
   (`lis r,0x4330` count) is too noisy to use as a detector; use the compile-time type check (`GH_UCHK`) for it.

 * Class #25 detector status (Dec 9): the generator (`ghidra2c.py` `fix_float_int` / `resolve_float_casts`) is NOT changed: the residual is handled by AUDITS that every corpus must pass, not by a generator rule (a rule cannot know whether a word is a float or an integer, Ghidra's type is the only input and it is wrong in exactly these sites). The audits: (1) `Tools/userspace/cvt_true_extent.py` (GLEngine/GLDriver: `fctiw*` per function over the stock's TRUE extent - the ledger size can end before the function does, and the rebuilt symbol range can include a neighbour); (2) `fma_audit.py FPMODE=1` with `FMA_TRUE_EXTENT=N` (all five corpora: conversion and float-op histograms; N = largest ledger gap taken as a function's tail) read per row: a row whose conversions differ is either an extent artefact (check both extents), a deliberate backport change (cite the commit), or a defect; (3) `unsigned_cvt_diff.py` (plain vs 2^31-split unsigned conversions); (4) `TD_FLOATGRID=1 TD_FLOATEDGE=1` trace_diff for functions the emulator can reach. Found by (2) on Dec 9: VADriver `ava_set_attribute` attribute 0x1b (byte converted to float with the int->float magic idiom and passed as a float bit pattern where the stock passes `extsb(word)`).
 - Class #23 for the other corpora (issue #237, applied Nov 10-11): `apply_fcmp_atoms.py` (compare-atom sequence aligner; `--positional` for functions whose operands are variables holding constants) negated 305 atoms
   (GLDriver 183, libGLProgrammability 103, VADriver 19). Caveats found while verifying it: (a) the patched decompiler is NOT an oracle where the stock tests the unordered bit itself (`cror 30,31,28`; a patched dump
   then prints the NaN-sound form of the compare the stock does NOT make): `0x18a40` (9 sites) and `0x159b58` had to be corrected back by reading the stock asm; (b) the aligner pairs atoms by SHAPE, so two atoms of the same shape
   (left/right or top/bottom halves, `ae80`) can be negated crosswise: every changed function must be fuzzed in NaN mode (`FNFUZZ_NANMODE=1`) against a control image that still DIFFs; (c) libGLProgrammability cannot use the import interposer
   (the `PP*` callees are inside the dylib), so its changed functions are checked in plain rows only.
 - Class #26 (float association: Ghidra marks its float `+` / `*` tokens associative and prints the right-nested tree `x + (y + z)` as `x + y + z`; C reads `(x + y) + z`, which rounds differently from the stock's fused-madd
   chains). `Tools/userspace/gs/DecompAll.java` with `DECOMP_PAREN_FLOAT=1` keeps the parentheses (GLEngine was generated that way). GLDriver, GA, VADriver, libGLProgrammability, libGL were not: re-dumped with and without it and
   compared statement by statement, 28 functions had parenthesis-only differences (GLDriver 15, GA 5, VA 1, libGLProgrammability 7, libGL 0), about 73 real sites; `Tools/userspace/apply_paren_float.py FLAT PAREN CORPUS ADDR [--write]`
   inserts them in the corpus (interval of operands of an arithmetic chain, aligned by order among chains of equal key; a printer artefact, a misplaced closing parenthesis in libGLProgrammability `0x97bcdd50`, is done by hand).
   Found by `gld_normalizeVec3` (2 of 2000 plain trials). Use `DECOMP_PAREN_FLOAT=1` for every dump of these corpora.
   Procedure / acceptance check (Dec 9): re-dump every final-chain Ghidra project twice (copy the project, `DECOMP_PAREN_FLOAT` unset and `=1`; `DecompAll.java` prints `paren-float functions N sites M` and leaves a function flat,
   logging `unbalanced, function left`, only if its injected parentheses do not balance; string/char literals and Ghidra string-label names are ignored by that check) and run
   `Tools/userspace/paren_float_audit.py FLATDIR PARENDIR Userspace/<X>/ppc`: it prints `LEFT` for a function whose corpus has fewer chains of a key the paren dump added (or still has the flat chain). Pass = `left 0`, and the
   `unbalanced` count is 0. Dec 9 result: GA 5/5, VA 1/1, libGL 0, libGLProgrammability 7/7, GLDriver 16/16 pass (the pre-fix control, corpus at `eb15ff10^`, reports 13 LEFT in GLDriver). The audit found two nested chains still flat in
   `gld_validateDirtyState` (fixed). Then fnfuzz (plain rows, 3000+ trials) of the changed functions against the image, with a control image from before the fix that must still DIFF for `gld_normalizeVec3`.
 - Class #27 (single vs double precision: the stock does `frsp` + `fmuls` / `fadds` on single operands, the corpus multiplied in double: `floatToFixedSaturate`, `IrLogInternal__fold`). Detect by operation counts per function
   (`flop_audit.py`: S = fadds/fsubs/fmuls/fdivs/fsqrts/fres, fmadds-family counted twice; D = the double forms; and `frsp`), stock vs rebuilt `otool -tv`; `fnfuzz_gen.py` with `FNFUZZ_ALL=1` writes the whole function list for it.
   The count has false positives where the rebuilt symbol table lacks a local symbol (the range runs into the next function) and where -O0 / CSE changes the number of operations; every flagged function was read.
 - Class #28 (a float word read as an integer): a data word declared `unsigned int` / `undefined4` that the code uses as a float (the stock keeps the rounded value in a register). VADriver `ava_render_hue_saturation_pass`
   negated and added `hueSaturationConstReg*` as integers. Fix: `GH_BITS_F(word)` for the read and `GH_F2U(expr)` for the store. Scan: a name of an integer-typed extern in arithmetic next to a float literal / cast, or negated
   (`= -NAME_0000xxxx`); VA 92 / GA 13 / libGLProgrammability 436 integer externs, only the 3 statements of that function.
 - Fuzz methodology for these corpora: `FNFUZZ_STACKFILL=0` (harness stack residue made a clean function differ 1 in 400), `FNFUZZ_NANCANON=1` (NaN payloads), >= 2000 plain trials for float functions (a difference in the
   last bit shows in 0.1 - 1 % of random inputs; 400 trials missed `gld_normalizeVec3`), a ledger is valid for ONE image (regenerate with `fnfuzz_gen.py` per image: the addresses shift), and a mismatch control image that still
   DIFFs for every change.
 - Dropped floating-point parameters (issue #238, `ILReader__appendFloatConst`, `textPrintDoubleShortest`): Darwin PPC passes a double in f1..f13 AND reserves the GPR slots it would occupy (a double in position 3 takes r7/r8),
   so the corrected prototype appends the doubles AFTER the integer parameters Ghidra recovered (`(a, b, char *buf, uint cap, double v, double tol)`), it does not interleave them. Ghidra recovers only GPR parameters and the
   step "strip never-used trailing parameters" (#212) removed real FP parameters. Detect: FPR liveness at the stock function entry (`fpr_param_audit.py`, `fpr_live_audit.py`; false positives: loop accumulators that are
   written before they are read) against the corpus signature, and the imp-ledger fuzz of every function with a `d` in the ledger signature.
 - Harness traps found here: (a) a rebuilt libGLProgrammability / libGL must be fuzzed through `us_<sha>/sbs/` - `us_<sha>/glprog/` carries the stock's install name and dyld loads the stock for both sides (11 of 11 bogus DIFFs);
   (b) out-of-range table indexes (`gld_buildTextureHardwareState`, format index 254) read image-layout-dependent pointers, use `FNFUZZ_PROFILE=narrow` to separate them from code differences;
   (c) `FNFUZZ_VERBOSE=1 FNFUZZ_DUMPARENA=prefix` writes `prefix.S` / `prefix.R` (the 0x20000-byte arena of the first differing trial) for an offline word diff;
   (d) deliberate deviations (#64 `ILReader__currentOpcode` clamp, #139 MIN_LOD clamp) are classified by building a throwaway variant image WITHOUT the deviation and showing 0 differ (EVIDENCE_fnfuzz.md section 22.5).
 - Class #29 (fused multiply-add choice, issue #244): for `a*b - c*d` the stock (Apple gcc 4.0, fusion at RTL level after scheduling) and the image compiler (`build.sh` runs the host's Apple gcc 4.0.1 build 5370, not gcc-7; it fuses only inside one basic block, first multiply
   first) can fuse different products, and the result differs in the last bit. Typical source: Ghidra's hoisted temporaries (`p = a * b;` before an `if`, `p - c*d` inside it) - write the product at its use site and keep
   a separate local for a value that is reassigned in between (`gld_updateInverseMatrix`). Detector `fma_audit.py`: per function counts of fmadds / fmsubs / fnmadds / fnmsubs (and double forms) plus fmuls / fneg, stock vs
   rebuilt `otool -tv` (watch for spill-over where a rebuilt function has no local symbol); a flipped pair in one function keeps the mix, so fuzz the function at >= 6000 plain trials (a last-bit difference shows in 0.05 - 0.1 %).
   Join shape (`gld_validateDirtyState`, #251): `p*p + xy` after an if/else whose one path assigns the constant 1.0 - gcc 4.0 sinks the product into the predecessors and the add at the join is unfused; `__asm__("" : "+f"(p))` on the constant path keeps it opaque and gives the stock's single `fmadds` (the `__builtin_fmaf` route does not work: gcc 4.0 emits a libm call).
 - Class #29 addendum (Dec 9): single vs double fusion. Stock `fmadds` (one rounding) vs `fmadd`+`frsp` (two) differ in the last bit; `fma_audit.py` `FPMODE=3` lists SF / DF / DU per function; fix single sites with `__builtin_fmaf` / float locals, DF sites with `GH_FMADD`, and stop unwanted fusion with `GH_NOFUSE(x)` (ghidra_c.h). Audit traps: ledger sizes can span the next function, tail-called helpers inlined in the corpus, merged case tails, jump-table words that decode as FP ops. Verify with `TD_FLOATGRID=1` trace_diff (floats with small denominators).
 - Class #30 (unsigned conversion, issues #247-#249): the stock converts a float to an integer with one signed `fctiwz` (then maybe `xoris` / `addis 0x8000` for the unsigned case); Ghidra prints `(uint)(double)` which the image compiler
   compiles as the full unsigned expansion, or drops the `+ 0x80000000`. Write `(uint)(int)(...)` where the stock has one `fctiwz` and no bias, `(int)(x - 2147483648.0) ^ 0x80000000` / `+ 0x80000000` where it has the bias.
   Dead Ghidra locals `*Scratch = (longlong)(int)f` double a conversion: delete them. Detector `op_audit2.py KIND ...` (`fctiw`: per function fctiw / fctiwz counts, stock vs rebuilt `otool -tv`, stock size clipped to the
   next corpus function; spill-over where the rebuilt function has no local symbol).
 - Class #31 (decimal literal, issue #250): a float constant printed with eight digits (`2.1474836e+09`, `1.8446744e+19`, `0.999975`) is a double in C. In float arithmetic add the `f` suffix; for a power of two write the exact
   value (`2147483648.0`, 2^64, 2^-64). Grep the corpus for `[0-9]\.[0-9]{5,}e[+-]` and for 5-9 digit decimals inside `float` expressions.
 - Class #32 (uninitialised pseudo-return variable, issue #252): Ghidra names the value a call leaves in r3 / r4 as a local (`r3Out`, `r3AfterFree`, `r4AfterFree...`) that is never assigned; the function then returns / forwards an
   uninitialised word, so the rebuilt function returns stack garbage where the stock returns the callee's r3 (`free` returns its own status, `operator delete` returns it, `_BitSetFree`, `_FreeStringTable`, ...). Write the call as an
   assignment (`r3Out = ((int (*)())_free)(p);`) and return that. For an r3:r4 pair use a second declaration of the same symbol with a 64-bit result (`extern undefined8 _free_r3r4() __asm__("_free");`).
   Never call through a cast to a pointer whose return type differs from the declaration (`(uint (*)())f` of an `int` function, `(undefined8 (*)())f`): Apple gcc 4.0.1 compiles the call as an abort ("note: if this code is
   reached, the program will abort"; the first instruction of the caller becomes `twnei r3,0`). Detector: compile every part with `gcc -S` on the host and grep for `will abort`.
 - Class #33 (narrow-typed 32-bit words, issue #253): libgcc EH code keeps 32-bit words (context slots, LSDA header words, exception header words, the personality routine's switch value) in `uchar` / `byte` locals or reads them with
   a `uchar *` cast, so the rebuilt code uses `lbz` / `stb` where the stock has `lwz` / `stw` (garbage in the upper bytes of a stored word). Type the words `uint`. Detectors: `op_audit2.py w` + `w_flag.py` (byte / half
   access counts per function, stock vs rebuilt), `w_off.py` (per-offset access width), `narrow_params.py` (parameters declared narrower than the stock's register use).
 - Table-index artifacts: a fuzz-supplied byte indexing a table past its end (`textureFormatTable[0xff]`, `RegKind__flagBit0`, `swizzleVariantStartTable`) reads image-layout dependent data in stock and rebuilt alike and
   differs between images. Confirm with a hardware watchpoint on the differing arena word (gdb `FNFUZZ_ONE=S|R:trial`, `watch *(int*)ADDR`): both writers read the same out-of-range table entry. The narrow profile does not show it.
 - Out-of-range indexes / hoisted loads: the stock's scheduler hoists a load above the branch that uses it (`*translator + *(*translator + 0x54) * 8`, `fragmentTranslateScalarMath*`); Ghidra prints it inside the branch. Harmless on a
   valid object but the stock faults earlier on a garbage pointer: read the dump's first loads against the prologue of the stock (gdb `FNFUZZ_ONE=S:trial` shows the stock's fault pc).

## Reproducibility check (GA, from scratch)
A fresh import + FindMoreFuncs + DecompAll + DumpRanges reproduces the archived function set and RANGES exactly; 9 of 82 dump files differ only in
stack-variable naming (`local_28` vs `uStack_28`) - Ghidra's stack analysis is not fully deterministic between sessions. The archived dump is the
authority.
