# TIntermediate::parseConstTree (stock glprog 97b9a170, 428 B, 6 leaders) closure — fork F, Dec 19
It has NO ledger row yet (not in ip_glprogh35x_imp/real.tsv): append ledger_row_h354/h355.tsv (id 9100, head 1aef0 / 1af30 from nm of us_b27c03f7 / us_81e1eebe) to the listing before running. Helper ledger (HELPERS env, fnaddr targets): helpers_pct.tsv (h354) / helpers_pct_h355.tsv: real TIntermConstantUnion/Selection/Loop/Branch::traverse (head offsets from nm).
Specs: a = null root (97b9a308); c,e = TIntermConstantUnion root -> ParseConstantUnion callback, no error flag -> 97b9a300 (ret 0); f,g,h = TIntermBranch/Loop/Selection root -> ParseBranch/Loop/Selection set traverser+0x74 -> 97b9a2f4 (ret 1). Arg0 object +0 = TInfoSinkBase-like sink (r3 -> *r3 stored as traverser+0x6c); root vtable +0 = fnq getLine.
Emulator PREDICTION 6/6 (v2: pool allocator gset + malloc faults + data file pct_h35x.data are required by the TInfoSinkBase error path; v1 specs without them faulted).

## Rot partner candidate (Dec 19)
Same as iu/README.md: ROTNAME=ParseWhileLoopStack__push (stock 0x97bc3acc, head355b 0x57800). Extra args beyond 3 are ignored; derefs only *arg0 (the TInfoSinkBase-like object, mapped), writes *arg0 = new heap cell. Check one row before running all.

## f360 (head_glprog, runner solver_run_gcall_f360.sh) — Dec 19
pct_cmds_f360.tsv (18 rows: specs a,c,e,f,g,h x real/sc/rot), helpers_pct_f360.tsv = the five real traverse rows (9001-9005, f360 offsets) PLUS the target row 9100 (the runner takes the target from HELPERS when it is absent from the ctx/imp listing). Data file pct_f360.data (_gPollAllocThreadData: stock a7b7ba1c = head_glprog eb840, checked against the dsym tables of head_glprog and head_glprog355b). Copy helpers_pct_f360.tsv, pct_f360.data and fr_pct_*.spec to ~/rung3/fnf_F/d_solver/specs/. cov17 supports fnaddr.
Blocks: a -> 97b9a308 (null root); c,e -> 97b9a300 (ret 0, ParseConstantUnion real); f,g,h -> 97b9a2f4 (ret 1, ParseBranch/Loop/Selection real). Together with the error-path TInfoSinkBase appends this covers the 6 leaders of blocks_pct_imp.tsv.
