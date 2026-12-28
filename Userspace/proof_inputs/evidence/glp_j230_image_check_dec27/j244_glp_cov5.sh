# j244 (fork H): coverage leg for the 5 j230-credited glprog rows. Same inputs/trials as j230 (SEEDOFF 7800, 100 trials, rz H7 ledger rows retyped i), real mode only, FNFUZZ_COVBLOCKS = true-extent blocks (proof_cov blocks --extent, stock 7f9f4e4e).
ulimit -u 280; export PATH=/usr/local/bin:$PATH
cd $HOME/rung3/fnf_F || exit 1; O=$HOME/rung3/gld6/glp_cov5; mkdir -p $O
SB=$HOME/rung3/us_f7e3be71/sbs/libGLProgrammability.dylib
[ "$(md5 -q $SB)" = 17b6fbb0583d1ae108e00a0e9f4421c4 ] || { echo wrong-image > $O/INVALID; exit 1; }
[ "$(md5 -q $HOME/rung3/gld6/glp_cov5_in/blocks.tsv)" = b7cb03f44f36712e9e25469cf87d8fa6 ] || { echo wrong-blocks > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j244 glprog 5 rows coverage leg (real mode only, cov17, SEEDOFF 7800 same trials as j230) (fork H)" >> $HOME/rung3/inflight.txt
export FNFUZZ_SEEDOFF=7800 FNFUZZ_BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17 IMG=$SB
for n in _PPCRasterOpMachineCalculateBlendingFactorsRTCAV _PPCRasterOpMachineUpdateStencilBufferRTCAV _glpWriteSizeTypePrecision _glpWriteSizeType _glpWriteTextureOperand_97be8478; do
  export LISTTYPE=rzH7
  rm -f $O/$n.cov_hits.txt
  FNFUZZ_COVBLOCKS=$HOME/rung3/gld6/glp_cov5_in/blocks.tsv FNFUZZ_COVOUT=$O/$n.cov_hits.txt FNFUZZ_ARENA_KB=512 sh solver_run_mut_h5.sh $n rz - - 100 real < /dev/null > $O/$n.real.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$n.real.$e $O/$n.real.$e 2>/dev/null; done
  echo "$n $(head -1 $O/$n.real.digest)" >> $O/summary.tsv
done
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") j244 done" >> $HOME/rung3/inflight.txt
