# fork H: __throw_out_of_range ENDAT rows (cov11 a71b6192) on head354, after chain38 ends. real (cov) 100 trials, sc, rot; out_thr2.
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[c]hain38.sh|[c]hain37.sh" > /dev/null; do sleep 60; done
echo "chain39 start $(date +%H:%M:%S)" >> d_solver/chain39.log
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov11
[ "$(md5 -q $BIN)" = a71b6192ffbec0b5149f6ff5952f9fd0 ] || { echo "wrong cov11" >> d_solver/chain39.log; exit 1; }
mkdir -p d_solver/out_thr2 d_solver/out
nm=__ZSt20__throw_out_of_rangePKc
real=$(sed -n 1p throw_endat_cmds_head354.tsv | cut -f5 | sed 's# 20 real$# 100 real#; s#FNFUZZ_BIN=[^ ]* ##')
sc=$(sed -n 2p throw_endat_cmds_head354.tsv | cut -f5 | sed 's# 20 sc$# 100 sc#; s#FNFUZZ_BIN=[^ ]* ##')
rot=$(echo "$real" | sed 's# 100 real$# 100 rot#')
export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_imp.tsv FNFUZZ_COVOUT=$PWD/d_solver/out_thr2/real.covout; rm -f $FNFUZZ_COVOUT
eval "$real" > d_solver/out_thr2/real.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.real.$e d_solver/out_thr2/real.$e; done
unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
eval "$sc" > d_solver/out_thr2/sc.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.sc.$e d_solver/out_thr2/sc.$e; done
eval "$rot" > d_solver/out_thr2/rot.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.rot.$e d_solver/out_thr2/rot.$e; done
echo "chain39 end $(date +%H:%M:%S)" >> d_solver/chain39.log
