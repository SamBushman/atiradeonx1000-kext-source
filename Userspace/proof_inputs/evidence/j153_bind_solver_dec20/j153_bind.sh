cd $HOME/rung3/fnf_F || exit 1; S=$HOME/rung3/fnf_F/d_solver/specs
echo "$(date "+%b %d %H:%M:%S") pid=$$ j153 glprog Binding + BindingTable families (F spec 3a2d08a1), 2 real trials GCALLDUMP, no LISTCTX, one solver run per row (fork H)" >> $HOME/rung3/inflight.txt
export FNFUZZ_GCALLDUMP=1
while read n sp; do
  HELPERS=$S/helpers_bind2.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_GMHEAP_KB=4096 FNFUZZ_ARENA_KB=5000 FNFUZZ_BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17big2 sh $S/solver_run_gcall_h3xx7.sh $n imp $sp - 2 real > d_solver/out/bind_$n.log 2>&1
done < $S/runlist_bind.txt
echo "$(date "+%b %d %H:%M:%S") j153 done" >> $HOME/rung3/inflight.txt
