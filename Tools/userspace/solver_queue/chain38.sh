# fork H: F's D15 documented-behaviour rows (54: real + sc per case) on head354, after chain37 ends. Own parent chain; commands as given (5 trials, dumps under d_solver/out/d15_*).
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[c]hain37.sh" > /dev/null; do sleep 60; done
echo "chain38 start $(date +%H:%M:%S)" >> d_solver/chain38.log
sh run_all_cu.sh cmds_cu_hb.tsv 5 100 > run_all_cu_hb.log 2>&1
echo "hb rerun end $(date +%H:%M:%S)" >> d_solver/chain38.log
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8
mkdir -p d_solver/out d_solver/out_d15
while IFS="	" read case fn typ mode cmd cls; do
  eval "$cmd" > d_solver/out_d15/$case.$mode.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$fn.$mode.$e d_solver/out_d15/$case.$mode.$e 2>/dev/null; done
  echo "$case $mode done $(date +%H:%M:%S)" >> d_solver/chain38.log
done < d15_cmds.tsv
echo "chain38 end $(date +%H:%M:%S)" >> d_solver/chain38.log
