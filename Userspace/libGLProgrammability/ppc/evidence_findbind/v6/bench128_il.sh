SHA=${SHA:-0b49b253}; cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F21; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib; O=d_f_r1/f13/ctl3
export FNFUZZ_ALARM_US=60000000 FNFUZZ_STACKFILL=0 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=${1:-3000}
for r in 1 2; do for n in mvp arr m4 zzz gl_x; do echo "== run $r name $n  load-before: $(uptime | sed "s/.*averages: //")"; FNFUZZ_ONE=S:0 FNFUZZ_GRAPHSPEC=d_f_r1/f13/bn128_$n.txt $FZ $O/ub_one.tsv $S $B 1 2>&1 | grep -a "^BENCH"; FNFUZZ_ONE=R:0 FNFUZZ_GRAPHSPEC=d_f_r1/f13/bn128_$n.txt $FZ $O/ub_one.tsv $S $B 1 2>&1 | grep -a "^BENCH"; echo "   load-after: $(uptime | sed "s/.*averages: //")"; done; done
echo BENCHDONE
