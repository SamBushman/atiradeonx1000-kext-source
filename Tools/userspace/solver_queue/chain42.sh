# fork H: F's f_requests_dec18 (missing-block specs, perf-p2 76ae3f05) on head354, one parent; waits for <3 parents for 60 s. Own PIDs only.
cd $HOME/rung3/fnf_F
low=0
while [ $low -lt 3 ]; do
  n=$(ps -axww -o pid,ppid,command | grep -E "[f]nfuzz" | grep -vE "sh |gdb|\(fnfuzz" | grep -E "tsv" | awk '{p[$1]=1; q[$1]=$2} END{c=0; for(i in p) if(!(q[i] in p)) c++; print c}')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
echo "chain42 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain42.log
sh watchdog_h.sh $$ > watchdog_h42.log 2>&1 &
WD=$!
sh gate354.sh >> d_solver/chain42.log 2>&1 || { echo "chain42 gate failed" >> d_solver/chain42.log; kill $WD; exit 1; }
sh run_all_cu.sh cmds_fr2.tsv 5 100 > run_all_fr2.log 2>&1
kill $WD
echo "chain42 end $(date +%H:%M:%S)" >> d_solver/chain42.log
