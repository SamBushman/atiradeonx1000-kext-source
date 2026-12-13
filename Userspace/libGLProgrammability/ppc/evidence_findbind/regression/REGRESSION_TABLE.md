# #336 regression: old rebuilt (k325) vs v4 (72825302), both against stock; rows touching Binding*/TGenericLinker/_Sh*/fold/addConstStruct/yy_*/_glpUniform*
fnfuzz F22, 300 trials/row, FNFUZZ_ALARM_US=1500000, sliced in chunks of 8 rows (regchunk.sh, one output file per chunk, 20 min cap, kill by PID). Raw outputs: regc/.

Code change k325 -> v4 (image_function_diff_k325_vs_v4.txt): 5 functions differ = BindingTable__FindClientUniformBindingLocationByName (the change) + fold, addConstStruct, yy_load_buffer_state, yy_get_previous_state (PIC displacement shifts only). Every other row is byte-for-byte the same code in both images, so the table is a check that the run behaves identically, not a test of changed code.

| ledger | rows | informative, 0 differ | rows listed below (DIFF / UNINF / ND) | status changes old -> v4 |
|---|---|---|---|---|
| rz | 26 | 25 | 1 UNINF: yy_load_buffer_state (every trial ends in a signal in both images) | none |
| ctx | 64 | 31 | 33: 6 DIFF, 1+26 UNINF (addConstStruct, 26 _Sh*) | none (see Binding__GetString) |
| imp | 50 | 39 | 11: 5 DIFF, 5 UNINF, 1 ND | none |

DIFF rows (same in old and v4; all are the random-arena out-of-domain class: stock st=0/-1, rebuilt st=10/11/14 on garbage tables or ctx):
* ctx: FindAttribBindingLocationByName 38/300, FindClientUniformBindingLocationByName 5/300, BindingTable__GetString 1/300, Binding__GetString 58 (old) / 56 (v4) in the sliced run, TGenericLinker__getActiveAttrib 41, getActiveUniform 33.
* imp: FindAttrib 27, FindClientUniform 9, Binding__GetString 40, TGenericLinker__GetBindingTableString 1, getActiveAttrib 38, getActiveUniform 25. ND: Binding__CatName trial 84 (stock disagreed with itself, identical in both).
* Binding__GetString 58 vs 56: unchanged code; three reruns on each image later gave 60/60 old and 60/60 v4 each time (count moves with load/watchdog, not with the image).

UNINFORMATIVE rows (every one of 300 trials ends in the same signal in both images: 0 differ here is NOT evidence of equal behaviour): ctx addConstStruct and 26 _Sh* functions (_ShAttributeBindingRequest ... _ShLink); imp CreateFromStreamWithSymbolTableUpdate, TGenericLinker__reset, _ShCompile, _ShDestruct; rz yy_load_buffer_state. These functions have no in-domain spec; their code is identical in k325 and v4 (image diff), so this change cannot have altered them; their coverage of the touched set is only through the identical code.
Touched functions with in-domain specs: FindClientUniformBindingLocationByName (glp_findbind_utab_spec etc., gates in g336_v4*.log), FindAttribBindingLocationByName (#338: glp_findbind_spec, glp_findattrib_hit_m/n).

Spinner (ctx row TGenericLinker__GetRemapTableString, also reached through GetFullTableString): strlen over an unterminated random-ctx string. 24/300 trials end in the watchdog (status 14) with the same status and digest in both images (trialstat.sh, remap_trials.txt): trials 15 16 17 26 44 47 69 81 94 103 126 136 171 181 198 201 218 237 238 239 276 284 285 296. Out-of-domain in both, not a defect.
Extra rows (regx: __Z... mangled names: operator==, Binding/BindingTable ctors and dtors, TGenericLinker C4) and Binding__operator_ (operator=) run in the earlier reg336/regx pass: x_*.txt, 0 differ old and v4.
