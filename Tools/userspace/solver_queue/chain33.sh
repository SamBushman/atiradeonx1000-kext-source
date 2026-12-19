# fork H: waits for a free fnfuzz parent slot (cap 3: fewer than 3 for 60 s), then faultsite2.sh over faultsite2_list.tsv (gdb single process on both sides, gets counted as one parent)
cd $HOME/rung3/fnf_F
low=0
while [ $low -lt 3 ]; do
  n=$(ps auxww | grep -E "[f]nfuzz" | grep -vE "sh |gdb" | grep -E "tsv" | wc -l | tr -d ' ')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
echo "chain33 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain33.log
sh faultsite2.sh faultsite2_list.tsv >> d_solver/chain33.log 2>&1
echo "chain33 end $(date +%H:%M:%S)" >> d_solver/chain33.log
