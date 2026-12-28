Head identity regeneration (coordinator ruling Dec 28): head of record for libGLProgrammability = 076704cfcf75f51640eee95f7fe2d8c8
(G5 ~/rung3/us_f7e3be71/glprog/libGLProgrammability.dylib; md5-verified before nm). sbs 17b6fbb0 is the same link output (G byte compare: __DATA identical, same function/data addresses, differ only in install name).
nm/libGLProgrammability.nm now = `nm` of that image (3341 lines); the old file (us_f7ee837fall sbs build) is kept here as libGLProgrammability.nm.old_us_f7ee837fall.
Old vs new nm: 3275 symbols old, 3277 new, 240 same address, 3035 changed address, 0 only-old, 2 only-new.
head_pairing.tsv libGLProgrammability head_addr column (543 rows) ALL differ from the new nm (every row's head address changed); proposed regenerated file: head_pairing_proposed_076704cf.tsv;
NOT applied to head_pairing.tsv yet: the generator then rejects the FAULT-PATH-TESTED row _PPStreamChunkGetStream (fault_path_tested.tsv head_lo 0x9ce0 / head_pc 0x9d28 from the old build; new head address 0x9b80) until its evidence is re-derived.
Rows with changed head addresses by ledger state: VERIFIED-DIFFERENTIAL 118, NOT-ESTABLISHED 240, DEVIATION-TESTED 19, NO-EVIDENCE 137, PROVEN-SEMANTIC 8, RETURN-UNCOMPARED-NO-CONSUMER 18, CONSTANT-FOLDED-UNREACHABLE 2, FAULT-PATH-TESTED 1 (glprog_rows_head_addr_changed.tsv).
Credited glprog runs: all 2066 run-ledger rows carry '-' as head address (solver runs resolve addresses at run time from the image symbol table), so no per-run address mismatch can be shown or refuted from run ledgers.
unaryOpError: old head column 0x20340 -> 0x201d0 in the 076704cf image.
