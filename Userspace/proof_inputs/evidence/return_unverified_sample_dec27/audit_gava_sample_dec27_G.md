# Audit of H's GA/VA RETURN-UNVERIFIED sample typed-i PASS rows (f895dbd96, j227) and the three r3-only sample rows (fork G, Dec 27)

## GA / VA 9 PASS rows
audit_run3.py (audit_run2 generalised to GA/VA stock images; raw outs from return_unverified_sample_dec27/{ga,va}, covout from G5 ~/rung3/fnf_F/h7/smp_{ga,va}; true-extent blocks from the stock CFG; per-row tables gava_dec27/audit_{ga,va}.txt).
- GA PASS 3: __AddRef, __GetBeamPosition, __Probe. (Fail: GAFactory blocks 5/11 + stock0 18; SwapSurface/UnlockSurface rotboth 3/10; WaitComplete stock0 17.)
- VA PASS 6: _AVACreateRendererDVDExt, ava_delete_image, ava_emit_register_data, ava_queue_display, ava_set_macrovision, ava_wait_for_stamps. (Fail: AVAGetRendererInfo, get_driver_name, get_image_descs rotboth<20; push_reservation_word blocks 11/12 + rotboth 0.)
- All 9 have head DT 0, same-copy DT 0, rot both-normal >= 20, true-extent blocks full: 3 + 6 = 9, matching H. (The GA/VA stock images are `stk/`; head-address check not applicable.)

## r3-only sample rows
- GLEngine `_glWeightdvARB_Exec` (49/100 r3-only): inclusive (tail-in only from SLOT-ONLY `_glWeightdvARB_CompExec`; `_glArrayElement_Exec` overwrites) — see audit_rr2_dec27.md.
- libGLProgrammability `__ZN16TIntermAggregateD1Ev`: SLOT-ONLY (vtable only) -> inclusive. (r3 differs by 0xc = D1/D0 leftover pointers; no reader.)
- GLDriver `extvsBuildProgramSymbolEntries` 0x3b620 (1 r3-only trial): callers `gld_uploadProgramStateConstants`+0x5c and `gld_emitProgramConstantUpdates`+0x64. The latter overwrites r3. In the former r3 is not read on any path (full CFG, maxn 3000: only `overwritten`/`tail-jump`); the tail-jump `b`s are shared-epilogue islands inside the same function (0x3c2a0/2b0/2d0, no external call). Its only caller `gld_updateProgramConstantsForDirtyBits` overwrites r3. -> inclusive RETURN-UNCOMPARED candidate.
