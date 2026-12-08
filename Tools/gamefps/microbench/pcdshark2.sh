#!/bin/sh
# pcdshark2.sh TAG ENVNAME|none TESTNAME OUTDIR  - Shark time profile (8 s) of one pcd test; ENVNAME = suffix of ~/rung3/ut_env_<name> or none (stock). Run ON the G5.
cd ~/rung3
if [ $2 = none ]; then unset GLD_REDIRECT_FROM GLD_REDIRECT_TO DYLD_INSERT_LIBRARIES GLD_REDIRECT_MAP DYLD_LIBRARY_PATH; else . ./ut_env_$2; fi
O=$4; mkdir -p $O
PCD_ONLY="$3" PCD_REPS=12 PCD_MUL=400 ./pcd_dec07/pcd > $O/pcd_$1.txt 2>&1 &
PP=$!
sleep 6
cd $O
sudo shark -q -i -1 -a $PP -T 8s -o pcd_$1 -d . > shark_$1.log 2>&1
sudo shark -g pcd_$1_001.mshark > report_$1.txt 2>&1
wait $PP
echo "$1 done" >> done.log
