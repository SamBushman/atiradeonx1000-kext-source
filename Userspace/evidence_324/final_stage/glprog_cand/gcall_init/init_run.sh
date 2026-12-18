# init_run.sh MODE TRIALS : _CPPerror/_CPPif with the image-own init sequence (fork G)
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GBIMG:-$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/glp_init_spec.txt FNFUZZ_DATA=$PWD/data_g2.tsv
M=$1; N=${2:-150}; L=led_init.tsv; mkdir -p out_init
case $M in sc) awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' led_init.tsv > out_init/sc.tsv; L=out_init/sc.tsv; GB=$HOME/rung3/fnf_F/d_ctl/stock_copy.dylib; DATA=data_g2sc.tsv; export FNFUZZ_DATA=$PWD/data_g2sc.tsv;;
 rot) awk -F'\t' 'BEGIN{OFS="\t"} $2=="_CPPerror"||$2=="_CPPif"{$4="e830"} {print}' led_init.tsv > out_init/rot.tsv; L=out_init/rot.tsv;; esac

./fnfuzz_gcall2 $L $ST $GB $N > out_init/$M.out 2>&1; echo "$M: `grep -a '^fnfuzz:' out_init/$M.out | cut -c1-160` | `grep -ac '^DIFF' out_init/$M.out` DIFF" >> out_init/summary.txt
