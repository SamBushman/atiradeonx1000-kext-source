#!/bin/sh
# rep.sh LIST OUTDIR : LIST lines "kind id [trials]"; FNFUZZ_REPAIR=1 rerun of the row (stock vs head, 150 trials), AT/DT lines kept
ulimit -u 280; PATH=/usr/local/bin:$PATH
L=$1; D=$2; cd $HOME/rung3 || exit 1; mkdir -p $D
while read k id n; do
  [ -z "$n" ] && n=150
  [ -f $D/${k}_$id.done ] && continue
  FNFUZZ_REPAIR=1 sh gp_one2.sh $k $id $n > $D/${k}_$id.out 2>&1
  touch $D/${k}_$id.done
done < $L
echo "REP DONE $L" >> $D/summary.txt
