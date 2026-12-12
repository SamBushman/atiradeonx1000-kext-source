#!/bin/sh
# final_k325b.sh: #181 final fnfuzz on head (us_7851ee80), stock-copy control, known-bad (instrumented us_bb78f40d). ONE parent, serial.
cd ~/rung3/g181; F=final_k325; R=$HOME/rung3; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
HI=$R/us_7851ee80/sbs/libGLProgrammability.dylib; CI=$R/us_bb78f40d/sbs/libGLProgrammability.dylib
log() { echo "$(date +%H:%M:%S) $*" >> $F/suite.log; }
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
waitload() { while [ "$(uptime | sed "s/.*averages: *//;s/\..*//")" -ge 5 ]; do sleep 60; done; }
run() { n=$1; led=$2; img=$3; il=$4; waitload; [ "$il" = 1 ] && export FNFUZZ_INTERPOSE=1 || unset FNFUZZ_INTERPOSE
  log "start $n"; ./fnfuzz $led $S $img 12 > $F/$n.out 2>&1; log "$n rc=$? $(grep -a RESULT $F/$n.out | tail -1)"; }
run head_rz led_rz.k325.tsv $HI 0
run head_plain led_plain.k325.tsv $HI 0
run head_ctx led_ctx.k325.tsv $HI 0
run head_imp led_imp.k325.tsv $HI 1
run self_rz led_rz.kself.tsv $PWD/stock_copy.dylib 0
run self_plain led_plain.kself.tsv $PWD/stock_copy.dylib 0
run self_ctx led_ctx.kself.tsv $PWD/stock_copy.dylib 0
run self_imp led_imp.kself.tsv $PWD/stock_copy.dylib 1
export COV_FILE=$PWD/$F/cov_scratch.bin
run bad_rz led_rz.kcov.tsv $CI 0
run bad_plain led_plain.kcov.tsv $CI 0
run bad_ctx led_ctx.kcov.tsv $CI 0
run bad_imp led_imp.kcov.tsv $CI 1
log FNFUZZ_DONE
