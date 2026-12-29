Eval_partial.txt (12 FLAG rows, glpB partial, srz_05/06 not done at Dec 28 22:50) counts raw st differences. After G's n1 normalisation (st 6/14 -> X), srz_00-04 show fill-dependent output only on __ZN12ParseOperandC4ERKS_ (head AND stock). The 11 head-only flags incl. std__string___M_leak_hard have 0 normalised diffs on head for F5, Ff, X05 and X5f (stock also 0). Classification evidence only.

## F0-vs-F0 equal-tag repeats of srz_01 (j489, G5 23:2x, DONE marker present, rc 0,0,0,0; coordinator order Dec 28)
Same binary fnfuzz_cov 2c4b2106, stock 7f9f4e4e / head b3f46dfb, same ledgers, same env, STACKFILL=0 (no fill change), 60 trials, run twice (r1, r2) per side.
- stock F0 r1 vs r2: 1 differing line, ParseOperandC4 trial 5 mode 0: r1 stock st=14 / rebuilt st=14 (dg differ), r2 stock st=10 / rebuilt st=10 (dg equal).
- head F0 r1 vs r2: 0 differing lines.
- original scan F0 vs r1: stock 2, head 4 differing lines, all on __ZN12ParseOperandC4ERKS_ (rows differ between runs with an identical fill).
- F5 vs r1: stock 4, head 3, same row only.
Conclusion: ParseOperandC4's outputs vary between runs with the SAME fill (status 14 SIGALRM vs 10 fault on garbage arena-pointer args), so the F0-vs-F5 flips cannot be attributed to the fill: fill dependence of ParseOperandC4 is NOT ESTABLISHED (alarm-borderline timing noise). No other row differs in these repeats. Classification evidence only.
