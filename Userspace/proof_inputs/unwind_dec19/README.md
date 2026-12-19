# Unwind (EH landing pad) rows: LSDA facts (fork F, Dec 19)
lsda_8rows.txt = Tools/userspace/emu/lsda_dump.py output (stock __eh_frame FDE -> __gcc_except_tab call-site tables) for the 8 rows.
Throwing call sites (call range -> pad), from the LSDA call-site tables, with the call instruction found by disassembly:
* SsC4 (97c13810): call 97c13860 `bl 97c16f8c` -> pad 97c13888 (single call; 97c13834 and 97c13888 ranges have no pad).
* _Rep::_M_destroy (97c165cc): call range 97c16634..4c -> pad 97c16650 (action 3 = catch/filter): calls `bl 97c1f260` (97c16634) and `bl 97c1f200` (97c16648).
* operator+ #1 (97c16708): range 97c16748..90 -> pad 97c16794: calls 97c145e8, 97c13290 x2, 97c15618, 97c14880 (append).
* operator+ #2 (97c167c4): range 97c167f4..14 -> pad 97c16818. operator+ #3 (97c16848): call 97c1686c..70 -> pad 97c16874 (single call).
* _M_replace (97c16c44): call 97c16cac `bl 97c16cf4` -> pad 97c16cb4 (and call 97c16c70 -> pad 97c16c78).
* logic_error C4 (97c17b6c): call 97c17b9c `bl 97c23a00` -> pad 97c17ba4. runtime_error C4 (97c17dd4): call 97c17e04 `bl 97c23a00` -> pad 97c17e0c.
97c14880 = __ZNSs6appendERKSs (not itself a listed call site of every pad: for operator+ #2/#3 the throwing call must be identified from the ranges above).
