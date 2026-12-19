#!/bin/sh
export PATH=/usr/local/bin:$PATH
ulimit -u 280
cd ~/rung3/g181; F=final_gld7; mkdir -p $F; R=$HOME/rung3; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
HI=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed; CI=$R/gld_5916002aall/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
for L in gld_rz gld_ctx gld_imp gldptr_rz gldptr_ctx gldptr_imp gldret_rz gldret_ctx gldret_imp; do
  f=${L%_*}; k=${L#*_}
  for side in h m; do
    if [ $side = h ]; then I=$HI; LED=gldF/${L}.h.tsv; else I=$CI; LED=gldM/${L}.m.tsv; fi
    n=${L}_$side; out=$F/$n.out
    ( case $L in *_imp) export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$R/fnf_F/nargs_gld.tsv;; esac
      [ $side = m ] && export COV_FILE=$PWD/$F/cov_$n.bin
      export FNFUZZ_TRIALLOG=$PWD/$F/trial_$n.log FNFUZZ_TRIALLOG_FULL=1
      echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_F344 ledger=$LED image=$I trials=12 out=$PWD/$out triallog=$PWD/$F/trial_$n.log" >> $R/inflight.txt
      $HOME/rung3/fnf_F/fnfuzz_F344 $LED $S $I 12 > $out 2>&1; echo "$(date +%T) $n rc=$?" >> $F/log.txt ) &
  done
done
wait; echo SUITE7_DONE >> $F/log.txt
