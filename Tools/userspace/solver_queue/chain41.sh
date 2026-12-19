# fork H: rerun of the rows whose true-extent block list was wrong (first list ignored call-split leaders; corrected and validated on _InitCPP ctx 37 and checkAllocList 7). One parent.
cd $HOME/rung3/fnf_F
echo "chain41 start $(date +%H:%M:%S)" >> d_solver/chain41.log
mkdir -p d_solver/out_cu_firstblocks
for id in $(cut -f7 cmds_rerun_callsplit.tsv); do mv d_solver/out_cu/$id.* d_solver/out_cu_firstblocks/ 2>/dev/null; mv d_solver/cov_cu/$id.* d_solver/out_cu_firstblocks/ 2>/dev/null; done
mv d_solver/out_thr2 d_solver/out_thr2_firstblocks 2>/dev/null; rm -f d_solver/chain39.log
sh run_all_cu.sh cmds_rerun_callsplit.tsv 5 100 > run_all_cu_rerun.log 2>&1
echo "rerun rows end $(date +%H:%M:%S)" >> d_solver/chain41.log
sh chain39.sh
echo "chain41 end $(date +%H:%M:%S)" >> d_solver/chain41.log
