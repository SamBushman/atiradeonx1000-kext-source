# cmpimm predeq4 label and domain (coordinator wording)
AGREE rows are labelled **compare-chain equivalent**: evidence that the lost-compare class is not a defect in that function. They are NOT
"PROVEN-static" for the function; row state is decided by the differential/semantic proofs only.
Domain: SAMPLED PARTITION, not an SMT-complete proof. Points are built from every constant K in either function (K-2..K+2), range-test forms x-K,
midpoints between sorted points, and 0, 1, 0x7fffffff, 0x80000000, 0xffffffff; swept jointly over the compare-variable args (cross product).
Covers every boundary +/-1 and a representative per partition cell for single compares of arg-vs-constant; constants derived arithmetically
(shifts, masks, products of args) are not guaranteed to be hit. UNDECIDED/TIMEOUT rows remain open until SMT slices per compare chain.
