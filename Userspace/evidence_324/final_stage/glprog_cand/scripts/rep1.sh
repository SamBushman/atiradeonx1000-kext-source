#!/bin/sh
# rep1.sh LIST OUT : LIST lines "kind id trial"; one REPAIR run of that trial (SEEDOFF=trial, 1 trial) -> OUT line "kind id trial | AT/DT line | RUN line"
ulimit -u 280; PATH=/usr/local/bin:$PATH
L=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
while read k id t; do
  grep -q "^$k	$id	$t	" $OUT 2>/dev/null && continue
  FZ=fnfuzz_cov_pf FNFUZZ_REPAIR=1 FNFUZZ_SEEDOFF=$t sh gp_one2.sh $k $id 1 > $O/r1_$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 90 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$t	HANG" >> $OUT; continue; fi
  a=$(grep -a "^AT\|^DT" $O/r1_$$.out | head -1 | sed 's/ *trial 0 mode [0-9]*:/:/;s/ | args.*//'); r=$(grep -a "^RUN" $O/r1_$$.out | head -1 | sed 's/^RUN [^ ]* *//')
  echo "$k	$id	$t	$a	$r" >> $OUT
done < $L
echo "REP1 DONE" >> $OUT
