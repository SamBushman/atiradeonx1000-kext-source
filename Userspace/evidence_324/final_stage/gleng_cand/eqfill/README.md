Equal nonzero stack fill (FNFUZZ_STACKFILL=FNFUZZ_STACKFILL2=5a5a5a5a), 150 trials, fork G, Dec 15.
imp3 rows (fnfuzz_gs85, head 39c99603): real DIFF counts, stock-copy control 0, rotated control 150 (sensitive).
 _glePPParse default 3/150; _glLinkProgramARB_Exec default 8/150, graph 9/150  -> still DIFF = #350 (stock tracks fill, rebuilt reads leftover pointer).
_gleImagingPackData (fnfuzz_cov, final1 image): real 0/150 DIFF, but the stock-copy control (same fill) differs 36/150 -> control not clean, cannot count as a pass.
