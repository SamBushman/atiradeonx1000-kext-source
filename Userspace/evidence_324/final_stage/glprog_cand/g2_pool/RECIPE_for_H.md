# Recipe: stock-side block coverage under the G2 environments (fork G, Dec 17)
Binary ~/rung3/fnf_F/fnfuzz_cov_pf; files in G5 ~/rung3/g181_g1 (copies here). Env as in ../g1_cpp/RECIPE_for_H.md, with FNFUZZ_DATA=$PWD/data_g2.tsv and the spec per ledger (imp ledgers add FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_glprog.tsv):
  led_pscctx.tsv / led_pscimp.tsv  + glp_ppsc_spec.txt      (TPPStreamCompiler rows)
  led_tictx.tsv / led_tiimp.tsv    + glp_tint_cpp_spec.txt  (TIntermediate rows; the plain tint spec lacks `_cpp`)
  led_symctx.tsv / led_symimp.tsv  + glp_g2_spec.txt        (TSymbol copy ctor)
  g2led_rz.tsv                     + glp_g2_spec.txt        (GetGlobalPoolAllocator, TType__setTypeName; rz ledger rows only)
Command: ./fnfuzz_cov_pf LEDGER /Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib ~/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib 150
