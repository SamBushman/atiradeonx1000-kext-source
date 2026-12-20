# EMU-DIFFERENTIAL runner (Fork G, Dec 20) - calibration record (NOT yet credit)
Evidence class: EMU-DIFFERENTIAL (own line; coordinator promotes). `emurun.py` = unicorn PPC32-BE port of the fnfuzz plain-ledger trial semantics (seed/arena/args exact, stock x3 fills + head, digest, same()), images loaded at the NATIVE dyld addresses (stock 0x01d1d000, head 0x02808000; FNFUZZ_RANGES, identical across runs) with every segment (incl. __LINKEDIT) as the in-image normalisation range.
## Calibration vs native h7_bulk0 (243 rows x 100 trials, native LISTDIFFS=2, env LISTCTX FLOATARGS) - `calibration/`
- 24,400 native trial lines; 24,400 emulated: 23,483 comparable, 898 ASU (fault at an address >=0x1000 or the commpage: the native process maps harness/heap/libSystem/dyld there, NOT CREDITED), 19 unsupported (import without a model, NOT CREDITED).
- AT/DT class: 0 disagreements on all 23,483. Emulated DT trials 300 = native DT trials 300.
- Emulated-informative trials (both images st=0): 19,255; native: both st=0 on all 19,255, verdict equal on all.
- Exact per-trial match (status zero-ness, r3, digest): 22,970 / 23,483 (97.8%). The rest:
  - heap-address class 507 trials (malloc-returning rows `_glGetMapdv_Exec`, `_glMapVertexAttrib*`, `_gleCreateVertexArrayObject`, `_glSeparableFilter2D_Comp`...: native r3/arena hold real malloc addresses, e.g. 0x00ef3000; the emulator's allocator differs; equal in both legs).
  - `_gleUpdateLightRGBASums` 3 trials digest only (cause not yet established).
  - 3 trials the emulator faults where native does not (`_glConvolutionFilter2D_Comp` x2 at 0x10 / 0xfffffffb (commpage), `_glMapVertexAttrib2fARB_Comp` instruction-limit): import-data/behaviour model gaps; they can only turn an informative trial into an uninformative one.
- Native arena dumps (9 rows, trial 0, `FNFUZZ_DUMPTRIAL=0`): 8/9 word-for-word identical after normalisation; the 9th differs in one malloc pointer.
- Fixed during calibration: both images mapped in each machine (native holds both), stack fill only 32 KB below the frame and only if STACKFILL is set, mode-1 r3=0, image load addresses/normalisation ranges, paired HI16/LO16/HA16 relocation for non-64K slides, tail of `pre` args.
## Standing classes (never credited)
ASU (address-space dependent fault), unsupported import/instruction, UINIT-DEPENDENT (result changes with stack fill 0/5a5a5a5a/a5a5a5a5 in either image: native-only, e.g. `_glGet{Histogram,Minmax}ParameterfvExec`), heap-address rows (compared by verdict only), FP-estimate rows (fres/frsqrte: QEMU is exact, G5 is an estimate: no credit), AltiVec rows (bindings expose no vector regs).
Not yet done: block-coverage hooks, same-copy/rot legs, libGL/GLDriver/VA/glprog/GA corpora (graph specs, interposer stubs).
