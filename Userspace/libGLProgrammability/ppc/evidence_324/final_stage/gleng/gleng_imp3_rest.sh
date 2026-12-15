#!/bin/sh
# imp3 rest: (a) function id 103 (_evaluateImageUnits, row 99) alone, (b) rows @100,86. F344b, ALARM_US 3000000, TRIALLOG every 20, ulimit 280.
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $U/gleng_fz; export PATH=/usr/local/bin:$PATH
STOCK=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
run() { n=$1; f=$2
 ( env FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $O/imp3.tsv $STOCK $I 200 $f > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
 q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/imp3.tsv rows=$f trials=200 out=$O/$n.out err=$O/$n.err (g324 GLEngine imp3 $n)" >> $U/inflight.txt; wait $q
 echo "`date +%T` $n rc=`cat $O/$n.rc` DIFF=`grep -cF 'DIFF ' $O/$n.out`" >> $O/result.txt; }
run imp3_103 _evaluateImageUnits
run imp3_rest @100,86
echo "`date +%T` IMP3 REST DONE" >> $O/result.txt
