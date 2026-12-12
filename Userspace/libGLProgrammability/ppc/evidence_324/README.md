# #324 - static triage of the 52 READ rows (fork G, Dec 11)

Inputs: stock libGLProgrammability (md5 7f9f4e4e...), `ledger.tsv` as INDEX, `stock_glprog.dis`, `../r3_live_ret_candidates.tsv`.
`readers.py` lists, for every direct call site of each READ function, the first instruction that reads r3 after the call (111 sites: 95 `blr`, 13 `bctr`, 3 `stw`).
`chain.py` follows `blr` pass-throughs (the caller returns the callee's r3 as its own result) up the direct-caller chain until a real reader or a function with no direct caller.

Result (`chain.tsv`): of 52 rows, **24 UNUSED** (every reader chain ends without any instruction consuming r3), **15 UNKNOWN** (chain ends in an exported/vtable/indirectly-called function whose caller is outside this static view), **13 USED**
(`bctr` right after the call with r3 live, 11 rows, and `save_world` stw r3,0xfe50(r1) in `__Unwind_RaiseException/ForcedUnwind/Resume`).
This is a screening result, NOT a fix verdict: UNUSED rows still need no change; UNKNOWN and USED rows need per-row disassembly (is the stock r3 a value the reader needs, and does the rebuilt image leave the same value in r3).
Caveat: `bctr` is counted as a reader conservatively (r3 may only be the indirect callee's first argument); the `?` owners are code outside the INDEX.
