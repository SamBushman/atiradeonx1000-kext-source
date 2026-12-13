# #324 forced-r3 ledgers, fnfuzz_F13 (original layout), baseline 54110ae8 / v15 b1736b1c / v17 28da98c9 / v18 514feb7f

Format: functions/trials, differ, uninformative, ndtrials (NDSUM functions). Summaries: `F13/<ver>_<ledger>.summary.txt`.

| ledger | baseline | v15 | v17 | v18 |
|---|---|---|---|---|
| plain | 473/5676, 4, 157, 1 (`ZNSs6assignEmc`) | 3, 157, 2 (`_pow_10`) | 2, 157, 1 (`ZNSsC4EmcRKSaIcE`) | 2, 157, 0 |
| rz | 556/6672, 16, 117, 0 | 9, 117, 0 | 9, 117, 0 | 7, 117, 0 |
| ctx | 320/3840, 10, 153, 0 | 10, 154, 0 | 12, 154, 7 (`_PPParserCreate` 5, `_PPParserScopeCreate` 2) | 11, 154, 4 (`_PPParserScopeCreate` 3, `BindingTable::BindingTable(unsigned)` 1) |
| imp | 337/4056, 8, 149, 0 | 10, 149, 0 | 10, 149, 0 | 8, 149, 0 |

## Name-set changes between consecutive versions (DIFF rows)
- plain: base->v15 removed `_PPCRuntimeCompilerBuildTransferSwizzle`, `_clearFuncInfoList`; added `_pow_10` (artefact). v15->v17 removed `_pow_10`. v17->v18 removed `swap`; added `_pow_10` (artefact). 
- rz: base->v15 removed 8 (`BuildTransferSwizzle`, `SwizzleRegisterAV`, `VariableMaskFromSwizzle`, `TrimNameToBase`, `AddSingleUniformReference`, `PopDirectIndex`, `checkAllocList`, `_clearFuncInfoList`), added `basic_string(const char*,const char*,alloc)` (`C4IPKcEET_S7_RKS2_`). v15->v17 removed that, added `_pow_10` (artefact). v17->v18 removed `swap`, `_pow_10`.
- ctx: base=v15 (10 names, no change). v17 added `_PPParserCreate`, `_PPParserScopeCreate` (both 0.3 s watchdog, see below). v18 removed `_PPParserScopeCreate` (random: watchdog), kept `_PPParserCreate`.
- imp: base 8; v15/v17 +`std::string::resize(unsigned long,char)` +`std::string::replace(ulong,ulong,const char*,ulong)`; v18 removes both (they are the two rows v15/v17 have that v18 lacks: the v17 wrapped-call regression fixed in v18).

## NDSUM rows (every one)
All are status 14 (0.3 s watchdog) in one of the two stock runs; the completed side of the trial and the rebuilt run agree in r3 and digest, except where the alarm cut off the other run (then its digest is a partial one):
- baseline plain `ZNSs6assignEmc` (n=64 MiB): see reconcile doc (long-alarm 0 differ).
- v15 plain `_pow_10` trials 2 and 10 (stock run2 st=14; r3/dg equal on the completed side). Rerun on the v15 image, load 2-3.5: 0 differ, 0 ndtrials at 0.3 s and 5 s.
- v17 plain `ZNSsC4EmcRKSaIcE` trial 4 (n = 0x8000000, 128 MiB): stock run1 st=0 dg=df69075b, run2 st=14 dg=84e373ad (cut-off partial digest), rebuilt st=14 dg=84e373ad (= the cut-off run's). Rerun on the v17 image at 0.3 s and 5 s: 0 differ, 0 ndtrials.
- v17 ctx `_PPParserCreate` (5 trials) and `_PPParserScopeCreate` (2): every trial has st=14 on one stock run and the other side equal in r3 (02801600 / 02300330) and dg. Rerun of all 22 `_PPParser*` rows on the v17 image at load 1.3-2.9, 0.3 s and 5 s: 0 differ, 0 ndtrials.
- v18 ctx `_PPParserScopeCreate`, `BindingTable::BindingTable(unsigned)`: classified in the reconcile doc (5 s alarm 0).
Conclusion: the ND/DIFF rows named above are alarm artefacts at load 4-8 (they vanish at load 1-3.5 even at the default alarm); no PASSed row hides a real difference that is not already a baseline row.
