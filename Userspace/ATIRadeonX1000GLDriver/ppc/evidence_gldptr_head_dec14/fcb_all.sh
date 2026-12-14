cd $HOME/rung3/fnf_F/d_gsub
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=30000000 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPALL=1
S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; B=$HOME/rung3/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
for m in plain nan; do
  if [ $m = nan ]; then export FNFUZZ_NANMODE=1; T=50; else unset FNFUZZ_NANMODE; T=150; fi
  rm -f dall/$m.*; FNFUZZ_DUMPARENA=$PWD/dall/$m ../fnfuzz_F led_gld_fillCapsBlock.tsv $S $B $T > dall/$m.out 2>&1
  grep -a "^DT gld_fillCapsBlock" out_rz_h_$m.full | sed "s/.*trial \([0-9]*\) mode.*args [0-9a-f]* \([0-9a-f]*\) .*/\1 \2/" | while read t r4; do
    base=`expr \`printf "%d" 0x$r4\` - 1342177280`
    n=`cmp -l dall/$m.t$t.S dall/$m.t$t.R | awk -v b=$base "{o=\\$1-1; d=o-b; if((d>=204&&d<220)||(d>=292&&d<304)) next; c++} END{print c+0}"`
    echo "$m trial $t r4=$r4 residual_bytes=$n"
  done > dall/$m.res
done
echo done > dall/done
