# fork H: gcall initializeSymbolTable dry run (2 trials, GCALLDUMP) then throw ENDAT cov12 rows. One parent, waits for chain42 end.
cd $HOME/rung3/fnf_F
while ps -axww | grep -E "[c]hain42.sh" > /dev/null; do sleep 30; done
echo "chain43 start $(date +%H:%M:%S)" >> d_solver/chain43.log
mkdir -p d_solver/out_ist
FNFUZZ_GCALLDUMP=1 HELPERS=$HOME/rung3/fnf_F/d_solver/specs/helpers_ist.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_GMHEAP_KB=4096 FNFUZZ_ARENA_KB=8192 FNFUZZ_BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 sh d_solver/specs/solver_run_gcall_h354.sh initializeSymbolTable ctx fr_ist_a.spec - 2 real > d_solver/out_ist/dry.digest 2>&1
for e in out err tsv; do cp d_solver/out/initializeSymbolTable.real.$e d_solver/out_ist/dry.real.$e 2>/dev/null; done
echo "ist dry done $(date +%H:%M:%S)" >> d_solver/chain43.log
# throw ENDAT with cov12 (FNFUZZ_ENDATMASK=r4,r5), 100 trials real/sc/rot -> out_thr3
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov12
[ "$(md5 -q $BIN)" = 44a34ff21c0ba394a122f38912eee764 ] || { echo "wrong cov12" >> d_solver/chain43.log; exit 1; }
mkdir -p d_solver/out_thr3 d_solver/out
nm=__ZSt20__throw_out_of_rangePKc
real=$(sed -n 1p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's# 20 real$# 100 real#; s#FNFUZZ_BIN=[^ ]* ##')
sc=$(sed -n 2p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's# 20 sc$# 100 sc#; s#FNFUZZ_BIN=[^ ]* ##')
rot=$(sed -n 3p throw_endat_cmds_head354_cov12.tsv | cut -f5 | sed 's#FNFUZZ_BIN=[^ ]* ##')
export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_imp.tsv FNFUZZ_COVOUT=$PWD/d_solver/out_thr3/real.covout; rm -f $FNFUZZ_COVOUT
eval "$real" > d_solver/out_thr3/real.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.real.$e d_solver/out_thr3/real.$e; done
unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
eval "$sc" > d_solver/out_thr3/sc.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.sc.$e d_solver/out_thr3/sc.$e; done
eval "$rot" > d_solver/out_thr3/rot.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.rot.$e d_solver/out_thr3/rot.$e; done
echo "chain43 end $(date +%H:%M:%S)" >> d_solver/chain43.log
