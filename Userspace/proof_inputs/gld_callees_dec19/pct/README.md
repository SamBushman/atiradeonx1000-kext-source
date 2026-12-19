# TIntermediate::parseConstTree (stock glprog 97b9a170, 428 B, 6 leaders) closure — fork F, Dec 19
It has NO ledger row yet (not in ip_glprogh35x_imp/real.tsv): append ledger_row_h354/h355.tsv (id 9100, head 1aef0 / 1af30 from nm of us_b27c03f7 / us_81e1eebe) to the listing before running. Helper ledger (HELPERS env, fnaddr targets): helpers_pct.tsv (h354) / helpers_pct_h355.tsv: real TIntermConstantUnion/Selection/Loop/Branch::traverse (head offsets from nm).
Specs: a = null root (97b9a308); c,e = TIntermConstantUnion root -> ParseConstantUnion callback, no error flag -> 97b9a300 (ret 0); f,g,h = TIntermBranch/Loop/Selection root -> ParseBranch/Loop/Selection set traverser+0x74 -> 97b9a2f4 (ret 1). Arg0 object +0 = TInfoSinkBase-like sink (r3 -> *r3 stored as traverser+0x6c); root vtable +0 = fnq getLine.
Emulator PREDICTION 6/6 (v2: pool allocator gset + malloc faults + data file pct_h35x.data are required by the TInfoSinkBase error path; v1 specs without them faulted).

## Rot partner candidate (Dec 19)
Same as iu/README.md: ROTNAME=ParseWhileLoopStack__push (stock 0x97bc3acc, head355b 0x57800). Extra args beyond 3 are ignored; derefs only *arg0 (the TInfoSinkBase-like object, mapped), writes *arg0 = new heap cell. Check one row before running all.
