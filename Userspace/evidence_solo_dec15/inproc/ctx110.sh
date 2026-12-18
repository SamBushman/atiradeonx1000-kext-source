# ctx110.sh : ctx row 110 (name >=96 chars, dropped by the loader) + rows 111,112 as rot partners; renamed C<id>_<60 chars>; real/sc/rot N=150, sequential, queued behind nt30b
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
O=d_inproc/ip_glprogb7_ctx; RZ=d_inproc/ip_glprogb7_rz
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
until grep -aq "nt30_rot7 rerun rc" $RZ/summary.txt; do sleep 20; done
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next} ($1==110||$1==111||$1==112){$2="C" $1 "_" substr($2,1,60); print}' $O/real.tsv > $O/c110_real.tsv
(grep '^#' $O/c110_real.tsv; awk -F'\t' 'BEGIN{OFS="\t"} /^#/{next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){nf=split(r[i],q,"\t");q[4]=o[i%n+1];l=q[1];for(j=2;j<=nf;j++)l=l "\t" q[j];print l}}' $O/c110_real.tsv) > $O/c110_rot.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3;print}' $O/c110_real.tsv > $O/c110_sc.tsv
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
for m in real sc rot; do
  case $m in sc) img=$SC;; *) img=$GB;; esac
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/c110_$m.tsv out=$O/c110_$m.out (F ctx row 110 renamed + 111,112 partners, $m N=150)" >> $HOME/rung3/inflight.txt
  FNFUZZ_TRIALLOG=$PWD/$O/c110_$m.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/c110_$m.tsv $ST $img 150 > $O/c110_$m.out 2> $O/c110_$m.err; echo "c110_$m rc $?" >> $O/summary.txt
done
