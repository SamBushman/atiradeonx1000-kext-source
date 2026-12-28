covaudit.py: per row, trials where the stock (first image) status/r3 in the COVBLOCKS head leg (fnfuzz_cov, LISTDIFFS=2) differs from the
same trial in the plain rot leg (fnfuzz_F344b, no COVBLOCKS, DT lines only); 157 run dirs scanned (gleng_pt/h7_*, gldsib_*, gldspec_*), audit2.tsv.
41 distinct rows have stock-status mismatches >0 (7 strict, 25 NOT-ESTABLISHED, 8 NO-EVIDENCE, 1 DEVIATION-TESTED). Mismatches in non-pixel rows are
bidirectional (cov st=0 / plain st=11 and the reverse), unlike the one-way first-image fault; the two legs also use different binaries, so
the audit over-reports. Pixel rows: _gleImagingUnpackData 94/100 (demoted), _gleImagingPackData, _gleConvolutionFilter1D/2D, _gleSeparableFilter2D (all not strict already).
