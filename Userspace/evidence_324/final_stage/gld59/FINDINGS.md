# gld59 (Dec 18, fork G) - 50 position-paired GLDriver functions, stock md5 5d63b5e3 vs head bb5744bd
Ledgers gld59_{head,same,rot}.tsv (anchor _gldAllocVertexBuffer 1b1e0/1b810, args pnnn, return i, 100 trials), script Tools/userspace/gld59_run.sh, G5 out ~/rung3/gld59/out/.
Head run: 6 differ, 21 uninformative, 0 stock-nondeterministic.
- buildSelectWordOfZeroLanes, clearSetLanes, LaneInfo ctor_10e7b8/10e814: digest equal, only r3 differs (void functions; stock r3 = arg0, head r3 = arg0+4 where it advances the pointer itself). Call sites checked (f370c x4, f3764 x2, 10e814 x2) ignore r3. NOT closed: all call sites + vtable users must be checked.
- Lane__isValid: MISPAIR (stock 16 bytes vs head piece 512). Same 4 instructions exist in head at 0x104374 (re-pair).
- lanesToRgbMask: MISPAIR (stock 56 vs 8304; head 1acc44 is FudoPs__ctor_191efc); pattern not found in head -> UNDETERMINED (no head piece).
Size-ratio audit of the 50 pairs (head/stock outside 0.7..1.5): LoopInfo__convertToHardwareLoop 224->908 (suspect), LoopHeader__verify, laneBytes__mapTwoThreeToOne, laneBytes__commonSelect, LoopIndexedSet__ctor_126de4 (1.5-1.7: PIC vs absolute code can explain), and 12 dtor/deleting-dtor pairs at 0.38-0.62 (absolute code is smaller than PIC; plausible but unverified).
