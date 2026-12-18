# rot_line.sh : _CPPline (ctx id 53) under 4 other-function head offsets, 150 trials each, 1 job at a time (fork G, rot17-style extra rotations)
ulimit -u 280; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/glp_g1_spec.txt FNFUZZ_DATA=$PWD/data_glp2_b7.tsv
mkdir -p out_line; : > out_line/summary.txt
for o in e830:_CPPdefine 100c0:_eval f150:_CPPpragma 10760:_CPPelse; do off=${o%%:*}; nm=${o#*:}
  (grep '^#' led_ctx.tsv; awk -F'\t' -v o=$off 'BEGIN{OFS="\t"} $2=="_CPPline"{$4=o; print}' led_ctx.tsv) > out_line/rot_$nm.tsv
  $HOME/rung3/fnf_F/fnfuzz_F343 out_line/rot_$nm.tsv $ST $GB 150 > out_line/rot_$nm.out 2>&1
  echo "_CPPline vs head $nm: `grep -a '^fnfuzz:' out_line/rot_$nm.out | cut -c1-140` | `grep -ac '^DIFF' out_line/rot_$nm.out` DIFF rows" >> out_line/summary.txt
done
echo LINE DONE >> out_line/summary.txt
