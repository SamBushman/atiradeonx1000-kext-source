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

### `_glPNTrianglesfATIX_CompExec` stock tail-call vs rebuilt inline: instruction pairs
stock 0x7e404 `bl _glPNTrianglesfATIX_Comp` <-> rebuilt 0x8d8ec `bl 0x8d860` (= _glPNTrianglesfATIX_Comp, nm)
stock 0x7e428 `b _glPNTrianglesfATIX_Exec` (tail) <-> rebuilt 0x8d8f0..0x8d99c inlined body of _Exec:
 stock 0x7e354 lha 0x4a10(r3) / 0x7e358 cmpwi 0 / 0x7e35c blt            <-> 0x8d8f0 lha 0x4a10(r31) / cmpwi 0 / 0x8d8f8 bge 0x8d970 (inverted sense, same predicate)
 stock 0x7e360..0x7e370 [0x7574]==0 -> store 0x502                      <-> 0x8d970..0x8d984 same
 stock 0x7e374 fctiwz f13,f1 ; 0x7e380 cmpwi r9,0x6093 ; beq/ble -> default 0x500 <-> 0x8d8fc fctiwz ; 0x8d910 cmpwi r9,0x6094 beq else default 0x500 (values <=0x6093 and >0x6094 both default)
 stock 0x7e38c cmpwi r9,0x6094 ; beq 0x7e3ac                            <-> 0x8d914 beq 0x8d930
 stock 0x7e3b4 cmpw r9,r0(=ctx[0x468c][0x9c]) ; ble -> ok path (0x2800=r9, 0x31c|=0x80000) else store 0x501 <-> 0x8d938 cmpwi r0,0x6093 ; ble -> 0x501 else ok path (r9==0x6094 => r9<=r0 <=> r0>0x6093)
 default store 0x500 (stock 0x7e3a0) <-> 0x8d91c..0x8d928 (li 0x500, [0x7574]==0).
### Map1 loaders f1 (#391): `_gleMap1ColordLoad` 0xde5bc / `_gleMap1VertexAttrib4dLoad` 0xdeae4 (stock): f1 is set once, `frsp f1,f1` (0xde5e0 / 0xdeb08), and never written again (loop uses f13/f0/f2);
both exits (bgelr 0xde604, blr 0xde654 / 0xdeb2c, 0xdeb7c) return f1 = (double)(float)u1. Rebuilt returns `(double)(float)u1` on both return statements; u1 is not reassigned in the body (read-only uses only). Equal on every path.
