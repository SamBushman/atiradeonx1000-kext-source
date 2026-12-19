# fork H: F's 10 fill-dependent rows (fill_dependent_cmds.tsv, solver_regen_v5_dec18): only the run2 (stack fill 5a5a5a5a) result counts; cov8 41b72c5b; own out_fd/cov_fd dirs; ONE parent, own watchdog
cd $HOME/rung3/fnf_F
sed 's#out13#out_fd#g; s#cov13#cov_fd#g' run_all13.sh > run_all_fd.sh
sh watchdog_h.sh $$ > watchdog_h28.log 2>&1 &
WD=$!
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_fd BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh run_all_fd.sh cmds_fd.tsv 5 100 > run_all_fd.log 2>&1
kill $WD
