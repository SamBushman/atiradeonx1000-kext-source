# rotpartner_dec29: rot ring for typed-d rows _glTexGeni_Comp / _gleLightExponentPow (fork G, G5 Dec 29 05:38)

Problem: native j537 (97e56be58) had rot both-normal 15 (TexGeni) and 4 (Pow) in a 2-row ledger (rows rotate against each other; both fault on plain args).
Fix: 4-row ring adding behaviour-differing pure-arithmetic leaves (no loads through arg pointers, no calls) that return f1/r3 from plain ints/doubles:
- `_gleHalfFloatToFloat` stock fc084 head 125da0 size 136, typed d (r3 half -> f1 float, 11 blocks)
- `_gleGetFrac` stock e1eb4 head 101030 size 208, typed i (f1 -> r3; need i), 4 blocks
Head addresses checked against symbols of GLEngine head 6a22a35c (j137/GLEngine_rebuilt) and stock copy 02f4a285: 0 mismatches.

Files (md5): ledger_rotring_d3.tsv 3b447d333aae47e0ff39291bdc7a804c, blocks_rotring_d3.tsv 1127d14740afd88177f7c1f98d0b3117 (true-extent leaders from stock image 02f4a285 via mkleaders).
Targets to credit: ids 46100 `_glTexGeni_Comp`, 46102 `_gleLightExponentPow` (credit only those two; 46101/46103 are partners, HalfFloat is NOT-ESTABLISHED and not claimed).
Run: plain (no spec; empty.spec equivalent), typed as ledger, fnfuzz_cov_f1bits or deployed cov per H's typed-d rule, 300 trials, a/b.

Emulator prediction (empty spec, 300 trials, no LOWMEM; prediction only, never credit): rot both-normal TexGeni 65, HalfFloat 80, Pow 58, GetFrac 31 (all >= 20; native 2-row was 15/4); blocks 3/3, 11/11, 6/6, 4/4; real diffs 0 on Pow/HalfFloat/GetFrac; TexGeni shows 6 emulator diffs (UNINIT-DEP, first fault lwz 0x53fc(r3) in stock) -> same class as the earlier LOWMEM over-prediction; native j537 saw 0 real DT, so treat as emulator artefact but check native.
Correction recorded: my LOWMEM emulator flag (rebuilt st=11 on plain args for these two rows) did NOT reproduce natively (j537: 0 DT in 1200 head trials); LOWMEM over-predicts rebuilt faults for these two rows.

## j543 follow-up: `_glTexGeni_Comp` classification and spec (G5 Dec 29 06:03)
j543 (head 6a22a35c, plain args): real DT 2, same DT 4 on trial 173 (args 50039420 500098d0 1fffffff 80000000 4: stock c4ac9f2d / rebuilt 8264e4f7 / stock-copy 72225d1a, a/b identical = deterministic per image) and SIGALRM st=14 vs normal on trial 145 (args all 0).
Cause (static): `_glTexGeni_Comp` -> `_glTexGen_Comp` -> `_gleAddListItem(r3, tbl, 0x18)` treats plain r3 as the GL context (reads ctx+0x53e8 buffer, +0x53fc limit, +0x5400 used, may call realloc 0x108338); plain args give a random/NULL ctx. The 0x18-byte item is written only at +0/+4 unless pname is 0x2500..0x2502, so +8..+0x17 are uninitialised heap residue that differs per image.
Fix: `spec_texgeni_g1.spec` (md5 2ebc8e4a9e1f2aaec63fd84a622b7112) gives arg0 a valid zero-structured ctx (buffer, limit, used, list struct with count 0/cap 0x40|0x80/array ptr) so no realloc and arena-deterministic item bytes; pname/param pick lists cover 0x2500..0x2502 and the uninit path.
Emulator (prediction only): with the spec EMU-CREDITABLE, 600/600 informative, 0 diffs, same DT 0/600, rot both-normal 600, blocks 3/3 (ring ledger, 300 trials).
