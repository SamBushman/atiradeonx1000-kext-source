# usage: fab338.sh - benchmark of the miss (zzz) on a 128-bucket empty attribute table: stock / old k325 / v1 / v2 (us per call), twice; uptime before/after
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g338
export FNFUZZ_ALARM_US=60000000 FNFUZZ_STACKFILL=0 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=${1:-3000}
uptime
for r in 1 2; do for V in old:k325 v2:a1e84f3c v3:bea55b33; do K=${V%%:*}; SHA=${V##*:}; I=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib
  echo "== run $r image $K"; FNFUZZ_ONE=S:0 FNFUZZ_GRAPHSPEC=$P/fabench128.txt $FZ $O/ml_$K.tsv $S $I 1 2>&1 | grep -a "^BENCH"; FNFUZZ_ONE=R:0 FNFUZZ_GRAPHSPEC=$P/fabench128.txt $FZ $O/ml_$K.tsv $S $I 1 2>&1 | grep -a "^BENCH"; done; done
uptime; echo FAB338DONE
