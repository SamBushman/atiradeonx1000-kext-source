# fork H: relaunch (chain43 dry run failed: helper ids f1.. not numeric -> ledger parser REJECTED). 1) ist dry 2 trials GCALLDUMP 2) throw ENDAT cov12 mask r4,r5,r10 3) pagg rows via run_all_cu. One parent.
cd $HOME/rung3/fnf_F
echo "chain44 start $(date +%H:%M:%S)" >> d_solver/chain44.log
mkdir -p d_solver/out_ist2 d_solver/out_thr4 d_solver/out
FNFUZZ_GCALLDUMP=1 HELPERS=$HOME/rung3/fnf_F/d_solver/specs/helpers_ist.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_GMHEAP_KB=4096 FNFUZZ_ARENA_KB=8192 FNFUZZ_BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh d_solver/specs/solver_run_gcall_h354.sh initializeSymbolTable ctx fr_ist_a.spec - 2 real > d_solver/out_ist2/dry.digest 2>&1
for e in out err tsv; do cp d_solver/out/initializeSymbolTable.real.$e d_solver/out_ist2/dry.real.$e 2>/dev/null; done
echo "ist dry done $(date +%H:%M:%S)" >> d_solver/chain44.log
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov12
[ "$(md5 -q $BIN)" = 44a34ff21c0ba394a122f38912eee764 ] || { echo "wrong cov12" >> d_solver/chain44.log; exit 1; }
nm=__ZSt20__throw_out_of_rangePKc
real=$(sed -n 1p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's# 20 real$# 100 real#; s#FNFUZZ_BIN=[^ ]* ##; s#FNFUZZ_ENDATMASK=r4,r5#FNFUZZ_ENDATMASK=r4,r5,r10#')
sc=$(sed -n 2p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's# 20 sc$# 100 sc#; s#FNFUZZ_BIN=[^ ]* ##; s#FNFUZZ_ENDATMASK=r4,r5#FNFUZZ_ENDATMASK=r4,r5,r10#')
rot=$(sed -n 3p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's#FNFUZZ_BIN=[^ ]* ##; s#FNFUZZ_ENDATMASK=r4,r5#FNFUZZ_ENDATMASK=r4,r5,r10#')
export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_imp.tsv FNFUZZ_COVOUT=$PWD/d_solver/out_thr4/real.covout; rm -f $FNFUZZ_COVOUT
eval "$real" > d_solver/out_thr4/real.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.real.$e d_solver/out_thr4/real.$e; done
unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
eval "$sc" > d_solver/out_thr4/sc.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.sc.$e d_solver/out_thr4/sc.$e; done
eval "$rot" > d_solver/out_thr4/rot.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.rot.$e d_solver/out_thr4/rot.$e; done
echo "throw rows done $(date +%H:%M:%S)" >> d_solver/chain44.log
unset BIN SPECDIR
sh gate354.sh >> d_solver/chain44.log 2>&1 && sh run_all_cu.sh cmds_pagg.tsv 5 100 > run_all_pagg.log 2>&1
echo "chain44 end $(date +%H:%M:%S)" >> d_solver/chain44.log
