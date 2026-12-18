# cr_run.sh MODE(real|sc|rot) TRIALS : constructReplicate with gcall'd PPStream (fork G)
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GBIMG:-$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/glp_gcall_spec.txt FNFUZZ_DATA=$PWD/data_g2.tsv
M=$1; N=${2:-150}; L=led_cr_d2.tsv; mkdir -p out_cr_d2
case $M in sc) awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' led_cr_d2.tsv > out_cr_d2/sc.tsv; L=out_cr_d2/sc.tsv; GB=$HOME/rung3/fnf_F/d_ctl/stock_copy.dylib; DATA=data_g2sc.tsv; export FNFUZZ_DATA=$PWD/data_g2sc.tsv;;
 rot) (grep '^#' led_cr_d2.tsv; awk -F'\t' 'BEGIN{OFS="\t"} $2=="_PPStreamCreate"{print; next} {$4="e850"; print}' led_cr_d2.tsv | grep -v '^#') > out_cr_d2/rot.tsv; L=out_cr_d2/rot.tsv;; esac

./fnfuzz_gcall2 $L $ST $GB $N > out_cr_d2/$M.out 2>&1; echo "$M: `grep -a '^fnfuzz:' out_cr_d2/$M.out | cut -c1-160` | `grep -ac '^DIFF' out_cr_d2/$M.out` DIFF" >> out_cr_d2/summary.txt
