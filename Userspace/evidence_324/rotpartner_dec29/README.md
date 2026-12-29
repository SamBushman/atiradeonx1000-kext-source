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
