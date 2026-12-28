Head identity regeneration (coordinator ruling Dec 28): head of record for libGLProgrammability = 076704cfcf75f51640eee95f7fe2d8c8
(G5 ~/rung3/us_f7e3be71/glprog/libGLProgrammability.dylib; md5-verified before nm). sbs 17b6fbb0 is the same link output (G byte compare: __DATA identical, same function/data addresses, differ only in install name).
nm/libGLProgrammability.nm now = `nm` of that image (3341 lines); the old file (us_f7ee837fall sbs build) is kept here as libGLProgrammability.nm.old_us_f7ee837fall.
Old vs new nm: 3275 symbols old, 3277 new, 240 same address, 3035 changed address, 0 only-old, 2 only-new.
head_pairing.tsv libGLProgrammability head_addr column (543 rows) ALL differ from the new nm (every row's head address changed); proposed regenerated file: head_pairing_proposed_076704cf.tsv;
NOT applied to head_pairing.tsv yet: the generator then rejects the FAULT-PATH-TESTED row _PPStreamChunkGetStream (fault_path_tested.tsv head_lo 0x9ce0 / head_pc 0x9d28 from the old build; new head address 0x9b80) until its evidence is re-derived.
Rows with changed head addresses by ledger state: VERIFIED-DIFFERENTIAL 118, NOT-ESTABLISHED 240, DEVIATION-TESTED 19, NO-EVIDENCE 137, PROVEN-SEMANTIC 8, RETURN-UNCOMPARED-NO-CONSUMER 18, CONSTANT-FOLDED-UNREACHABLE 2, FAULT-PATH-TESTED 1 (glprog_rows_head_addr_changed.tsv).
Credited glprog runs: all 2066 run-ledger rows carry '-' as head address (solver runs resolve addresses at run time from the image symbol table), so no per-run address mismatch can be shown or refuted from run ledgers.
unaryOpError: old head column 0x20340 -> 0x201d0 in the 076704cf image.

## Other corpora (coordinator Dec 28, NOT applied; G audits then apply corpus by corpus)
Head images md5-verified on G5 and nm'd: GLEngine 6a22a35c (gleng_ca8c5050/gleng_link/GLEngine_rebuilt), GLDriver 20782dd9 (gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed),
VA 9765732e (us_858efb14/va), libGL 6b3df3d6 (us_f7ee837fall/libgl, identical md5 in 30+ us_* dirs), GA 82bb0231 (us_09b6c51f/ga). Files: <C>.nm.new_head, static_<C>.proposed.tsv (proof_static rerun, new nm+image).
Repo nm vs new nm (symbols with changed address): GLEngine 7118/7123, GLDriver 3978/7829 (1 only-old, 1 only-new), VA 29/197, libGL 0, GA 0.
Static rerun vs committed static tier: GLEngine addr changed 3375, class changed 15 (all DIFF-LEN->DIFF; ledger states RUC 3, NE 3, NO-EV 3, VD 5, DT 1; no state effect);
GLDriver addr 3935, class 4 (3 DIFF-LEN->DIFF, 1 DIFF->DIFF-LEN; VD 3, NE 1); VA addr 27, class 0; GA addr 0, class 0;
libGL addr 3, class 4: dyld_stub_binding_helper, _restf26, _savef26, _savef28 IDENT->DIFF/DIFF-LEN: all four are PROVEN-STATIC rows; with the 6b3df3d6 image the compiler-helper bodies differ (head _restf26 16B vs stock 36B), so the generator would DEMOTE 4 PROVEN-STATIC -> UNCOVERED (needs state_moves).
The committed libGL static tier appears computed against local image d387cb69 (data/head/libGL.dylib), which is not the head of record 6b3df3d6.
Trial generator runs (each corpus alone, then reverted): GLEngine, GLDriver, VA, GA: no demotion/rejection, headline unchanged (strict 2653 + DT 159 = 2812); libGL: 4 demotions without state_moves entries (above).

## unaryOpError credited (Dec 28)
Run glp_h7_f312_tpc (j312, v6 spec cdde7545, 100 trials, image sbs 17b6fbb0583d1ae108e00a0e9f4421c4): TParseContext::unaryOpError typed i; real DT 0, same-copy 0, rot both-normal 100, own blocks 2/2 (cov_hits); raw outs in runs/glp_h7_f312_tpc/outs.
head_stream_diff.tsv row libGLProgrammability 17b6fbb0 -> 076704cf '*' 0: G byte comparison (sbs 17b6fbb0 vs glprog 076704cf: same build, __DATA identical, __TEXT differs only in Mach-O header/install name, all function and data addresses equal; coordinator ruling Dec 28). Head address now 0x201d0 (nm of 076704cf). The wildcard changes no other row (headline moved only +1 strict).
