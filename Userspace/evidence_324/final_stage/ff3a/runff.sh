#!/bin/sh
# runff.sh SET : run ffmatrix to completion, restarting after a process exit/crash and marking the crashing case
cd $HOME/rung3/glslcc || exit 1; S=$1; O=out/ff_$S.txt; : > $O; st=0; n=0
while [ $n -lt 60 ]; do n=$((n+1)); ./ffmatrix "" > out/ff_$S.part 2>out/ff_$S.err; rc=$?; cat out/ff_$S.part >> $O
  if grep -q '^FFDONE' out/ff_$S.part; then break; fi
  last=`grep '^@' out/ff_$S.part | tail -1`; idx=`echo "$last" | sed 's/^@\([0-9]*\) .*/\1/'`
  echo "CRASH rc=$rc $last" >> $O; FF_START=$((idx+1)); export FF_START
done
