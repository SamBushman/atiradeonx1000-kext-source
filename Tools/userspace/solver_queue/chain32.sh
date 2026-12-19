# fork H: coordinator follow-up (Dec 18). Waits for a free fnfuzz parent slot (cap 3), then fillcheck.sh then faultsite.sh as one parent at a time.
cd $HOME/rung3/fnf_F
low=0
while [ $low -lt 3 ]; do
  n=$(ps auxww | grep -E "[f]nfuzz" | grep -vE "sh |gdb" | grep -E "tsv" | wc -l | tr -d ' ')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
echo "chain32 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain32.log
sh fillcheck.sh >> d_solver/chain32.log 2>&1
sh faultsite.sh >> d_solver/chain32.log 2>&1
echo "chain32 end $(date +%H:%M:%S)" >> d_solver/chain32.log
