# fork H: F's normal-completion specs for the 11 demoted functions (26 rows, cov8). Waits for chain31/32/33 to end and a free slot (<3 parents for 60 s), then screen 5 + confirm 100 (sc, rot, real) like chain28; own out_nc/cov_nc.
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[c]hain31.sh|[c]hain33.sh|[c]hain32.sh" > /dev/null; do sleep 60; done
low=0
while [ $low -lt 3 ]; do
  n=$(ps auxww | grep -E "[f]nfuzz" | grep -vE "sh |gdb" | grep -E "tsv" | wc -l | tr -d ' ')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
echo "chain36 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain36.log
sed 's#out13#out_nc#g; s#cov13#cov_nc#g' run_all13.sh > run_all_nc.sh
sh watchdog_h.sh $$ > watchdog_h36.log 2>&1 &
WD=$!
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_nc BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh run_all_nc.sh cmds_nc.tsv 5 100 > run_all_nc.log 2>&1
kill $WD
echo "chain36 end $(date +%H:%M:%S)" >> d_solver/chain36.log
