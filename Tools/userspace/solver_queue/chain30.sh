# fork H: (a) FAULTLOG/MALLOCLOG screen of LN008 97c31acc for F (real run vs emulator discrepancy), (b) F's 3 regenerated directed rows (cmds_regen.tsv -> out_pc2/cov_pc2), (c) F's 6 throw-stubbed rows (cmds_throw.tsv -> out_thr/cov_thr); cov8 41b72c5b; ONE parent, own watchdog. Start ONLY with a free parent slot (cap 3).
cd $HOME/rung3/fnf_F
sh watchdog_h.sh $$ > watchdog_h30.log 2>&1 &
WD=$!
. ./cmdlib.sh
export BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8
[ "$(md5 -q $BIN)" = 41b72c5b728a69bdcf65c38ea0378ac5 ] || { echo WRONG BINARY > d_solver/INVALID30; exit 1; }
mkdir -p d_solver/out_faultlog
# (a) one screen with the call/malloc log on (stderr -> .err)
FNFUZZ_FAULTLOG=1 FNFUZZ_MALLOCLOG=1 FNFUZZ_STUBFN=97c31b2c=c3870:*SR_LN008_97c31acc_N2 SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_pc2 sh $HOME/rung3/fnf_F/solver_run_d230a.sh LN008 rz LN008_97c31acc.spec - 5 > d_solver/out_faultlog/LN008.97c31acc.digest 2>&1
for e in out err tsv; do mv d_solver/out/LN008.real.$e d_solver/out_faultlog/LN008.97c31acc.real.$e 2>/dev/null; done
# (b) regenerated rows, (c) throw-stubbed rows
sed 's#out13#out_pc2#g; s#cov13#cov_pc2#g' run_all13.sh > run_all_pc2.sh
sed 's#out13#out_thr#g; s#cov13#cov_thr#g' run_all13.sh > run_all_thr.sh
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_pc2 BINX=$BIN sh run_all_pc2.sh cmds_regen.tsv 5 100 > run_all_pc2.log 2>&1
SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_pc2 BINX=$BIN sh run_all_thr.sh cmds_throw.tsv 5 100 > run_all_thr.log 2>&1
kill $WD
