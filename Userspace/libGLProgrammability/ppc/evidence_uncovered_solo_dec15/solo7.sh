# solo5.sh STAGE LEDGERBASE TRIALS NAN   -> 4 solo runs (S, Rreal, Rcopy, Rrot), identical-length argv
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
STG=$1; LB=$2; TR=$3; NAN=$4; G=d_ctl/gcopy; O=d_ctl/solo7; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
HD=$HOME/rung3/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
CPY=$PWD/$G/$(awk 'BEGIN{s="";for(i=0;i<25;i++)s=s "c";print s}'); RB=$PWD/$G/$(awk 'BEGIN{s="";for(i=0;i<25;i++)s=s "r";print s}')
[ -f $RB ] || cp $HD $RB
cp $G/$LB.real $O/${STG}_real.tsv; cp $G/$LB.copy $O/${STG}_copy.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){split(r[i],f,"\t");f[4]=o[i%n+1];print f[1],f[2],f[3],f[4],f[5],f[6],f[7]}}' $O/${STG}_copy.tsv > $O/${STG}_rotd.body; (grep '^#' $O/${STG}_copy.tsv; cat $O/${STG}_rotd.body) > $O/${STG}_rotd.tsv; rm $O/${STG}_rotd.body
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$NAN" = 1 ] && export FNFUZZ_NANMODE=1
run() { tag=$1; w=$2; led=$3; img=$4
  echo "`date +%b\ %e\ %T` pid=$$ bin=fnfuzz_Fsolo2 ledger=$O/$led out=$O/${STG}_$tag.out (SOLO=$w $tag, same-length image paths, trials $TR, ALARM_US=3000000, nan=$NAN)" >> $HOME/rung3/inflight.txt
  FNFUZZ_SOLO=$w FNFUZZ_SOLO_OTHER=$ST,$RB FNFUZZ_TRIALLOG=$PWD/$O/${STG}_$tag.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_Fsolo2 $O/$led $ST $img $TR > $O/${STG}_$tag.out 2> $O/${STG}_$tag.err
  echo "${STG}_$tag rc $? `grep -a '^fnfuzz:' $O/${STG}_$tag.out | cut -c1-110`" >> $O/summary.txt; }
run Sstok S ${STG}_real.tsv $RB
run Rreal R ${STG}_real.tsv $RB
run Rcopy R ${STG}_copy.tsv $CPY
run Rrot_ R ${STG}_rotd.tsv $CPY
echo "${STG} DONE `date`" >> $O/summary.txt
