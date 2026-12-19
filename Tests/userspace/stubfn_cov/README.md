# fnfuzz_stubfn_cov10 / cov11 (fork G)
Build (G5 Tiger): `PATH=$HOME/rung3/ld64bin:$PATH gcc-7 -std=gnu99 -O1 -w fnfuzz_stubfn_cov11.c -o fnfuzz_stubfn_cov11 -ldl` where `$HOME/rung3/ld64bin/ld` is a symlink to /usr/bin/ld64 (the default ld links but dyld then rejects the binary: "unknown external relocation type").
cov11 = cov10 + `FNFUZZ_ENDAT=SADDR=RADDR[,...]` (hex; stock address / rebuilt offset in ledger space, as in FNFUZZ_STUBFN). When the function at that address is entered (both images): the call is recorded as the pseudo import `__ENDAT` (r3..r10, same hashing as an interposed call), then the trial ends as a normal return (report(0,0,0,0), r3=0) and the body never runs. Function must be >= 16 bytes.
Binary md5 (Dec 18): a71b6192ffbec0b5149f6ff5952f9fd0 (~/rung3/g181_g1/fnfuzz_stubfn_cov11).
Sanity (glp354 imp ledger): ENDAT unset, cov10 vs cov11, 200 trials: 207 of 209 result lines identical, the two others differ only in the returned libc heap pointer of TPoolAllocator::allocate (0x30 apart, equal in stock and rebuilt within each run: heap base depends on the binary). ENDAT=97ba0294=27bc0 on allocate, 40 trials: real 0 differ (live 40/40, 1 recorded call each), stock-copy (97ba0294=97ba0294) 0 differ, rot (wrong head offset) 1 differ.

cov12 (Dec 18): adds FNFUZZ_ENDATMASK=rK[,rK..] (leave registers out of the ENDAT event hash; raw r3..r10 printed to stderr per ENDAT call). Binary md5 44a34ff21c0ba394a122f38912eee764. Test: allocate, 10 trials, 0 differ, 30 ENDAT lines.

cov13 (Dec 18): `arg N cell @CELL [DELTA]` = value a gcall stored. md5 f77e03c2f2ab2a388840fd51c37686da.
cov14 (Dec 19): `fnaddr OFF NAME [DELTA]` graph field = address of ledger row NAME in the image under test. md5 a64a8160014b5fc0191d7a46469506c2. Neither was run on a spec by me; first uses are F's.

## cov15 / cov16 (Dec 19)
- cov15 = cov14 + `FNFUZZ_COVBLOCKS_SIDE=R`: block addresses are REBUILT image offsets (ledger column 4) and the one-shot traps are patched into the rebuilt image, in the rebuilt child only. Tested 20 trials on row 148 (7 blocks, 40 records each). md5 of the G5 binary 5d5bb54387257538bca8d7b150df9b51.
- cov16 = cov15 + `FNFUZZ_ENDON=name[,..]` (end the trial when the named import stub is called) + `FNFUZZ_LAND=SSITE:RSITE:SPAD:RPAD[:SEL]` (forced landing at a call site: one-shot trap on the call instruction, then r3 = exception node, r4 = SEL, PC = pad). md5 161a86b02000bf740e41578dcd524995. Landing is not yet validated on a real graph-spec run.
- Build: `PATH=$HOME/rung3/ld64bin:/usr/local/bin:$PATH gcc-7 -std=gnu99 -O1 -w X.c -o X -ldl`.
