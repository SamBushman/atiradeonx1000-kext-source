# rot60.sh TAG NAN INTERP : wait until the tag's real groups are finished (GROUPS DONE in summary.txt), then run the rotated control on all rows not yet having >=60 rot trials with N=60 (rot_all60.tsv); output rot3.out (appended). Rows listed in rot_rerun.txt afterwards = rot showed 0 differences (decided by verdict step).
ulimit -u 280
cd $HOME/rung3/fnf_F/d_inproc/$1 || exit 1
awk '$4==0{print $1}' p_sc.txt | cat - skip_pat.txt | sort -u > skip_final.txt
while ! grep -q "GROUPS DONE" summary.txt; do sleep 120; done
cat rot.out rot2.out rot3.out 2>/dev/null | grep -a '^AT\|^DT' | awk '{n=$2; t=$4; if (!((n,t) in s)) {s[n,t]=1; c[n]++}} END{for(n in c) print n, c[n]}' > cnt60_rot.txt
(grep '^#' rot.tsv; grep -v '^#' rot.tsv | awk -F'\t' 'NR==FNR{s[$1]=1;next} !($2 in s)' skip_final.txt - | awk -F'\t' -v C=cnt60_rot.txt 'BEGIN{while((getline l<C)>0){split(l,b," "); D[b[1]]=b[2]}} !(($2 in D) && D[$2]>=60)') > rot_all60.tsv
cd $HOME/rung3/fnf_F; O=d_inproc/$1; NAN=$2; INT=$3
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
if [ "$INT" != 0 ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_$INT.tsv; fi
echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_F343 ledger=$O/rot_all60.tsv out=$O/rot3.out (F in-process rotated control N=60 $1 nan=$NAN interp=$INT ALARM_US=3000000)" >> $HOME/rung3/inflight.txt
FNFUZZ_TRIALLOG=$PWD/$O/rot60.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_F343 $O/rot_all60.tsv $ST $GB 60 >> $O/rot3.out 2>> $O/rot3.err
echo "$1 rot60 rc $?" >> $O/summary.txt
