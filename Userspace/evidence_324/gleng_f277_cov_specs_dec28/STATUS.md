# j277 coverage-only rows: status (G, Dec 28; emulator predictions, NOT credits; native run needed)
Spec = ovNN.spec built by `python3 build_overlay.py baseline_famF27.spec rows ovNN.spec` (latest ov12.spec); check with `./sd.sh SPEC ROWREGEX OUT TRIALS` (xf277 ledger + H blocks).
- Emulator predicts ALL blocks hit: _glConvolutionParameterfv_Exec, _glConvolutionParameteriv_Exec, _glCombinerParameterfvNV_Exec, _glCombinerParameterivNV_Exec, _glDrawRangeElements_Exec, _glDrawRangeElements_CVA_Exec (H's j347 uses ov7 for nine rows).
- Improved but emulator-limited (unsupported import / object graphs not modelled): BeginQuery 10->37/56, BufferSubData 18->28/49, CopyConvolutionFilter1D 19->40/58 and 2D 22->41/61 (UNSUPPORTED _glgConvertType), CopyTexImage2D 11->34/110, CopyTexSubImage2D 13->35/91, CopyColorSubTable 12->46/71, ColorTable_ListExec 3->21/35, CreateShaderObjectARB (UNSUPPORTED import; shaderType picks reach 86e7c/86ea0).
- Attempted, no gain (kept in rows_attempted_nogain/): ArrayElement_ListExec (record layout wrong: 46/54 baseline -> 23/54), Bitmap_ListExec, ColorSubTable_ListExec.
- ColorSubTable_Exec attempted: no gain (8/37, UNSUPPORTED import; spec in rows_attempted_nogain/).
- Not started: CopyPixels_ListExec, DrawArraysOrElements_ListExec, DrawPixels_ListExec, DeleteLists (spec exists in ../gleng_4rows_specs_dec28).
