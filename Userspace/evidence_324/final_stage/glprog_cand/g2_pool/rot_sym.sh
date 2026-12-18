# rot_sym.sh KIND : TSymbol copy ctor row of led_sym$KIND.tsv paired with the head offsets of 3 other functions (fork G), 150 trials each, 1 job
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1; K=$1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/glp_g2_spec.txt FNFUZZ_DATA=$PWD/data_g2.tsv
[ "$K" = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_glprog.tsv
O=out_rotsym_$K; mkdir -p $O; : > $O/summary.txt
for o in $(awk -F'\t' 'NR>1 && $2!="__ZN7TSymbolC4ERKS_"{print $4":"$2}' led_cl$K.tsv); do off=${o%%:*}; nm=${o#*:}
  (grep '^#' led_sym$K.tsv; awk -F'\t' -v o=$off 'BEGIN{OFS="\t"} NR>1{$4=o; print}' led_sym$K.tsv) > $O/r_$nm.tsv
  $HOME/rung3/fnf_F/fnfuzz_F343 $O/r_$nm.tsv $ST $GB 150 > $O/r_$nm.out 2>&1
  echo "TSymbol vs head $nm: `grep -a '^fnfuzz:' $O/r_$nm.out | cut -c1-120` | `grep -ac '^DIFF' $O/r_$nm.out` DIFF rows" >> $O/summary.txt
done; echo ROT DONE >> $O/summary.txt
