# fork H: after v3 (run_all8) and chain14 finish: preflight, then the v4 queue on cov6 as ONE parent with its own watchdog (roots: this script).
while ps -axww -o command | grep -q "[c]hain14.sh"; do sleep 30; done
cd $HOME/rung3/fnf_F
sh watchdog_h.sh $$ > watchdog_h15.log 2>&1 &
WD=$!
if sh preflight.sh > preflight.out 2>&1; then
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_v4 BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov6 sh run_all10.sh cmds_v4.tsv 5 100 > run_all10.log 2>&1
fi
kill $WD
