# fork H: the 12 long-name (>=96 chars) rows via LNnnn aliases (alias.map; solver_run_d230a.sh uses d_inproc/alias_rz.tsv), cov8 41b72c5b, after chain22 ends; ONE parent, own watchdog
cd $HOME/rung3/fnf_F
while ps -axww -o command | grep -q "[c]hain22.sh"; do sleep 30; done
sh watchdog_h.sh $$ > watchdog_h23.log 2>&1 &
WD=$!
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_v8 BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh run_all13.sh cmds_long.tsv 5 100 > run_all13c.log 2>&1
kill $WD
