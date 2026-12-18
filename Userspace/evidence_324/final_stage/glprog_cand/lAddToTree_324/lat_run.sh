# lat_run.sh MODE TRIALS : _lAddToTree (ret compared as int) vs STOCK for the image in GB (default d230ada0); modes real|sc|rot (fork G)
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
GB=${GB:-$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib}; LED=${LED:-led_lat_d2.tsv}; OUT=${OUT:-out_lat_d2}; ROTOFF=${ROTOFF:-e850}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/glp_lat_spec.txt FNFUZZ_DATA=$PWD/data_g2.tsv
M=$1; N=${2:-300}; L=$LED; mkdir -p $OUT
case $M in sc) awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' $LED > $OUT/sc.tsv; L=$OUT/sc.tsv; GB=$HOME/rung3/fnf_F/d_ctl/stock_copy.dylib; export FNFUZZ_DATA=$PWD/data_g2sc.tsv;;
 rot) awk -F'\t' -v o=$ROTOFF 'BEGIN{OFS="\t"} $2=="_lAddToTree"{$4=o} {print}' $LED > $OUT/rot.tsv; L=$OUT/rot.tsv;; esac
./fnfuzz_gcall2 $L $ST $GB $N > $OUT/$M.out 2>&1; echo "$M: `grep -a '^fnfuzz:' $OUT/$M.out | cut -c1-150` | `grep -a '^DIFF _lAdd' $OUT/$M.out | cut -c1-80`" >> $OUT/summary.txt
