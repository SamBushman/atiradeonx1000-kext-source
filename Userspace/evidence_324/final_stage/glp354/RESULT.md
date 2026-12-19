# glp354: head354 sbs image (b27c03f7, md5 e548fc14...) vs stock, 150 trials/row, F's in-process recipe, cov10 binary, H's true-extent blocks (Dec 18 22:12-22:24 G5)
real = stock vs head354; sc = stock vs byte copy; rot = head offsets rotated one row. Identity gate: IDENTITY OK (anchor _Z11InitProcessv).
| type | real differ | sc differ | rot differ | uninformative (real) |
|---|---|---|---|---|
| rz  (2 rows) | 0 | 0 | 2 | 0 |
| ctx (3 rows) | 0 | 0 | 3 | 1 (_eval) |
| imp (5 rows) | 0 | 0 | 4 | 3 (ParseAggregate, arrayErrorCheck, executeInitializer: all 150 trials fault in both images) |
True-extent coverage (H's blocks hit/total): checkAllocList 7/7, ctx allocate 14/14, imp allocate 14/14, ctx samplerErrorCheck 8/12, imp samplerErrorCheck 9/12, _eval 10/58, ParseAggregate 5/46, arrayErrorCheck 12/104, executeInitializer 6/166.
Closure rows (0 differ, sc 0, discriminating rot, full coverage, normal-completion trials): TAllocation::checkAllocList, TPoolAllocator::allocate (ctx and imp).
NOT closed: the other six rows (partial coverage; _eval, ParseAggregate, arrayErrorCheck, executeInitializer have no normal-completion trial). addConversion and dyld_stub_binding_helper have no in-process row.
