cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F21; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; NEW=$HOME/rung3/us_38265c37/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g336
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
echo "== long118 trial0 differing words"; FNFUZZ_VERBOSE=1 FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_long118.txt $FZ $P/ctl3/ub_one.tsv $S $NEW 1 2>&1 | grep -a "arena+" | head -40
echo "== stock-copy control with copy ledger (new image unused)"; FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $O/ub2_copy.tsv $S $O/stock_copy.dylib 600 2>&1 | grep -a "^DIFF\|^fnfuzz\|^RESULT" | cut -c1-200
echo L118DONE
