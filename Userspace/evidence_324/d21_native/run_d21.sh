#!/bin/sh
H=$HOME/rung3/swap_head; R=$HOME/rung3/g181_d21; cd $R
for f in /System/Library/Extensions/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver; do echo "before: `md5 -q $f`"; done > before.txt
sudo sh $R/loaded_check.sh | grep "^SET=" >> before.txt
for set in gl2 head3xx7 gl2; do
  sudo sh $H/swap_us3.sh $set 2>&1 | tail -1
  sh $R/loaded_check.sh | grep "^SET=" | tee loaded_$set.txt
  grep -q "^SET=$set\$" loaded_$set.txt || { echo "ABORT set $set"; break; }
  ./t310 > OUT_$set.txt 2>&1; echo "rc=$?" >> OUT_$set.txt; tail -2 OUT_$set.txt
done
echo FINISHED > done.txt
