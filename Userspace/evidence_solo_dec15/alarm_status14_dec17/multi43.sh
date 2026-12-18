# multi.sh TAG LISTFILE NAME N NAN INTERP MODES : subset ledgers (rows named in LISTFILE) and runs MODES (any of real sc rot rot43) at N trials sequentially; outputs d_inproc/TAG/NAME_<mode>.out
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
TAG=$1; LST=$2; NM=$3; N=$4; NAN=$5; INT=$6; MODES=$7; O=d_inproc/$TAG
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
sub() { src=$1; dst=$2; (grep '^#' $src; grep -v '^#' $src | awk -F'\t' -v L=$LST 'BEGIN{while((getline l<L)>0) S[l]=1} ($2 in S)') > $dst; }
# rot43: rebuilt offsets of the FULL real ledger shifted by 17 rows, then subset
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){nf=split(r[i],f,"\t");f[4]=o[(i+42)%n+1];line=f[1];for(j=2;j<=nf;j++)line=line "\t" f[j];print line}}' $O/real.tsv > $O/rot43_full.tsv
sub $O/real.tsv $O/${NM}_real.tsv; sub $O/sc.tsv $O/${NM}_sc.tsv; sub $O/rot.tsv $O/${NM}_rot.tsv; sub $O/rot43_full.tsv $O/${NM}_rot43.tsv
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
for m in $MODES; do
  case $m in sc) img=$SC;; *) img=$GB;; esac
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/${NM}_$m.tsv out=$O/${NM}_$m.out (F in-process $TAG $NM $m N=$N rows `grep -vc '^#' $O/${NM}_$m.tsv` nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  FNFUZZ_TRIALLOG=$PWD/$O/${NM}_$m.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/${NM}_$m.tsv $ST $img $N > $O/${NM}_$m.out 2> $O/${NM}_$m.err
  echo "$TAG ${NM}_$m rc $?" >> $O/summary.txt
done
