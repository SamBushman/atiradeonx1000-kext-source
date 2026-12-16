# inproc.sh TAG LEDGER TRIALS NAN INTERP : in-process (two images, one process) glprog b7 run, 3 parallel jobs: real, sc (stock vs byte copy), rot (rotated offsets)
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
TAG=$1; LED=$2; TR=$3; NAN=$4; INT=$5; O=d_inproc/$TAG; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
cp $LED $O/real.tsv
awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' $O/real.tsv > $O/sc.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){nf=split(r[i],f,"\t");f[4]=o[i%n+1];line=f[1];for(j=2;j<=nf;j++)line=line "\t" f[j];print line}}' $O/real.tsv > $O/rot.body
(grep '^#' $O/real.tsv; grep -v '^#' $O/rot.body) > $O/rot.tsv; rm $O/rot.body
echo "stock md5 `md5 -q $ST` copy `md5 -q $SC` rebuilt `md5 -q $GB`" > $O/images.txt
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
run() { tag=$1; led=$2; img=$3
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/$led out=$O/$tag.out (F in-process full $TAG $tag trials $TR nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  FNFUZZ_TRIALLOG=$PWD/$O/$tag.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/$led $ST $img $TR > $O/$tag.out 2> $O/$tag.err
  echo "$TAG $tag rc $? `grep -a '^fnfuzz:' $O/$tag.out | cut -c1-110`" >> $O/summary.txt; }
run real real.tsv $GB &
run sc sc.tsv $SC &
run rot rot.tsv $GB &
wait
echo "$TAG DONE `date`" >> $O/summary.txt
