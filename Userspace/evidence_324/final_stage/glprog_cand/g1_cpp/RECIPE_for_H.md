# Recipe: stock-side block coverage under the G1 `_cpp` environment (fork G, Dec 17)
Binary: ~/rung3/fnf_F/fnfuzz_cov_pf (supports FNFUZZ_GRAPHSPEC / FNFUZZ_DATA / PATCHFILE / SEEDOFF). Files (G5 dir ~/rung3/g181_g1, copies in this directory): glp_g1_spec.txt (also Tests/userspace/glp_g1_spec.txt), data_glp2_b7.tsv, led_{rz,ctx,imp}.tsv, run_g1.sh.
Env (same as F's inproc.sh, so the trials equal the differential runs):
  ulimit -u 280; cd ~/rung3/g181_g1
  FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
  FNFUZZ_GRAPHSPEC=$PWD/glp_g1_spec.txt FNFUZZ_DATA=$PWD/data_glp2_b7.tsv        (both images get the same cells and values; data file = cell name, stock address, head offset)
  imp ledger only: add FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_glprog.tsv ; rz and ctx: plain
  add your coverage vars: FNFUZZ_COVBLOCKS=<blocks.tsv> FNFUZZ_COVOUT=<hits.txt>
Command: ./fnfuzz_cov_pf led_ctx.tsv /Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib ~/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib 150     (ledgers: led_rz.tsv 2 rows, led_ctx.tsv 19 rows, led_imp.tsv 9 rows; trials 150 = what the differential used)
Rows that still always fault under the spec (no coverage beyond the fault): ctx _CPPerror, _CPPif (need a real input stream + initialised atom table: not built). `yylex` is not in the G1 ledgers (needs the _yy_* scanner state and stdio: not built).
Stock side only: pass the stock image as both images or use your stock-only mode; the spec/data cells are identical either way.
