# GLDriver unhit-block specs (H request, fork F, Dec 19) — head3xx7 20782dd9, unhit_gld_h7.tsv
Rows: led_gld_h7.tsv (ids 9140-9151 are placeholders; `id name stock head size sig ret`; head size = distance to the next nm symbol, so a few are padded; stock addresses/sizes from the source comments). One spec per row, imp/interposed or rz as the existing row (arguments are graph pointers / picks; LISTCTX unset). All specs were checked in the unicorn emulator on the STOCK image (cov.py: per-`func`-alternative run, union of executed instructions; harness picks are enumerated by hand in the emulator since it takes the first pick value). NOT a G5 run.
| row | spec | emulator union (stock instrs) |
|---|---|---|
| gldUpdateTextureTargetDirtyMask | fr_gld_updatetexturetargetdirtymask.spec (3 alts) | 30/31 (miss = padding nop 3e22c) |
| gldResetProgramEntryDefaults | fr_gld_resetprogramentrydefaults.spec (count byte 0/1/3) | 49/49 |
| gldRemoveProgramFromList | fr_gld_removeprogramfromlist.spec (list 3/1/0; arg1 picks the 3 entries or 0x9999) | 36/40 per count-3 run; union with the picks covers all but 4 nop words |
| extvsGetSymbolStorageInfo | fr_extvs_getsymbolstorageinfo.spec (cached record / table search / not found / empty) | 42/46 (misses = nop padding 53114..5311c, 5316c) |
| gld_transformClipPlanes | fr_gld_transformclipplanes.spec (mask 0x3f/0/0x15, W 1.0 or not) | 119/122 (3 nop words) |
| FudoPs__vslot69_shouldFlattenIf | fr_fudo_shouldflattenif.spec (16 alts, gen_fudo.py) | 106/106 |
| R300VMachineAssembler__copyControlFlowToOutput | fr_r300vma_copycontrolflowtooutput.spec (count 0/1/3) | 33/33 |
| R520MachineAssembler__vslot79_setTexCompareFlags | fr_r520ma_settexcompareflags.spec (picks) | 79/79 |
| extvsPrepareHardwareProgram | fr_extvs_preparehardwareprogram.spec (16 alts, gen_ep.py) + _b | 612/2406 = PARTIAL (see below) |
| IRInst__query68AndWord4fNotMasked | fr_irinst_query68andword4fnotmasked.spec (8 alts) | 29/29 |
| R300VMachineAssembler__vslot14_assembleInstruction | fr_r300vma_assembleinstruction.spec (9 alts, gen_asm.py) | 142/143 (miss 19d230) |
| Compiler__initStaticLocals | fr_compiler_initstaticlocals.spec (no args) + FNFUZZ_FAULT=___cxa_guard_acquire:0:1 | see below |
Stock-normal 0 rows: the graph gives stock a complete object chain (list nodes embedded in the block and closed with `self` for DList; vtable slots with `fnq`; symbol/record tables with `set`). Fudo: callback idx 0/4 (succ query 1/0), 1/5 (pred query), 2/3 (then/else inst query28) are global per idx, so each case uses one idx per distinct value.
## Caveats
- extvsPrepareHardwareProgram: 9.6 KB, 554 blocks; the 16 variants (register-id sweep, vector/matrix/scalar attribute and uniform symbols, free/used slot arrays, flags) reach 612 of 2406 instructions in the emulator; the other ~75% (indirect uniform dependencies via extvsSymbolListGetIndex, shader+0x1c list, fog/position unit copy paths ctx+0x44 bits, the constant/texture-coordinate allocators) are NOT covered. This is a starting graph, not a coverage claim; send me the unhit list after a run and I extend it.
- Compiler__initStaticLocals: 253 unhit blocks = the 253 `if (___cxa_guard_acquire(..) != 0)` first-time arms; they run only when the guard import returns 1. Interposed run with `FNFUZZ_FAULT=___cxa_guard_acquire:0:1` (N=0 = every call). The emulator could not verify it: after the first forced guard the stock calls `atexit` through a lazy stub that the emulator leaves pointing at dyld (fault 8fe01008), so there is NO emulator coverage number for the forced arm; the unforced run covers 4591/8659 instructions. Ask: confirm the interposer answers `atexit` with 0 (the seeded answer) and that guard_release is harmless.
- All `pick` args and fnq values are stand-ins the harness will randomise per trial; alternatives were verified one value at a time.
- Ledger sizes `head` for query68/copyControlFlow etc. are to the next symbol; use H's listing sizes.
Tools: cov.py (emulator coverage over a spec), emu_cov_gld.py, gen_fudo.py / gen_asm.py / gen_ep.py (generators; module docstrings hold the object models).

## Compiler__initStaticLocals — guard-zero method (Dec 19, replaces the FNFUZZ_FAULT idea)
The 253 first-time arms stay unhit even without interposition because the guard words are ALREADY nonzero when the row runs (library static init / earlier call). Fix: zero them with `gset` before the call, identically in both images. `gld_guards_h7.data` = `Gi<TAB>stock<TAB>head3xx7` for all 253 guards (stock addresses recovered from the `bl 0x1a4020` (___cxa_guard_acquire stub) argument at each site of 115fa0..; names/head addresses from nm of the head3xx7 image in source order; every pair differs by exactly 0x1500 — guards.py, syms.py). `fr_compiler_initstaticlocals_g{0..3}.spec`: 64/64/64/61 gsets (gglobs cap 64). Run row 9151 once per part with `FNFUZZ_DATA=gld_guards_h7.data` and the usual imp/interposed flags (no FAULT needed); union of the four coverage runs should reach all 1522 blocks. If part p is run on head3xx7 only, use column 3 (this file has both). Not run on G5.
