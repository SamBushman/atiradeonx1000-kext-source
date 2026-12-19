# Callee-unlock specs (Dec 18, fork F) — head354 sbs image (e548fc14)

Goal: stock-side real runs that reach AND NORMALLY RETURN through the stubbed-callee unlock list (H ranking), NO stubbing of the callee.
All commands target head354 (STUBFN raddrs already +0x50-mapped). Emulator results = prediction only; real-run coverage is the only claim.

* `handbuilt_cmds(_head354).tsv` + specs/cu_*.spec: TParseContext::error (a,b), recover, ParseOperand D1 (cu_pod1), string range ctor (cu_strctor),
  ~string (imp row, free interposed, cu_strdtor), __throw_out_of_range (imp row; needs cov11 FNFUZZ_ENDAT=97c19308=bd9d0, malloc 1/2 forced; noreturn throw = terminal event, compare event log+arena digest).
* `emit_rows.tsv`: 140 solver rows (nc_cover credited only runs that RETURNED in the emulator) for ResolveOpenGLType, getActiveAttrib/Uniform (DEVIATION-TESTED: check path vs deviation), string::append, initializeSymbolTable, getPPStreamString, getShaderToProgramString, GetMaxIndex, RenumberOperandIndices, _S_construct. Format = normal_completion_cmds.tsv.
* Not covered (emulator): _InitCPP (needs initialised symbol-table state; the empty-arg spec returns early, all 10 leaders unexecuted — needs a gcall/graph hand-build, open);
  never-executed leaders per function: ResolveOpenGLType 97bba6e0/7cc/7ec; getActiveAttrib 97bb85fc.. (5); getActiveUniform 97bb8490.. (5); append 97c3306c; initializeSymbolTable 42 of 41-leader set incl. entry (rows fault/never return); getPPStreamString 97bb913c; getShaderToProgramString 7; GetMaxIndex 97b82cd8/ce8; RenumberOperandIndices 18; _S_construct all covered.
* 16 SOLVED-NOT-REPLAYED and 49 UNKNOWN solver rows stay UNREACHED-NOT-RUN.
Tooling: nc_cover.py, SC_COVER/ENDAT/SC_MAXINS in selfcheck_specs.py.

## H findings (Dec 18)
* getActiveAttrib/getActiveUniform: head354 body is deviated across ~44/47 instruction positions (only the null-handle early exit matches stock) => rows cannot close as differential evidence; not counted as unlocked callees.
* Ledger rows for the six hand-built callees: proof-ledger 46e9f7db Userspace/proof_inputs/head354_listing/. The throw row's head offset is unverified (ledger 0x15c0, nm 0x1640 head354).

## cov11 (G: md5 a71b6192ffbec0b5149f6ff5952f9fd0, branch fnfuzz-stubfn-cov11 6dd56fab)
throw_endat_cmds_head354.tsv: __throw_out_of_range real row (ENDAT=97c19308=bd9d0) + same-copy control (ENDAT RADDR=SADDR). First real use of ENDAT on __cxa_throw with FNFUZZ_FAULT: unverified.

## TParseContext::error true extent (Dec 19, fork F)
Extent 97b9a7c4..97b9a9b4 (496 B), 28 leaders (leader_sets.py = H's list exactly). Emulator union of cu_error_a (line 0x50000: column 0 -> 97b9a8a8 arm) and cu_error_b (0x50003: column != 0 -> 97b9a890 arm) reaches 24/28. The four unreached leaders 97b9a844, 97b9a85c, 97b9a868, 97b9a874 are the jump-table arms for table entries 1,3,4,5: the dispatch at 97b9a80c..a828 is `addis r2,r31,0; addi r2,r2,0x58; lwz r0,8(r2); add r0,r0,r2; mtctr; bctr` with r31 = the bdnzl-.+4 PIC pc (97b9a7d4) => r2 = 97b9a82c, the load is table[2] = 0x24 => target 97b9a850 ALWAYS (table is in the text segment, read-only; r2 is not data dependent; the value loaded is a constant of the binary). Only entry 2's arm (97b9a850) and the shared tail (97b9a87c) execute; entry 0 (97b9a884) is the post-call block, reached. So 844/85c/868/874 cannot be entered from the function entry by any input (static proof: constant index) - not claimed as dead code of the program, only as unreachable from this entry; they stay UNREACHED-STATIC in the ledger.
Rows: error_true_extent_cmds_head354.tsv (a/b x real/sc/rot, 100 trials, rz).
