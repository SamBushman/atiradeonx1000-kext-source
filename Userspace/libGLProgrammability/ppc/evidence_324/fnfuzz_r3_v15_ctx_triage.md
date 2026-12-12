# forced-r3 fnfuzz v15, ctx ledger (12:08:35, RESULT: FAIL, 320 functions, 15 differ; baseline 278 functions, 6 differ)
Each differing row: fix-list status (fix_all16_glprog.txt), in baseline ctx ledger?, machine code baseline vs v15 (image_diff_classify, masks operand values):
| row | fixer | in baseline ledger | code vs baseline |
|---|---|---|---|
| _PPParserCreate, _PPEmulatorProgramInitialiseHandleBanks, _glpDisassemble1Op, _BlockAddSuccessor, _examine_objects | no | yes (differs in baseline too) | identical |
| ___initialize_Cplusplus | TRACK | yes (differs in baseline too, 12/12) | identical (fixer made no code change) |
| _PPParserScopeCreate, _PPParserMacroSetSearchString | no | yes (did not differ in the baseline 12-trial run; "REBUILT READS UNINITIALISED STACK", 3/12 and 1/12) | identical |
| TIntermBranch::traverse, TPoolAllocator::push, Binding::CatName, ParseSymbol::CatName, ParseSymbol::SetName, ParseSymbol::ChangeArrayNameForArrayIndex, ConstantAllocationList::addConstant | no | NEW rows (absent from the baseline ctx ledger) | identical |
Result: none of the 15 rows has different machine code from the baseline, so none is caused by a v15 code change; 9 are new ledger rows or flaky at 12 trials. They are NOT classified yet (what differs: r3 / digest / status, which stack/memory word) - same standard as the plain rows: 300-trial stock/baseline/v15 + stock-copy control, then fault-site / gdb trace. Pending.
