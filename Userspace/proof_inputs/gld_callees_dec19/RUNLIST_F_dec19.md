# Runlists from fork F for H (Dec 19). Paths relative to Userspace/proof_inputs on perf-p2 (dev box ~/wt_perf_p2; G5 copy: ~/rung3/fnf_F/d_solver/specs after the usual copy). md5 = md5 of the cmds file and of the concatenated sorted spec/data files.
# NOT run by F (G5 runs are H's). Emulator-unverified unless stated. Order = rows unlocked per run, highest first.

prio	set	cmds_file	rows	cmds_md5	specs_md5	note
1	traverse-binary-unary	gld_callees_dec19/trv/trv2_cmds_f360.tsv	48	ae0bc47e	f9abc342	TIntermBinary/Unary traverse (16 specs x real/sc/rot); helpers_pct_f360.tsv rows 9006/9007; head355 variant trv2_cmds_head355.tsv
2	traverse-aggregate	gld_callees_dec19/trv/trv_cmds_f360.tsv	81	01428284	3a0f0d8f	older traverse set (81 rows; Aggregate traverse was verified earlier per my notes, row-level content not rechecked now)
3	valid	gld_callees_dec19/valid/valid_cmds_f360.tsv	33	0281c036	fe485f6d	_PPStreamFree/_AddSymbol/_PPParserGetInteger valid-graph specs; rot partners _PPStreamCreate/_NewSymbol/_PPParserGetCharacter; NEEDS cov17 + solver_run_gcall_f360.sh
4	m3b	gld_callees_dec19/m3b/m3b_cmds_f360.tsv	36	d02732ff	614d31e3	mech3b set
5	mech2	gld_callees_dec19/mech2/m2_cmds_f360.tsv	15	1ff0d0bd	07fc8923	mech2 set a
6	mech2b	gld_callees_dec19/mech2/m2b_cmds_f360.tsv	18	28791ecf	07fc8923	mech2 set b
7	fi01-h3x2	gld_fi_dec19/fi_cmds_h3x2.tsv	39	4943b94c	2d1c0f46	fi01 on head3xx2 1d4ef550 incl forced-arm (f46f24/f46fa8/f48908 gset via fi_gld_h3x2.data) and malloc-fault (f4818c/f482b4); + _rot_h3x2 and sc rows fi_cmds_sc.tsv; siblings fisib_cmds_h3x2.tsv (19)
8	shc-throw	gld_callees_dec19/forced_arm/shc_throw_cmds.tsv	6	5b47b87d	f7a73741	_ShCompile throw: needs shc_throw.dylib (make_patched_stock.py STOCK OUT) + copy as shc_throw_copy.dylib, runner solver_run_gcall_arm_h355.sh, spec f_requests_dec18/gcall/fr_wc_f.spec
