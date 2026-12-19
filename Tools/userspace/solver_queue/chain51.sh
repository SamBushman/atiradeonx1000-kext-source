# fork H: F's second request batch (ppstr_s4, s2p_s4, sconstruct_b LN015, 3 BindingTable getters, rot-partner reruns) then throw ENDAT empty-message rows (cov12, mask r4,r5,r10). One parent, after chain50.
cd $HOME/rung3/fnf_F
while ps -axww | grep -E "[c]hain4[89].sh|[c]hain50.sh" > /dev/null; do sleep 15; done
echo "chain51 start $(date +%H:%M:%S)" >> d_solver/chain51.log
sh gate354.sh >> d_solver/chain51.log 2>&1 && sh run_all_cu.sh cmds_f5.tsv 5 100 > run_all_f5.log 2>&1
echo "f5 rows done $(date +%H:%M:%S)" >> d_solver/chain51.log
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov12
[ "$(md5 -q $BIN)" = 44a34ff21c0ba394a122f38912eee764 ] || { echo "wrong cov12" >> d_solver/chain51.log; exit 1; }
mkdir -p d_solver/out_thr5 d_solver/out
nm=__ZSt20__throw_out_of_rangePKc
F=throw_endat_empty_cmds_head354_cov12.tsv
real=$(sed -n 1p $F | cut -f5 | sed 's# 20 real$# 100 real#; s#FNFUZZ_BIN=[^ ]* ##')
sc=$(sed -n 2p $F | cut -f5 | sed 's# 20 sc$# 100 sc#; s#FNFUZZ_BIN=[^ ]* ##')
rot=$(sed -n 3p $F | cut -f5 | sed 's#FNFUZZ_BIN=[^ ]* ##')
export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_imp.tsv FNFUZZ_COVOUT=$PWD/d_solver/out_thr5/real.covout; rm -f $FNFUZZ_COVOUT
eval "$real" > d_solver/out_thr5/real.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.real.$e d_solver/out_thr5/real.$e; done
unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
eval "$sc" > d_solver/out_thr5/sc.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.sc.$e d_solver/out_thr5/sc.$e; done
eval "$rot" > d_solver/out_thr5/rot.digest 2>&1; for e in out err tsv; do mv d_solver/out/$nm.rot.$e d_solver/out_thr5/rot.$e; done
echo "chain51 end $(date +%H:%M:%S)" >> d_solver/chain51.log
