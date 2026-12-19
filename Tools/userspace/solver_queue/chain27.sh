# fork H: F's 26 directed rows for the unhit blocks (partial_cov_dec18, cmds_pc.tsv), cov8 41b72c5b, own out dirs out_pc/cov_pc (so the v5.1 .done markers are not hit), after chain24/chain26 end; ONE parent, own watchdog
cd $HOME/rung3/fnf_F
while ps -axww -o command | grep -q "[c]hain2[46].sh"; do sleep 30; done
sed 's#out13#out_pc#g; s#cov13#cov_pc#g' run_all13.sh > run_all_pc.sh
sh watchdog_h.sh $$ > watchdog_h27.log 2>&1 &
WD=$!
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_pc BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh run_all_pc.sh cmds_pc.tsv 5 100 > run_all_pc.log 2>&1
kill $WD
