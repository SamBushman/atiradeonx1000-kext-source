#!/bin/sh
# pcd_ab.sh ENVFILE [ROUNDS]  (run ON the G5, detached) - interleaved stock vs rebuilt pcd runs, order rotated each round (S R / R S ...), PCD_REPS=7 PCD_MUL=100 (issue #213 method).
# ENVFILE = ~/rung3/ut_env_<img> (rebuilt side; stock = same shell with the redirect variables unset). Output ~/rung3/pcd_dec07/{stock,rebuilt}_N.txt, ab.done.
ENVF=${1:?envfile}; N=${2:-5}; O=$HOME/rung3/pcd_dec07; cd $O
run() { # TAG ROUND
  if [ $1 = rebuilt ]; then ( . $ENVF; PCD_REPS=7 PCD_MUL=100 ./pcd ) > $1_$2.txt 2>&1
  else ( unset DYLD_INSERT_LIBRARIES GLD_REDIRECT_MAP DYLD_LIBRARY_PATH; PCD_REPS=7 PCD_MUL=100 ./pcd ) > $1_$2.txt 2>&1; fi
  echo "`date +%H:%M:%S` $1 $2 done" >> ab.log
}
i=1
while [ $i -le $N ]; do
  if [ `expr $i % 2` = 1 ]; then run stock $i; run rebuilt $i; else run rebuilt $i; run stock $i; fi
  i=`expr $i + 1`
done
touch ab.done
