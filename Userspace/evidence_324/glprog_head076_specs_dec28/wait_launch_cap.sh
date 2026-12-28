#!/bin/sh
# fork G: launch run_d11h.sh (ONE parent) when live fnfuzz parents <= 3 (so total stays <= 4 <5), checked twice 60 s apart; give up after 12 h
CNT='ps -axo pid,ppid,command | awk '"'"'/fnfuzz/ && !/awk/ && !/\(fnfuzz/ {pid[$1]=1; pp[$1]=$2} END{n=0; for(p in pid) if(!(pp[p] in pid)) n++; print n}'"'"
n=0; i=0
while [ $i -lt 720 ]; do
  c=$(ssh G5 "$CNT")
  if [ -n "$c" ] && [ "$c" -le 3 ]; then n=$((n+1)); else n=0; fi
  if [ $n -ge 2 ]; then ssh G5 'cd ~/rung3/g181_g1; nohup sh run_d11h.sh > d11h.log 2>&1 < /dev/null & echo launched $!'; echo "$(date) launched (parents=$c)"; exit 0; fi
  i=$((i+1)); sleep 60
done
echo "gave up"
