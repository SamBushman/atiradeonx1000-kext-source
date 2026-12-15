#!/bin/sh
# whole imp3 (186 rows, 200 trials) with the Dec 7 recipe (nargs table), two lanes: default profile + gleng_import_nargs2.tsv, and the graph profile; row 99 (_evaluateImageUnits, hangs F344b #343) is skipped here (@0,99 and @100,86)
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
G="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=3000000"
D="FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000"
r() { n=$1; f=$2; shift 2
 ( env "$@" FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $O/imp3.tsv $S $I 200 "$f" > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
 q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/imp3.tsv rows=$f trials=200 out=$O/$n.out err=$O/$n.err (g324 imp3 recipe $n)" >> $U/inflight.txt; wait $q
 echo "`date +%T` $n rc=`cat $O/$n.rc` DIFF=`grep -cF 'DIFF ' $O/$n.out` $(grep -h '^fnfuzz:' $O/$n.out | cut -c1-130)" >> $O/recipe_result.txt; }
( r rd_a @0,99 $D; r rd_b @100,86 $D ) &
( r rg_a @0,99 $G; r rg_b @100,86 $G ) &
wait; echo "`date +%T` RECIPE DONE" >> $O/recipe_result.txt
