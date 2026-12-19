# head354 (e548fc14) rebuilt-side block lists in FNFUZZ_COVBLOCKS format, with ledger ids

Files: `head354_{rz,ctx,imp}_blocks.tsv` = `ID<TAB>hexaddr,hexaddr,...` (head354 image offsets, ledger-column-4 space, for `FNFUZZ_COVBLOCKS_SIDE=R`, cov15/cov16).
`head354_{rz,ctx,imp}.tsv` = the d230 ledgers with column 4 replaced by the head354 offset of the same function (same ids/names, mapped by symbol name d230 nm -> head354 nm). Use these two together for rebuilt-side coverage runs.

Source of each row's leader list:
- 965 rows (501 rz + 235 ctx + 229 imp): H's `glprog_rebuilt_leaders_head354_dec19.tsv` verbatim (includes the 9 changed functions).
- 708 rows (206 rz + 244 ctx + 258 imp): computed by `mk_remap.py` from the head354 disassembly (entry, branch targets, after b/bc, after bl/bcl/bctrl; reachable from entry only; PIC `bcl 20,31,+4` is not a call). Check: the same rule reproduces H's list exactly for 744/761 of H's rows; the 17 misses are all functions with a `bctr` jump table (my list is a strict subset of H's there: jump-table targets not followed).
- 83 rows computed here contain a `bctr` jump table, so their lists can miss table-target leaders: listed in `own_jumptable_rows.txt` (type, id, name). Do not count them as exact; H's method for table targets is needed for them.
No run on the G5 was made for this file.
