#!/bin/sh
# stock vs byte copy of the stock on the 4 recipe DIFF rows, both profiles (default+nargs, graph), 200 trials, alarm 3 s, F344b
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; FZ=$U/fnf_F/fnfuzz_F344b
N='_gleClearPipelineProgram|_glePPParse|_glLinkProgramARB_Exec|_gleSeparableFilter2D'
grep -E "^#|^[0-9]+	($N)	" $O/imp3.tsv | awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' > $O/imp3_4_ctl.tsv
G="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=3000000"
D="FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000"
r() { n=$1; shift
 ( env "$@" FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $O/imp3_4_ctl.tsv $S $Z/GLEngine_stockcopy2 200 "" > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
 q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/imp3_4_ctl.tsv trials=200 out=$O/$n.out err=$O/$n.err (g324 4-row byte-copy control $n)" >> $U/inflight.txt; wait $q
 echo "`date +%T` $n rc=`cat $O/$n.rc` DIFF=`grep -cF 'DIFF ' $O/$n.out` $(grep -h '^fnfuzz:' $O/$n.out | cut -c1-110)" >> $O/ctl4_result.txt; }
r c4_d $D
r c4_g $G
