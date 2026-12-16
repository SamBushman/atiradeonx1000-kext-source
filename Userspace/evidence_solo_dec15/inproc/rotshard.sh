# rotshard.sh TAG NSLICE NAN INTERP : rotated control N=60 for rows with <60 rot trials (rot.out rot2.out rot3.out), split round-robin into NSLICE parallel jobs; outputs rot4_sK.out
ulimit -u 280
cd $HOME/rung3/fnf_F/d_inproc/$1 || exit 1
NS=$2; NAN=$3; INT=$4
awk '$4==0{print $1}' p_sc.txt | cat - skip_pat.txt | sort -u > skip_final.txt
cat rot.out rot2.out rot3.out 2>/dev/null | grep -a '^AT\|^DT' | awk '{n=$2; t=$4; if (!((n,t) in s)) {s[n,t]=1; c[n]++}} END{for(n in c) print n, c[n]}' > cnt60_rot.txt
(grep '^#' rot.tsv; grep -v '^#' rot.tsv | awk -F'\t' -v C=cnt60_rot.txt -v SK=skip_final.txt 'BEGIN{while((getline l<C)>0){split(l,b," "); D[b[1]]=b[2]} while((getline l<SK)>0) S[l]=1} !($2 in S) && !(($2 in D) && D[$2]>=60)') > rot_all60b.tsv
echo "$1 rot rows to run: `grep -vc '^#' rot_all60b.tsv`"
k=0; while [ $k -lt $NS ]; do (grep '^#' rot_all60b.tsv; grep -v '^#' rot_all60b.tsv | awk -v k=$k -v n=$NS '(NR-1)%n==k') > rot_s$k.tsv; k=`expr $k + 1`; done
cd $HOME/rung3/fnf_F; O=d_inproc/$1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
k=0; while [ $k -lt $NS ]; do
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/rot_s$k.tsv out=$O/rot4_s$k.out (F in-process rotated control N=60 slice $k/$NS $1 nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
  ( FNFUZZ_TRIALLOG=$PWD/$O/rot4_s$k.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/rot_s$k.tsv $ST $GB 60 > $O/rot4_s$k.out 2> $O/rot4_s$k.err; echo "$1 rot4 slice $k rc $?" >> $O/summary.txt ) &
  k=`expr $k + 1`
done
wait
echo "$1 ROT4 DONE `date`" >> $O/summary.txt
