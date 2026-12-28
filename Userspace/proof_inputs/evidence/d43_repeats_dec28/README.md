# D43 same-spec repeat of j413 cf00 (j416, h7_f416_cf00rep), G5 Dec 28 13:08
Same spec 32f163c8, ledger b32a0227, image 6a22a35c, FLOATARGS=1, ARENA 256, 100 trials, partner next. DONE, rc 0/0/0, md5 stable x2, local==G5.
Per (row, trial id, mode) comparison of stock st / r3 / digest / args between h7_f413_cf00 and h7_f416_cf00rep head legs (cf00_vs_j416_head.txt): 0 differences on all 24 rows, every common trial. Rot leg (cf00_vs_j416_rot.txt): stock st/r3/dg 0 differences; args differ on 94 FogExp rot trials only (rot offsets, not the stock call), stock results identical.
Repeat gates: VectorNormalizeNO PASS (stock-normal 200, rot both-normal 200, blocks 5/5), FogExp PASS (200, 94, 4/4), real DT 0, same DT 0.
Result: no D43 stock difference for _gleVectorNormalizeNO and _gleFogExp; their credit stands. (The 8 Eye rows are RUC; the identical stock results are noted only.)

## _glProgramLocalParameter4dARB_Comp, j412 vs j415 (same spec ea8c5ad4, ledger rows, image 6a22a35c, ARENA 256; CORRECTED Dec 28)
Earlier text said "6 of 200 differ" with a mixed list: WRONG. The cmp tool's "r3 diff 6" and "dg diff 6" counts overlap (trial 137 is in both). Exact table in local4d_j412_vs_j415_trials.tsv: 200 common (trial,mode) lines, stock STATUS identical on all 200, 11 lines differ in stock r3 and/or digest:
- digest-only (5): trials 63, 87, 103, 113, 123 (mode 0), stock st 11 (SIGSEGV) both runs.
- r3-differs only (5): trials 17, 18, 28, 132, 142 (stock r3 01b01074 vs 01b01084, digest equal).
- r3 and digest (1): trial 137.
So stock r3 differs on 6 and stock digest on 6 (union 11). This is the D43 stock-side instability: Local4d is NOT-ESTABLISHED (stock side not reproducible same spec). j415 typed-i itself shows r3 DT 0 (rebuilt==stock within each run).
Ledger state: the row had been RUC; RUC requires a passed numeric credit plus a known r3 DT, which Local4d lacks (r3 DT 0), so it is moved RETURN-UNCOMPARED-NO-CONSUMER -> NOT-ESTABLISHED (state_moves.tsv). Same-spec evidence for _glIndexd_Exec in the same runs: 0 stock differences on all 400 lines.

## j414 (h7_f414_fix9rep), same-spec repeat of j412 (G5 13:40; DONE, rc 0/0/0, md5 stable x2, local==G5)
j412 vs j414 head leg, per (trial id, mode), stock st/r3/digest/args: _glIndexd_Exec 0 differences on 400 common lines (also 0 vs j415): D43 clean, credit stands (PASS again: stock-normal 170, rot both-normal 163, blocks 2/2, typed d). _glAccum_CompExec, Color3d, MapVertexAttrib1fARB, RasterPos2d/3d: 0 differences (they remain RUC by the r3-DT ruling). _glProgramLocalParameter4dARB_Comp: stock r3 differs in 6 and digest in 6 of 200 vs j412 (see j412_vs_j414_head.txt; same pattern as j412 vs j415): stays NOT-ESTABLISHED.
Addendum: j414 vs j415 Local4d: 0 differences on 200 common lines. So j412 is the odd run out for Local4d (j414 == j415 != j412). Still a stock difference between same-spec runs, so under the D43 rule the row stays NOT-ESTABLISHED; the pattern (a first-run/arena-state effect in j412) is for G's audit.

## j418 (h7_f418_cfc01rep), same-spec repeat of j417 cfc01 (G5 13:44; DONE, rc 0/0/0, md5 stable x2, local==G5)
Same spec 19e67faf, ledger 1fccec8a, image 6a22a35c, ARENA 256, 200 trials. Per (trial id, mode) stock st/r3/digest/args, j417 vs j418, head leg (cfc01_j417_vs_j418_head.txt) and rot leg (..._rot.txt): 0 differences on all 15 rows and every common trial. All 15 PASS again (same gates). D43 clean: the 15 cfc01 credits stand.

## j420 (h7_f420_cfc02rep) same-spec repeat of j417 cfc02, and j423 (h7_f423_cf4drep) same-spec repeat of j419 cf4d (G5 14:08; both DONE, rc 0/0/0, md5 stable x2, local==G5)
Per (row, trial id, mode) stock st/r3/digest/args, first run vs repeat, head leg and rot leg (cfc02_j417_vs_j420_*.txt, cf4d_j419_vs_j423_*.txt): 0 differences in stock st/r3/digest/args on every common trial of the head leg of all 19 cfc02 rows (rot leg: st/r3/digest identical) (200 each, incl. NO1110w) and all 11 cf4d rows (200 each). D43 clean: the 18 typed-i cfc02 credits and the 10 typed-v cf4d credits stand.

## j425 (h7_f425_cf3ei, typed-i) and its same-spec repeat (h7_f425_cf3eirep); also vs j419 cf3e (typed v) (G5 14:11; DONE, rc 0/0/0, md5 stable x2, local==G5)
Per (row, trial id, mode) stock st/r3/digest/args: j425 vs repeat (cf3ei_j425_vs_rep_head.txt) and j419 cf3e vs j425 (cf3e_j419_vs_j425_head.txt): 0 differences on all 4 Map1*Load rows, 200 trials; rot leg j425 vs repeat 0 differences. Typed i: r3 compared, rebuilt==stock 200/200 (r3 = incoming arg0 pass-through per G whole-function check).

CORRECTION (G audit): in the cf4d rot leg (cf4d_j419_vs_j423_rot.txt) args differ on 200 trials for the five _gleInsertPixel_*_Int rows: the differing value is arg 3, a stack address (bfffcca0 vs bfffcc80), not data; st, r3 and digest are identical. The earlier wording "0 differences on every common trial" applies to st/r3/digest and, for the head leg, to args; the credits stand.

## j424 (h7_f424_abgr + h7_f424_abgrrep, ledger_abgr 99e36a49, spec 3f2f2082; G5 14:15; DONE, rc 0/0/0, md5 stable x2, local==G5)
ABGR_EXT_Int and ByteFilter2: stock st/r3/digest/args identical on all 200 trials between run and same-spec repeat (head leg); ByteFilter2 also identical vs j419 cf4d. See abgr_j424_vs_rep_{head,rot}.txt (rot-leg arg3 stack-address differences, as above, are not data).

## j428 (h7_f428_mp08 / mp07 and same-spec repeats h7_f428_mp08rep / mp07rep; G5 14:38; all DONE, rc 0/0/0, md5 stable x2, local==G5)
Head leg stock st/r3/digest/args, run vs repeat: 0 differences on all rows of both ledgers (200 trials). Rot leg: st/r3/digest identical; args differ on 200 trials for the rot-leg rows whose partner arg carries a stack address (as in cf4d). Credits and non-credits: see the two j428 push messages.
