# GLEngine 11fe9981: classification of the 5 imaging ctx30 DIFF rows (fork G, Dec 19)
Method (gleng_classify_imaging.sh): each row alone, 100 trials, STACKFILL none / 0 / 01010101 / ffffffff, plus the stock-vs-byte-copy control (no fill); binary F344b md5 1d1160c37beaefadfd963dc206694cbb. Outputs here (`*.out`, `row.*.tsv`).

| row | none | 0 | 01010101 | ffffffff | same-copy control |
|---|---|---|---|---|---|
| _gleImagingUnpackData | 56 differ | PASS | PASS | PASS | 56 differ |
| _gleImagingPackData | 55 differ | PASS | PASS | PASS | 56 differ |
| _gleConvolutionFilter1D | 9 | 49 | 23 | 10 | 100 differ |
| _gleConvolutionFilter2D | 21 | 35 | 32 | 28 | 100 differ |
| _gleSeparableFilter2D | 23 | 26 | 19 | 16 | 71 differ |

* **PackData / UnpackData: stack residue (harness artifact).** The DIFF disappears under every stack fill, and without a fill the byte-copy control differs as often (56/56, 55/56) as the head run.
* **ConvolutionFilter1D / 2D / SeparableFilter2D: not established.** They differ under every fill. Rebuilt-side statuses where the stock returns 0 are SIGBUS (10), SIGSEGV (11) and SIGALRM (14, the 3 s alarm; the stock also hits 14 in some trials, 2 of 12 in a 12-trial run of 1D, so heavy argument sizes are slow in both). The control cannot validate these rows: the stock-vs-byte-copy run faults on the copy side in 100/100 trials (1D, 2D) and 71/100 (Separable), so the byte copy cannot execute these functions as a second image (it reads image globals/PTR_ cells the copy does not carry), i.e. the control is invalid for them, not a clean 0. A single trial run alone in the forked path (trial 0, fill 0, rebuilt only) returns 0 on both sides while the same trial inside the full run gave 14 on the rebuilt side: the outcome depends on run state. No fault pc was captured (the F344b binary prints no `W fault` breadcrumb; FNFUZZ_ONE does not reproduce). Next step: the cov16-class binary with its fault pc/backtrace breadcrumb on trials 1, 5, 6, 7 of 1D (rebuilt SIGBUS/SIGSEGV where the stock returns 0), then a gdb catch.
