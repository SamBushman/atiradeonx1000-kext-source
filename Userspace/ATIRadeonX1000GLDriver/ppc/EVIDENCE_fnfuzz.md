
## 22.12 Dec 9 (fork C): #282 RUNINIT classification of the GLDriver changed/caller rows, #241 plain 3000-trial rows

Image gld_49504e9eP (HEAD 49504e9e), `FNFUZZ_STACKFILL=0 STACKFILL2=5a5a5a5a RUNINIT NANCANON`, 60 trials, 102 rows (output ~/rung3/fnf_C/gld_ru.full): 6 functions differ.
- `gld_fillCapsBlock`: deliberate (extension-word ORs 0xffffffff vs stock 0xffb7ffff, GL 2.x backport #8/#9; comment in part_002.c corrected).
- `scDumpPixelProgramPsn` / `psnDumpPixelShader` bullets of this section (trial 6 uninitialised stack; the unsigned-compare change; the stock-vs-copy control rates) are SUPERSEDED by section 22.13: the "fix" below changed the wrong copy of the loops (the Loki copy was already unsigned; the neutral copy is signed in the stock, reverted in 98f34b98) and the stock-vs-copy control of this section used a ledger whose rebuilt column was not the stock address, so its rates are not a control.
- (superseded, see 22.13)
- (superseded, see 22.13)
- #241 plain 3000 trials, 12 paren/fma functions: 1 differs, `arbLexNumber` 3/3000 (trial 572, rebuilt r3=1 vs stock r3=pointer): not classified. The control run (gld_b7714d68) did not run: its ledger was not retargeted ("anchor not found", rc 2).
- `Program__dtor_ecfac`, `Program__dtor_ed124`, `RegAlloc__initRegisterTables` (sra4_all.full, 300 trials each): returned r3 differs (this-pointer-like values) with equal digests; not classified.

## 22.13 Dec 9 (fork C, final): corrected psnDump/scDump analysis, classifications, controls, #64 clamp

Image `gld_c282b` (HEAD 98f34b98); the no-clamp image is `gld_c282c_noclamp` (HEAD f45c9d0b). Evidence: `~/g5logs/final_eval/dec09/C/`, G5 `~/rung3/fnf_C/`.

- **psnDumpPixelShader 0xd183c** has two paths: flag `ps+0xf & 0x10` set = neutral path (signed loops, count at 0x294(r1), guard `cmpwi 0 / ble`); flag clear = Loki path (unsigned, count at 0x270(r1), guard `!= 0`). 67c06981 wrongly made the neutral loops unsigned; 98f34b98 restored signed (stock `cmpw`/`ble`). The Loki loops stay unsigned.
- **Root cause of the remaining psnDump/scDump trials:** an sprintf overflow into the frame count slot whose length depends on the image address (trial 3 `%s` lengths 59/9/63/4 stock vs 59/9/168/4 rebuilt). Stock-vs-stock-copy control (`self_six.tsv`, rebuilt column = stock address) is valid and shows the difference only with the real image. Not a transcription defect; criterion 2 of #282 is NOT literally met (scDump trial 6 still flagged).
- **gld_getTextureFormatInfo:** the control differs on the same trials = harness noise. **gld_updateTextureSamplerState:** the deliberate #16 sRGB TX_FORMAT1 bit (backport, retained). **IrCndGEInt__deleting_dtor:** 0 diffs.
- **arbLexNumber:** "3/3000" came from the old image (before 5a142181); 0/3000 on c282b. The pre-fix control image b7714d68 still differs (arbLexNumber 3, gld_normalizeVec3 2, updateInverseMatrix 9, transformClipPlanes 264 of 3000) so the harness detects these.
- **sra4:** 4-function ledger 1500 trials PASS (0 differ, 2 uninformative); full ledger 1000 trials: Program__dtor_ecfac, Program__dtor_ed124, RegAlloc__initRegisterTables differ in r3 only (digests equal): stale-register returns no stock caller reads.
- **Four functions with no ledger rows** (gld_emitProgramConstantUpdates, gldDrawInternalRect, gld_emitInternalViewportPacket, gld_validateDirtyState): hand-written ctx rows (`hand/four.tsv`), 3000 trials each: rebuilt 0 differ; stock-vs-copy control 0 differ.
- **#64 clamp in ILReader__currentOpcode removed (f45c9d0b).** +0x8e is the low half of the token word fetchToken stores at +0x8c (the IL opcode); stock `currentOpcode` is `lhz r3,0x8e(r3); blr`. The 0xc000 of the Sept repro came from the then-defective image; on the current image without the clamp cgl_probe passes 5/5 and decodeInstruction is 0/200 differ (nc_six.tsv). The specific upstream defect that produced 0xc000 was not isolated.
