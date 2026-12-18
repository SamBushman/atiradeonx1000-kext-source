cd $HOME/rung3/fnf_F || exit 1
export ARENA_KB=512
S=d_g3/summary.txt; : > $S
for spec in "_InterpreterRasterOpMachine_DepthTest i 272" "_PPCTextureSamplerWrapCoordinates2DRTCAV i 312" "_InterpreterTextureSamplerCalculateLambda2D d 254" "_InterpreterTextureSamplerSampleTexel2D v 250"; do
  set -- $spec; N=$1; export RC=$2
  for m in real sc rot; do
    p=; [ $m = rot ] && p=$3
    rm -f d_g3/$N.$m.out; sh g3run.sh $N 150 $m rz $p >/dev/null 2>&1
    echo "$N ret=$2 $m AT=$(grep -ac '^AT' d_g3/$N.$m.out) DT=$(grep -ac '^DT' d_g3/$N.$m.out) st14=$(grep -ac 'st=14' d_g3/$N.$m.out) fault=$(grep -ac 'st=1[01] ' d_g3/$N.$m.out)" >> $S
  done
done
echo DONE >> $S
