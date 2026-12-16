#!/bin/sh
# census2.sh JOBS OUT: JOBS lines "kind id trial a0 a1 a2 a3 a4" (hex args); S-image gdb run to the first fault, prints the arena word at each arena-pointer argument
ulimit -u 280; PATH=/usr/local/bin:$PATH
J=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
while read k id t a0 a1 a2 a3 a4; do
  grep -q "^$k	$id	$t	" $OUT 2>/dev/null && continue
  G=$O/c2_$$.gdb; { printf 'set confirm off\nset height 0\nrun\n'; for a in $a0 $a1 $a2 $a3 $a4; do case $a in 5000*|5001*) printf 'x/1wx 0x%s\n' $a;; esac; done; printf 'quit\n'; } > $G
  FNFUZZ_ONE=S:$t GDBCMD=$G sh gp_one2.sh $k $id $((t+1)) > $O/c2_$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 40 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$t	HANG" >> $OUT; continue; fi
  w=$(grep -a "^0x[0-9a-f]*:" $O/c2_$$.out | sed 's/<[^>]*>//' | awk '{printf "%s=%s ", $1, $2}')
  echo "$k	$id	$t	$a0 $a1 $a2 $a3 $a4	$w" >> $OUT
done < $J
echo "C2 DONE" >> $OUT
