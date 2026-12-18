# nt30.sh : the 30 rz rows whose names are >=96 chars (cand_t.name[96] silently dropped them). Rows renamed N<id>_<first 60 chars>; real/sc/rot(rot1 within the 30)/rot7 (shift 7 within the 30), N=150, in parallel
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
O=d_inproc/ip_glprogb7_rz; LST=$1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
N=150
ids=$(cat $LST | tr '\n' ' ')
# $LST holds ids; build the subset with renamed rows
awk -F'\t' -v L="$ids" 'BEGIN{n=split(L,a," ");for(i=1;i<=n;i++)S[a[i]]=1} /^#/{print;next} ($1 in S){n2++; nm="N" $1 "_" substr($2,1,60); $2=nm; print}' OFS='\t' $O/real.tsv > $O/nt30_real.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(sh=1;sh<=7;sh+=6){f=(sh==1)?"rot":"rot7"; for(i=1;i<=n;i++){nf=split(r[i],q,"\t");q[4]=o[(i+sh-1)%n+1];l=q[1];for(j=2;j<=nf;j++)l=l "\t" q[j];print l > ("'$O'/nt30_" f ".tsv")}}}' $O/nt30_real.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3;print}' $O/nt30_real.tsv > $O/nt30_sc.tsv
for f in rot rot7; do (grep '^#' $O/nt30_real.tsv; ) > /dev/null; done
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
for m in real sc rot rot7; do
  case $m in sc) img=$SC;; *) img=$GB;; esac
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/nt30_$m.tsv out=$O/nt30_$m.out (F in-process rz no-trials 30 rows renamed, $m N=$N)" >> $HOME/rung3/inflight.txt
  ( FNFUZZ_TRIALLOG=$PWD/$O/nt30_$m.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/nt30_$m.tsv $ST $img $N > $O/nt30_$m.out 2> $O/nt30_$m.err; echo "nt30_$m rc $?" >> $O/summary.txt ) &
done
wait
