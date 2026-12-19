# fork H: F's callee-unlock commands on head354 (43 unique), one parent. Waits for glp354 (G's run_glp354.sh) to end AND <3 parents for 60 s. Own PIDs only.
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[r]un_glp354" > /dev/null; do sleep 60; done
low=0
while [ $low -lt 3 ]; do
  n=$(ps -axww -o pid,ppid,command | grep -E "[f]nfuzz" | grep -vE "sh |gdb|\(fnfuzz" | grep -E "tsv" | awk '{p[$1]=1; q[$1]=$2} END{c=0; for(i in p) if(!(q[i] in p)) c++; print c}')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
echo "chain37 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain37.log
sh watchdog_h.sh $$ > watchdog_h37.log 2>&1 &
WD=$!
sh gate354.sh >> d_solver/chain37.log 2>&1 || { echo "chain37 gate failed" >> d_solver/chain37.log; kill $WD; exit 1; }
sh run_all_cu.sh cmds_cu.tsv 5 100 > run_all_cu.log 2>&1
kill $WD
echo "chain37 end $(date +%H:%M:%S)" >> d_solver/chain37.log
