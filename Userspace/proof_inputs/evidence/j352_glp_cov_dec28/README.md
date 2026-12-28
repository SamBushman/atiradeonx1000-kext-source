j352 (Dec 28): COVBLOCKS head real legs, 100 trials, image sbs 17b6fbb0, typed i listing (H17), under the credited specs: RemoveAllTreeNodes (r3 spec 6b72b156), TPPStreamCompiler__newTemporary (spec 512d1bde + pool data 6ca1271b); fnfuzz_stubfn_cov17.
True-extent blocks (proof_cov.py blocks vs stock + extent_all): RemoveAllTreeNodes 3 blocks, newTemporary 15 blocks.
Result: RemoveAllTreeNodes 3/3 blocks every trial (100/100 stock-normal); newTemporary union 15/15 over the trials (stock-normal 26/100; each stock-normal trial hits all 15). real DT 0 for both.
Coverage under the credited spec/image is now recorded: both rows leave COVERED-CONTROLS-PENDING (strict).
