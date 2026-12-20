# cmpimm predeq4 label and domain (coordinator wording)
AGREE rows are labelled **compare-chain equivalent**: evidence that the lost-compare class is not a defect in that function. They are NOT
"PROVEN-static" for the function; row state is decided by the differential/semantic proofs only.
Domain: SAMPLED PARTITION, not an SMT-complete proof. Points are built from every constant K in either function (K-2..K+2), range-test forms x-K,
midpoints between sorted points, and 0, 1, 0x7fffffff, 0x80000000, 0xffffffff; swept jointly over the compare-variable args (cross product).
Covers every boundary +/-1 and a representative per partition cell for single compares of arg-vs-constant; constants derived arithmetically
(shifts, masks, products of args) are not guaranteed to be hit. UNDECIDED/TIMEOUT rows remain open until SMT slices per compare chain.

## Row notes (hand decode of evaluator DIFFs)
`_glPNTrianglesfATIX_CompExec`: predeq4 DIFF is an evaluator artifact. Stock = `bl _Comp` then tail `b _glPNTrianglesfATIX_Exec` (0x7e428), evaluator ends at the tail
call; rebuilt (0x8d8d0) calls 0x8d860 (_Comp) and INLINES the _Exec body. Hand decode of stock _Exec 0x7e354..0x7e3e0 vs rebuilt 0x8d8f0..0x8d988:
 ctx[0x4a10]>=0 (signed lha) -> if ctx[0x7574]==0 store 0x502 (both); else v=(int)f1: v==0x6094 -> r0=ctx[0x468c][0x9c]; stock cmpw v<=r0 -> ok path (st 0x2800=v, 0x31c|=0x80000),
 else if ctx[0x7574]==0 store 0x501; rebuilt cmpwi r0,0x6093 ble -> 0x501 path, else ok path: identical since v=0x6094 (r0>=0x6094 <=> r0>0x6093, signed). Any other v -> if ctx[0x7574]==0 store 0x500 (both).
Only differences are scratch r3/f1 at exit of a void dispatch entry (exempt). Compare-chain equivalent.
