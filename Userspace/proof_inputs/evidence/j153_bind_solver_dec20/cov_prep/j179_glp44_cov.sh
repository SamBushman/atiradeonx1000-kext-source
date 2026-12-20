# j179 (fork H): glprog Binding + BindingTable 44 rows, 100 trials, head(cov)+sc+rot per row, F specs unchanged since j153 (fam_glp_Binding 6658586a, fam_glp_BindingTable d20e30a9, helpers_bind2 e1b92a6d, solver_run_gcall_h3xx7.sh 9ae52fbb)
cd $HOME/rung3/fnf_F || exit 1; S=$HOME/rung3/fnf_F/d_solver/specs; R=$HOME/rung3/fnf_F/h7/glp44; mkdir -p $R/out
BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17big2
[ "$(md5 -q $BIN)" = 28e6b90e8f9da7aa0f24ae2b2326579b ] || { echo wrong-binary; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j179 glprog Binding/BindingTable 44 rows x100 trials cov+sc+rot, specs fam_glp_Binding 6658586ac15f665e968edb60b3e7bc5c fam_glp_BindingTable d20e30a96d5585be7738e10233524ccf (F confirmed unchanged), blocks=$R/blocks44.tsv (fork H)" >> $HOME/rung3/inflight.txt
export FNFUZZ_GCALLDUMP=1
while read n sp; do
  awk -F'\t' -v n=$n '$2==n{print $1}' $R/led44.tsv > $R/id.$n
  id=$(cat $R/id.$n); awk -F'\t' -v i=$id '$1==i' $R/blocks44.tsv > $R/blk.$n.tsv
  rm -f $R/out/$n.cov_hits.txt
  for m in real sc rot; do
    if [ $m = real ]; then CV="FNFUZZ_COVBLOCKS=$R/blk.$n.tsv FNFUZZ_COVOUT=$R/out/$n.cov_hits.txt"; else CV=""; fi
    env $CV HELPERS=$S/helpers_bind2.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_GMHEAP_KB=4096 FNFUZZ_ARENA_KB=5000 FNFUZZ_BIN=$BIN sh $S/solver_run_gcall_h3xx7.sh $n imp $sp - 100 $m > $R/out/$n.$m.digest 2>&1
    cp d_solver/out/$n.$m.out d_solver/out/$n.$m.err d_solver/out/$n.$m.tsv $R/out/ 2>/dev/null
  done
done < $S/runlist_bind.txt
touch $R/DONE
echo "$(date "+%b %d %H:%M:%S") j179 done" >> $HOME/rung3/inflight.txt
