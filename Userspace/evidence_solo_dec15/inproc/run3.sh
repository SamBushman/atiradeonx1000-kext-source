# run3.sh TAG NAN INTERP : run the per-N groups (groups_real.txt / groups_rot.txt from plan3.sh) sequentially, 2 jobs (real, rot); outputs appended to real3.out / rot3.out
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
TAG=$1; NAN=$2; INT=$3; O=d_inproc/$TAG
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
grp() { r=$1
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 groups=$O/groups_$r.txt out=$O/${r}3.out (F in-process per-row trial counts $TAG $r nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  while read n led; do
    FNFUZZ_TRIALLOG=$PWD/$O/${r}3.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/$led $ST $GB $n >> $O/${r}3.out 2>> $O/${r}3.err
    echo "$TAG $r N=$n $led rc $?" >> $O/summary.txt
  done < $O/groups_$r.txt; }
grp real &
grp rot &
wait
echo "$TAG GROUPS DONE `date`" >> $O/summary.txt
