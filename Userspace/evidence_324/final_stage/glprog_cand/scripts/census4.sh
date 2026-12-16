#!/bin/sh
# census4.sh JOBS OUT: JOBS "kind id trial compiler regidx"; S-image run to _exit; prints record = compiler + regidx*0x38, byte index word at record+4 (#321 domain)
ulimit -u 280; PATH=/usr/local/bin:$PATH
J=$1; OUT=$2; cd $HOME/rung3 || exit 1; O=$HOME/rung3/gp_g
while read k id t a0 a1; do
  G=$O/c4_$$.gdb; printf 'set confirm off\nset height 0\nbreak _exit\nbreak exit\nrun\nset $rec = 0x%s + (int)0x%s*0x38\nprintf "IDX %%d\\n", *(int*)($rec+4)\nquit\n' $a0 $a1 > $G
  FNFUZZ_ONE=S:$t GDBCMD=$G sh gp_one2.sh $k $id $((t+1)) > $O/c4_$$.out 2>&1 &
  W=$!; n=0; while kill -0 $W 2>/dev/null && [ $n -lt 40 ]; do sleep 1; n=$((n+1)); done
  if kill -0 $W 2>/dev/null; then kill $W; sleep 1; echo "$k	$id	$t	HANG" >> $OUT; continue; fi
  w=$(grep -a "^IDX" $O/c4_$$.out | head -1 | awk '{print $2}')
  echo "$k	$id	$t	$a0 $a1	$w" >> $OUT
done < $J
echo "C4 DONE" >> $OUT
