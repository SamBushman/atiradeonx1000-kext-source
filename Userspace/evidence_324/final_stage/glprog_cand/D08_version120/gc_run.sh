# gc_run.sh MODE(real|sc|rot) TRIALS : generic gcall-spec run (fork G). env: LED SPEC OUT DATA GB ROTNAMES(comma) ROTOFF IMP(1 = imp env: NANMODE+INTERPOSE) 
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GB:-$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=${STACKFILL2:-5a5a5a5a} FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=${ALARM:-3000000}
if [ "$IMP" = 1 ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_glprog.tsv; fi
export FNFUZZ_GRAPHSPEC=$PWD/$SPEC FNFUZZ_DATA=$PWD/${DATA:-data_g2.tsv}
M=$1; N=${2:-150}; L=$LED; mkdir -p $OUT
case $M in
 sc) awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' $LED > $OUT/sc.tsv; L=$OUT/sc.tsv; GB=$HOME/rung3/fnf_F/d_ctl/stock_copy.dylib; export FNFUZZ_DATA=$PWD/data_g2sc.tsv;;
 rot) awk -F'\t' -v nm=",$ROTNAMES," -v o=$ROTOFF 'BEGIN{OFS="\t"} index(nm, "," $2 ",") {$4=o} {print}' $LED > $OUT/rot.tsv; L=$OUT/rot.tsv;; esac
./fnfuzz_gcall2 $L $ST $GB $N > $OUT/$M.out 2>&1; echo "$M: `grep -a '^fnfuzz:' $OUT/$M.out | cut -c1-160` | `grep -ac '^DIFF' $OUT/$M.out` DIFF" >> $OUT/summary.txt
