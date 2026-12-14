# usage: finalbench.sh SHA - benchmarks #336 and #338 on the final image; refuses to run unless the 1-minute load average is < 2.6 (states load before/after)
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; L=d_f_r1/f13/final_$SHA; O=d_f_r1/f13/g338; I=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; FZ=$PWD/fnfuzz_F22
LD=`uptime | sed 's/.*averages: *//' | awk '{print $1}' | sed 's/,//'`; echo "load1=$LD"; awk -v l=$LD 'BEGIN{exit !(l<2.6)}' || { echo "load $LD >= 2.6: not benchmarking"; exit 3; }
uptime > $L/load.txt; SHA=$SHA sh e4k/bench336_il.sh > $L/bench4.log 2>&1; SHA=$SHA sh e4k/bench128_il.sh > $L/bench128.log 2>&1; uptime >> $L/load.txt
unset FNFUZZ_RLOG FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; export FNFUZZ_ALARM_US=60000000 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=3000 FNFUZZ_ARENA_KB=512; uptime > $L/load338.txt
for r in 1 2; do for i in S R; do echo "  load-before $i run $r: $(uptime | sed "s/.*averages: //")" >> $L/bench338.log; echo "128-bucket miss zzz run $r $(FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=d_f_r1/f13/fabench128.txt $FZ $O/ml_$SHA.tsv $S $I 1 2>&1 | grep -a "^BENCH" | cut -c1-90)" >> $L/bench338.log
  for SPEC in ml_attr_direct ml_attr_hit; do echo "$SPEC run $r $(FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=$O/$SPEC.txt $FZ $O/ml_$SHA.tsv $S $I 1 2>&1 | grep -a "^BENCH" | cut -c1-90)" >> $L/bench338.log; done; echo "  load-after $i run $r: $(uptime | sed "s/.*averages: //")" >> $L/bench338.log; done; done
uptime >> $L/load338.txt; echo FINALBENCHDONE > $L/donebench
