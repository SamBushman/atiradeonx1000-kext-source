# run_g1.sh KIND TRIALS NAN INTERP SPEC TAG : in-process real / sc / rot for the rows of led_KIND.tsv under graph spec SPEC (fork G). Max 2 jobs at once: real+sc first, then rot.
ulimit -u 280
cd $HOME/rung3/g181_g1 || exit 1
K=$1; TR=$2; NAN=$3; INT=$4; SPEC=$5; TAG=$6; O=out_$TAG; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GBIMG:-$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib}; SC=$HOME/rung3/fnf_F/d_ctl/stock_copy.dylib
[ -n "$ROTONLY" ] || cp led_$K.tsv $O/real.tsv
awk -F'\t' 'BEGIN{OFS="\t"} {$4=$3; print}' $O/real.tsv > $O/sc.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){nf=split(r[i],f,"\t");f[4]=o[i%n+1];line=f[1];for(j=2;j<=nf;j++)line=line "\t" f[j];print line}}' $O/real.tsv > $O/rot.body
(grep '^#' $O/real.tsv; grep -v '^#' $O/rot.body) > $O/rot.tsv; rm $O/rot.body
echo "stock md5 `md5 -q $ST` copy `md5 -q $SC` rebuilt `md5 -q $GB`" > $O/images.txt
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/$SPEC
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_$INT.tsv; fi
FZ=$HOME/rung3/fnf_F/fnfuzz_F343
run() { tag=$1; led=$2; img=$3; dat=$4
  FNFUZZ_DATA=$PWD/$dat FNFUZZ_TRIALLOG=$PWD/$O/$tag.trials FNFUZZ_TRIALLOG_EVERY=20 $FZ $O/$led $ST $img $TR > $O/$tag.out 2> $O/$tag.err
  echo "$TAG $tag rc $? `grep -a '^fnfuzz:' $O/$tag.out | cut -c1-110`" >> $O/summary.txt; }
if [ -z "$ROTONLY" ]; then
run real real.tsv $GB data_glp2_b7.tsv &
run sc sc.tsv $SC data_glp2_b7sc.tsv &
wait
fi
run rot rot.tsv $GB data_glp2_b7.tsv
echo "$TAG DONE `date`" >> $O/summary.txt
