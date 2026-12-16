#!/bin/sh
# census3.sh JOBS OUT: JOBS "kind id trial a0"; S gdb run to the first fault; prints the words at a0+0x28..0x30 (IsClientRequest = *(a0+0x2c))
ulimit -u 280; PATH=/usr/local/bin:$PATH
J=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
while read k id t a0; do
  G=$O/c3_$$.gdb; printf 'set confirm off\nset height 0\nbreak _exit\nbreak exit\nrun\nx/1wx 0x%s+0x2c\nquit\n' $a0 > $G
  FNFUZZ_ONE=S:$t GDBCMD=$G sh gp_one2.sh $k $id $((t+1)) > $O/c3_$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 40 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$t	HANG" >> $OUT; continue; fi
  w=$(grep -a "^0x[0-9a-f]*:" $O/c3_$$.out | head -1 | awk '{print $2}')
  echo "$k	$id	$t	$a0	$w" >> $OUT
done < $J
echo "C3 DONE" >> $OUT
