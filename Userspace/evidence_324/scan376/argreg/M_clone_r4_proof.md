# glprog `std::string::_Rep::_M_clone` r4 (STOCKONLY r4) -- PROVEN-static, no EH dependence (REVISED c. 21:4x; supersedes c4a3d003 text)

Stock `__ZNSs4_Rep8_M_cloneERKSaIcEm` @0x97c16674 forwards r4 (allocator ref) to `_S_create`; rebuilt `_M_clone` @0xb9d90 passes r3,r5 only.

## Function boundaries (from the decoded __eh_frame, lsda_decode.py)
Stock FDEs: `_S_create` = 0x97c16430..0x97c165cc (len 0x19c, LSDA 0xa7b7e434, pads 0x97c1657c, 0x97c1659c).
            0x97c165cc..0x97c16674 (len 0xa8) = `__ZNSs4_Rep10_M_destroyERKSaIcE` (glprog.all.tsv row 97c165cc/1cfc), a DIFFERENT function.
Rebuilt FDEs: `_S_create` = 0x1b60..0x1cfc (len 0x19c, LSDA 0xea5f8, pads 0x1ccc, 0x1cac); 0x1cfc = `_M_destroy` (nm: t __ZNSs4_Rep10_M_destroyERKSaIcE).

## Result
Neither `_S_create` reads r4 on ANY path, normal or landing pad: stock 0x97c16430..0x97c165cc has no r4 operand; rebuilt 0x1b60..0x1cfc has none.
(The `cmpwi r4,0xffff` at stock 0x97c16650 / rebuilt 0x1d80 is in `_M_destroy`, not `_S_create`.)
CORRECTION of my two earlier notes (12d3d250 and c4a3d003): my first scan ran past the `_S_create` end (0x97c165cc) into `_M_destroy` and mis-attributed
that pad read to `_S_create`; the LSDA decode (call-site [0x97c16634,0x97c1664c) -> pad 0x97c16650, action 3, and the rebuilt equivalent 0x1d64..0x1d7c -> 0x1d80)
is correct, but it belongs to `_M_destroy`. Callees of `_S_create` reached with the incoming r4 still live (`__Znwm`, `_pthread_mutex_*`, length_error throw, `__Unwind_Resume`)
take r3 only, so the dropped r4 is not an input there either.
Therefore the r4 difference in `_M_clone` is not an input to `_S_create` in either image: row PROVEN-static, independent of EH. No forced-landing needed for this row.
`_M_destroy`'s own pad (stock 0x97c16650 vs rebuilt 0x1d80, same call-site shape, offsets 0x84 identical) is a separate row for H's forced-landing test.
