# Mechanism 2: path-directed specs for unreached blocks (fork F, Dec 19)
gen_m2.py derives one spec per CFG path from the stock disassembly (capstone) of each function; rows `m2_cmds_f360.tsv` (15 rows, solver_run.sh rz, 100 trials; same template as solver_regen_v5 rows - H adapts the runner/tag for head355b/f360).
- _PPParserGetCharacter (stock 97b7d3f8): 6 specs; text via `str` (`\n` = newline per fnfuzz GF_STR), len/pos/line `set`. Emulator coverage (stock image): g2_nlend and g4_nl2 hit 97b7d454 (store ' ' when the newline is the last char); g3_nlmid/g4/g5 hit 97b7d45c (sawNewline loop) and 97b7d46c..478 (pos-1 fixup); g0 = ret 1 (97b7d408..480); g1 = plain char. All 14 blocks of the function covered.
- _PPStreamChunkGetStream (97b823f4): 9 specs over the switch (kinds 0,5 -> 824c0; 8 idx 0/1/2 -> 82464/82488/824a8; 10 idx 0/1 -> 8249c/824a8; kind 1 and 12 -> default 824cc). Emulator: every block hit. c2_k1 and c3_k12 reach 97b824cc and then read address 0/4 (the corpus' `*(uint*)0x0` = a null dereference on stock): the emulator faults there; the real run is a CRASH test - both images must crash identically (harness catchframe), NOT declared unreachable. UNKNOWN on G5 until run: the crash agreement.
- fi01's 6 unreached leaders: already specified (gld_fi_dec19/README.md, forced-arm gset specs for 46f24/46fa8/48908 and malloc/realloc-fault specs for 4818c/482b4, rows in fi_cmds_{f358,rot,sc}.tsv); real runs by H are the only pending step.
Emulator: selfcheck_specs.py now decodes `\n`/`\r` in `str` fields like the harness.

## H's mech2_targets_dec19.tsv (Dec 19, gen_m2b.py)
9 specs / 18 rows (real + sc, H attaches rot partners): m2b_cmds_f360.tsv, fr_m2b_*.spec, m2b_f360.data / m2b_head355.data (`USETK` = `_use_thread_key`: stock a7b7c078, head ebe9c; for the gset row).
- TInfoSinkBase::append(std::string const&) 97b8cb14: append_f2 (this+4 flags 2) and append_f6 (flags 6, large-capacity rep). Emulator: HIT.
- TIntermSymbol__traverse 97b97d4c: tsym_cb (traverser+0 = fnq callback). Emulator: HIT.
- BindingTable__NextAttribRequestBinding 97bb0a00 / NextUniformBinding 97bb172c: arg1 null (binding NULL) returns this+4 / this+0x14. Emulator (null replaced by pick 0): see below.
- ___cxa_get_globals_fast 97c1a0f0: `gset USETK 0` (the `_use_thread_key` data word forced to 0 in both images): REAL RUN ONLY (the emulator cannot model gset).
- _IsParamSampler 97c06630/97c06638/97c06648: isparam_sampler (kind-0 chunk, index 3, kind field 1, bit31: returns 1; HIT all three), isparam_notsampler (kind field 2: 6630/6638), isparam_nochunk (NULL chunk -> the +0xc load of address 0 faults on both images: a crash-agreement row; HIT 97c06638 then fault). ChunkAtIndex (a bind-stub'd in-image function) runs natively in imp rows.
Rows use solver_run_f360.sh (H's driver); FNFUZZ_DATA only on the gset row.
