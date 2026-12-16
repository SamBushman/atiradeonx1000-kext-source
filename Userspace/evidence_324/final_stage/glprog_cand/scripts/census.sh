#!/bin/sh
# census.sh JOBS OUT : one gdb run per "kind id S|R trial" line; appends tab-separated fault records to OUT (fork G, glprog in-process triage)
ulimit -u 280; PATH=/usr/local/bin:$PATH
J=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
sort -u $J | while read k id s t; do
  grep -q "^$k	$id	$s	$t	" $OUT 2>/dev/null && continue
  G=$O/c$$.gdb; printf 'set confirm off\nset height 0\nrun\ninfo registers pc r3\nx/2i $pc\nbt 3\nquit\n' > $G
  FNFUZZ_ONE=$s:$t GDBCMD=$G sh gp_one.sh $k $id $((t+1)) > $O/c$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 40 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$s	$t	HANG" >> $OUT; continue; fi
  rs=$(grep -a "^Reason:" $O/c$$.out | tail -1 | sed 's/Reason: //'); pc=$(grep -a "^pc " $O/c$$.out | awk '{print $2}'); fn=$(grep -a "^#0" $O/c$$.out | head -1 | sed 's/.* in //'); ins=$(grep -a "^0x.*<.*>:" $O/c$$.out | head -1 | sed 's/^[^:]*:[ 	]*//')
  ex=$(grep -a -c "exited normally" $O/c$$.out)
  echo "$k	$id	$s	$t	$rs	$pc	$fn	$ins	exit$ex" >> $OUT
done
echo "CENSUS DONE" >> $OUT
