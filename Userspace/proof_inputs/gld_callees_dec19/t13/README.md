# executeInitializer rows regenerated for the t13 head glprog (sbs md5 778fba0b..., ~/rung3/us_5d71681c/sbs) — fork F, Dec 19
Changed code on t13: yyparse + TParseContext__executeInitializer only. Head offsets re-read with nm of us_5d71681c: traverse 9001..9005 = d080/d0d0/d4d0/d670/d820, getType 914 = c3df0 (unchanged), data cell _gPollAllocThreadData = eb840 (unchanged, so ei_t13.data == ei_h355.data). Row names/ids/blocks unchanged. Runner solver_run_gcall_t13.sh.
- eireal_cmds_t13.tsv: 8 real-parseConstTree specs (../eireal/fr_ei_{g,h,mxg,u3}{r0,r1}.spec) x real/sc/rot, helpers_eireal_t13.tsv.
- ei_cmds_t13.tsv, ei_leaders_cmds_t13.tsv: the earlier stubbed/partial executeInitializer rows (../../f_requests_dec18/ei specs), helpers_pagg_t13.tsv.
- yyparse: no dedicated F rows exist; it is exercised only through initializeSymbolTable/PaParseStrings rows (pps, ist) which stay on head355b unless pointed otherwise. ROTNAME values unchanged.
