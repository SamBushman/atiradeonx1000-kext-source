# gld59 (Dec 18, fork G) - 50 position-paired GLDriver functions, stock md5 5d63b5e3 vs head bb5744bd
Ledgers gld59_{head,same,rot}.tsv (anchor _gldAllocVertexBuffer 1b1e0/1b810, args pnnn, return i, 100 trials), script Tools/userspace/gld59_run.sh, G5 out ~/rung3/gld59/out/.
Head run: 6 differ, 21 uninformative, 0 stock-nondeterministic.
- buildSelectWordOfZeroLanes, clearSetLanes, LaneInfo ctor_10e7b8/10e814: digest equal, only r3 differs (void functions; stock r3 = arg0, head r3 = arg0+4 where it advances the pointer itself). Call sites checked (f370c x4, f3764 x2, 10e814 x2) ignore r3. NOT closed: all call sites + vtable users must be checked.
- Lane__isValid: MISPAIR (stock 16 bytes vs head piece 512). Same 4 instructions exist in head at 0x104374 (re-pair).
- lanesToRgbMask: MISPAIR (stock 56 vs 8304; head 1acc44 is FudoPs__ctor_191efc); pattern not found in head -> UNDETERMINED (no head piece).
Size-ratio audit of the 50 pairs (head/stock outside 0.7..1.5): LoopInfo__convertToHardwareLoop 224->908 (suspect), LoopHeader__verify, laneBytes__mapTwoThreeToOne, laneBytes__commonSelect, LoopIndexedSet__ctor_126de4 (1.5-1.7: PIC vs absolute code can explain), and 12 dtor/deleting-dtor pairs at 0.38-0.62 (absolute code is smaller than PIC; plausible but unverified).

## Pair check (Tools/userspace/gld59_pair_check.py -> pair_check.tsv, stock/head otool -tV)
Fingerprint per pair (rlwinm/rlwimi (sh,mb,me) multiset, immediates, cond-branch / bl / memory / fp counts, size ratio). Tiers: A-MATCH 20 (all equal, ratio .4-1.7), B-STRUCT 26 (rlwinm, cond-branch and bl counts equal, immediates/memory counts differ: head -O0-style zero-init of locals, PIC vs absolute), C-FAIL 4 = Lane__isValid, LoopInfo__convertToHardwareLoop (224 -> 908 bytes, bl 6/25), LoopInfo__init (rlwinm multisets differ), lanesToRgbMask. The 4 C rows are NOT counted as matched: UNDETERMINED (Lane__isValid has an exact 4-instruction twin in head at 0x104374 to be re-run). B rows: matched on position + structure, not instruction identity.

## r3-of-void (measured, trial 0 of the head run)
- LaneBytes__buildSelectWordOfZeroLanes f370c: args r3=50015f48; stock returns r3=50015f48 (arg0), head returns 50015f4c (arg0+4: head advances r3 as the byte pointer, stock a copy r2). Digests equal.
- laneBytes__clearSetLanes f3764: args r3=5001dd7c; stock returns 5001dd7c (arg0), head 5001dd80 (arg0+4). Digests equal.
- LaneInfo__ctor_10e7b8: args r3=5001dba0; stock returns 0, head returns 5001dbb0 (arg0+0x10). 3/100 trials differ (the rest equal r3). Digests equal.
- LaneInfo__ctor_10e814: args r3=500147a0; stock returns 0, head returns 500147b0 (arg0+0x10). 6/100 trials differ.
Users in the stock (all bl sites scanned with an r3 liveness walk, Tools: inline script in this session): f370c 4 sites, f3764 2 sites, 10e814 2 sites: r3 is redefined before any read at 7 of 8; the 8th (0x111c28) uses r29 afterwards (the pointer is kept in r29) and does not read r3 within the 8 instructions up to the next branch. No __DATA word equals any of the four addresses (no vtable slot), and a PIC address-materialisation scan (bcl/mflr + addis/addi) finds none. 10e7b8 has NO user at all by these three methods (no direct caller): so no return-value consumer exists; dead-code is not asserted (unscanned indirect forms remain).
