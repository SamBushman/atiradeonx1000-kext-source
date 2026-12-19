#!/bin/sh
# extra chunked parents of the GLDriver rz ledgers (load + repeatability of the unchunked run in gld6.sh)
export PATH=/usr/local/bin:$PATH
cd ~/rung3/g181; F=final_gld6c; mkdir -p $F $F/led; R=$HOME/rung3; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
HI=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed; CI=$R/gld_5916002aall/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
for L in gld_rz:8 gldptr_rz:4; do n=${L%:*}; c=${L#*:}
  for side in h m; do
    if [ $side = h ]; then I=$HI; LED=gldF/$n.h.tsv; else I=$CI; LED=gldM/$n.m.tsv; fi
    k=0; while [ $k -lt $c ]; do
      lf=$F/led/${n}_${side}_c$k.tsv
      awk -v k=$k -v c=$c 'BEGIN{FS="\t"} /^#/{print;next} {i++; if ((i-1)%c==k) print}' $LED > $lf
      o=$F/${n}_${side}_c$k.out; tl=$PWD/$F/trial_${n}_${side}_c$k.log
      sh -c "echo \"\$(date '+%b %d %H:%M:%S') pid=\$\$ bin=fnfuzz ledger=$lf image=$I chunk=$k/$c out=$PWD/$o triallog=$tl\" >> $R/inflight.txt; sync; [ $side = m ] && export COV_FILE=$PWD/$F/cov_${n}_c$k.bin; FNFUZZ_TRIALLOG=$tl FNFUZZ_TRIALLOG_FULL=1 exec ./fnfuzz $lf $S $I 12 > $o 2>&1" &
      k=$((k+1))
    done
  done
done
wait; echo CHUNKS_DONE >> $F/log.txt
