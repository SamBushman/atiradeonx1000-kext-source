# solofull.sh TAG LEDGER TRIALS NAN INTERP KIND  : 4 parallel solo runs (Sstok Rreal Rcopy Rrot_) of a full head ledger
# KIND gld|glprog ; INTERP 0|gld|glprog (nargs file)
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
TAG=$1; LED=$2; TR=$3; NAN=$4; INT=$5; KIND=$6; O=d_solo/$TAG; mkdir -p $O
case $KIND in
 gld) ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$HOME/rung3/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed;;
 glprog) ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; HD=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib;;
esac
LEN=`echo $ST | awk '{print length($0)}'`; D=$PWD/d_solo/img_$KIND; mkdir -p $D
NL=`echo $D | awk -v l=$LEN '{print l-length($0)-1}'`
CN=`awk -v n=$NL 'BEGIN{s="";for(i=0;i<n;i++)s=s "c";print s}'`; RN=`awk -v n=$NL 'BEGIN{s="";for(i=0;i<n;i++)s=s "r";print s}'`
[ -f $D/$CN ] || cp $ST $D/$CN; [ -f $D/$RN ] || cp $HD $D/$RN
CPY=$D/$CN; RB=$D/$RN
echo "stock md5 `md5 -q $ST` copy `md5 -q $CPY` rebuilt `md5 -q $RB` pathlen stock=$LEN copy=`echo $CPY | awk '{print length($0)}'` reb=`echo $RB | awk '{print length($0)}'`" > $O/images.txt
cp $LED $O/real.tsv
awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' $O/real.tsv > $O/copy.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){split(r[i],f,"\t");f[4]=o[i%n+1];print f[1],f[2],f[3],f[4],f[5],f[6],f[7]}}' $O/copy.tsv > $O/rot.body
(grep '^#' $O/copy.tsv; grep -v '^#' $O/rot.body) > $O/rotd.tsv; rm $O/rot.body
# same-length ledger names: real copy rotd; same-length out tags
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
export FNFUZZ_SOLO_OTHER=$ST,$RB
run() { tag=$1; w=$2; led=$3; img=$4
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_Fsolo3 ledger=$O/$led out=$O/$tag.out (F solo full $TAG SOLO=$w $tag trials $TR nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  FNFUZZ_SOLO=$w FNFUZZ_TRIALLOG=$PWD/$O/$tag.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_Fsolo3 $O/$led $ST $img $TR > $O/$tag.out 2> $O/$tag.err
  echo "$TAG $tag rc $? `grep -a '^fnfuzz:' $O/$tag.out | cut -c1-110`" >> $O/summary.txt; }
run Sstok S real.tsv $RB &
run Rreal R real.tsv $RB &
run Rcopy R copy.tsv $CPY &
run Rrot_ R rotd.tsv $CPY &
wait
echo "$TAG DONE `date`" >> $O/summary.txt
