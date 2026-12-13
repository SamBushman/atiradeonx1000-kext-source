# usage: trialstat.sh LEDGER OLDIMG NAME OUT  - per-trial status of stock and rebuilt for one row (watchdog 2 s), 300 trials
cd $HOME/rung3/fnf_F || exit 1
export FNFUZZ_ALARM_US=2000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1
S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
: > $4
t=0
while [ $t -lt 300 ]; do
  for I in S R; do FNFUZZ_ONE=$I:$t FNFUZZ_ONERUN=1 ./fnfuzz_F22 $1 $S $2 300 $3 2>&1 | grep -a "trial $t:" | cut -c1-120 >> $4; done
  t=$((t+1))
done
echo TRIALSDONE >> $4
