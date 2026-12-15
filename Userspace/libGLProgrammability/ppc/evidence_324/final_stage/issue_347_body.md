## Symptoms

`psnDumpPixelShader` (stock 0xd183c, rebuilt 0xde1a0 in the f7ee837f GLDriver image) behaves differently from stock on the same input in the fnfuzz `gld_rz` ledger (rows on head AND twin, 12-trial rows):

```
DIFF psnDumpPixelShader  d183c (pnppnppp->v, 12 trials: 1 differ, 11 agree) trial 3 mode 0:
  stock st=10 ... dg=de4c2a8f | rebuilt st=0 ... dg=de4c2a8f | args 50012144 0 500162a8 5004f504 0
DIFF scDumpPixelProgramPsn  d4e08 (ppiiiiii->v, ...) trial 6 mode 0:
  REBUILT READS UNINITIALISED STACK (result changes with the stack fill word): st 0/10 ... (head)
  stock st=0 | rebuilt st=10 (twin)
```

Isolated runs (G5 16:2x, fnfuzz_F344, `FNFUZZ_ONE=S|R:<trial>` under gdb-696, ledger `gldF/gld_rz.h.tsv`, images stock vs `gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed`):

```
psnDumpPixelShader trial 3, stack fill 0 / 5a5a5a5a / ffffffff / 12345678 / a5a5a5a5:
  stock   : EXC_BAD_ACCESS at 0x50080008 (arena end) in every fill
  rebuilt : exits normally in every fill
scDumpPixelProgramPsn trial 6:
  stock   : exits normally in every fill
  rebuilt : fill 0 / ffffffff: normal; fill 5a5a5a5a / 12345678 / a5a5a5a5: EXC_BAD_ACCESS at 0x50080004, pc 0x2a02660 = psnDumpPixelShader+9408 `lbz r0,28(r27)`
```

## Exact input and record counts (reproducer)

- Ledger `gldF/gld_rz.h.tsv` (GLDriver plain ledger retargeted to `gld_f7ee837f`), harness `fnfuzz_F344`, stock vs rebuilt `ATIRadeonX1000GLDriver_renamed`. One trial in-process: `FNFUZZ_ONE=S:3` (stock) / `FNFUZZ_ONE=R:3` (rebuilt) for `psnDumpPixelShader`, `FNFUZZ_ONE=S:6` / `R:6` for `scDumpPixelProgramPsn`; `FNFUZZ_STACKFILL` = 0, 5a5a5a5a, ffffffff, 12345678, a5a5a5a5.
- psnDumpPixelShader trial 3 args: `50012144 0 500162a8 5004f504 0` (arena 0x50000000-0x50080000). Stock walks 6254 records of stride 0x48 and faults at 0x50080008 (arena end) in every fill; rebuilt stops after 1874 records (r27 = 0x50033054) and exits normally in every fill; the first 1874 iterations are identical (same r27, same psnReportError/printf/memcpy sequence).
- scDumpPixelProgramPsn trial 6: stock exits normally in every fill; rebuilt faults at 0x50080004 (pc psnDumpPixelShader+9408, `lbz r0,28(r27)`) in fills 5a5a5a5a / 12345678 / a5a5a5a5 and exits normally in fills 0 / ffffffff.
- Status: **candidate defect, root cause not established**. Proven: the static difference below and the record-count divergence; NOT proven: that the static difference is the cause of the divergence at record 1875, or that a live caller can reach the input (the record count / record pointer come from the caller; no live caller bound has been shown).

## Static difference found (stock vs rebuilt disassembly)

- compares: stock `cmpwi r0,0; ble+` (count <= 0 skips) and signed `cmpw` loop tests; rebuilt `cmpwi r0,0; beq` and unsigned `cmplw` at 0xde704 / 0xde754 / 0xdfc90 (signed vs unsigned).
- continuation: stock continues after the error report only if `[r29]==1` (`cmpwi r0,1; bne -> exit`); rebuilt after `bl psnReportError` (0xde748) has no `[r29]==1` check (`beq`-style / `cmplw` exit test only).

## Data collected from prior investigation

- Both faults are the record-walk loop `lbz r0,0x1c(r27)` (r27 = record pointer, stride 0x48) running off the end of the 512 KB arena. For trial 3 stock walks 6254 records and faults; the rebuilt loop stops after record 1874 (r27=0x50033054); the first 1874 iterations are identical (same r27 sequence), the same record words and the same psnReportError / printf / memcpy call sequence in the first 900 stepped instructions of record 1874.
- Loop control differs between stock and rebuilt in the disassembly:
  - stock: `lwz r0,0x294(r1); cmpwi cr7,r0,0; ble+ ...` (record count <= 0 skips), loop continue `cmpw cr7,r17,r0; ble 0xd19d8` and top test `cmpw cr7,r0,r17; blt 0xd3908` (all SIGNED); after the error report stock continues only if `[r29]==1` (`cmpwi cr7,r0,1; bne -> exit`).
  - rebuilt: `lwz r0,0x270(r1); cmpwi cr7,r0,0; beq ...` (== 0 only), loop tests `cmplw cr7,r7,r0 / bgt` at 0xde704 and 0xde754 and `cmplw cr7,r9,r28` at 0xdfc90 (UNSIGNED), and after `bl psnReportError` (0xde748) the rebuilt falls into a `cmplw`-based exit test with no `[r29]==1` check.
- Commit 67c06981 says the record count guard/loop compares were made "match the stock (cmpwi !=0, unsigned cmplw)"; the stock disassembly above shows signed `cmpwi/ble+` and `cmpw` here.
- Related: #282 (rebuilt decompiler-split frame objects read adjacent locals / uninitialised stack), #319 (psnReportError call sites in this function, closed). Not a duplicate: this is the loop control and stack-dependent exit in psnDumpPixelShader.
- Evidence files: `Userspace/libGLProgrammability/ppc/evidence_324/final_stage/gldptr_classes/` and `relaunch_out/rowdiag_gld_rz_h.txt` (G5 `~/rung3/g181/`), `step_S:3.txt` / `step_R:3.txt`.

## Success criteria

- `psnDumpPixelShader` and `scDumpPixelProgramPsn` rows in `gld_rz` (head and twin) show 0 differ with fnfuzz at the default fill and at fills 0 / 5a5a5a5a / ffffffff / 12345678 / a5a5a5a5 on trial 3 / trial 6 (stock and rebuilt both either fault or complete, identically), with the loop compares and the post-error continuation matching the stock disassembly (signed compares, `<= 0` skip, `[r29]==1` check).
- No guard that stock lacks (see the project's fix methodology): the fix is to transcribe the stock control flow.

## Prior progress

None on the fix. This issue was found while classifying the Stage 4 `gld_rz` DIFF rows for #324; the root cause is NOT yet isolated. What is proven: stock and rebuilt diverge after record 1874 on trial 3 in the loop control, the scDumpPixelProgramPsn trial 6 result depends on the stack fill word in the rebuilt image only, and the stock disassembly uses signed compares where the rebuilt uses unsigned. Reachability for real callers is not established (real record counts are small and positive, where signed and unsigned agree; the stack-fill dependence is the part that needs checking against #282).
