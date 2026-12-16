#!/bin/sh
# mz.sh LIST OUT : LIST lines "kind id trial pages(comma hex, page-aligned or not) [fill1 fill2]"; ONERUN of that trial with FNFUZZ_MAPZERO=pages (both images, normal forked path)
ulimit -u 280; PATH=/usr/local/bin:$PATH
L=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
while read k id t pg; do
  grep -q "^$k	$id	$t	" $OUT 2>/dev/null && continue
  FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:$t FNFUZZ_MAPZERO=$pg sh gp_one2.sh $k $id $((t+1)) > $O/mz.$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 40 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$t	$pg	HANG" >> $OUT; continue; fi
  s=$(grep -a "^stock trial" $O/mz.$$.out | tail -1 | sed 's/^stock trial [0-9]*: //;s/ fault_pc.*//'); r=$(grep -a "^rebuilt trial" $O/mz.$$.out | tail -1 | sed 's/^rebuilt trial [0-9]*: //;s/ fault_pc.*//')
  mzok=$(grep -a -c "^mapzero .*: ok" $O/mz.$$.out)
  echo "$k	$id	$t	$pg	$s	|	$r	mz_ok=$mzok" >> $OUT
done < $L
echo "MZ DONE" >> $OUT
