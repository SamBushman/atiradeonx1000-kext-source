# inproc2.sh TAG TRIALS NAN INTERP : restart of real+rot on the remaining rows (real2.tsv/rot2.tsv made by remain.sh); outputs real2.out/rot2.out
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
TAG=$1; TR=$2; NAN=$3; INT=$4; O=d_inproc/$TAG
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
run() { tag=$1; led=$2
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/$led out=$O/$tag.out (F in-process restart of remaining rows $TAG $tag trials $TR nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  FNFUZZ_TRIALLOG=$PWD/$O/$tag.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/$led $ST $GB $TR > $O/$tag.out 2> $O/$tag.err
  echo "$TAG $tag rc $? `grep -a '^fnfuzz:' $O/$tag.out | cut -c1-110`" >> $O/summary.txt; }
run real2 real2.tsv &
run rot2 rot2.tsv &
wait
echo "$TAG RESTART DONE `date`" >> $O/summary.txt
