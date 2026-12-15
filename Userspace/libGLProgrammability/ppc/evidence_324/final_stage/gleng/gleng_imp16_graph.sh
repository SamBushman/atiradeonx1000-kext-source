#!/bin/sh
# the 16 imp3 DIFF rows with the Dec 7 graph recipe (gleng_imp3_graph.sh: graph profile, gleng_import_nargs2.tsv, graph spec), F344b, alarm 3 s: control stock vs byte copy, then real; and the default profile WITH the nargs table
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
G="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=3000000"
D="FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000"
r() { n=$1; led=$2; img=$3; shift 3
 ( env "$@" FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $led $S $img 200 "" > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
 q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$led trials=200 out=$O/$n.out err=$O/$n.err (g324 imp16 $n)" >> $U/inflight.txt; wait $q
 echo "`date +%T` $n rc=`cat $O/$n.rc` DIFF=`grep -cF 'DIFF ' $O/$n.out` $(grep -h '^fnfuzz:' $O/$n.out | cut -c1-120)" >> $O/imp16_result.txt; }
r g16_ctl $O/imp3_16_ctl.tsv $Z/GLEngine_stockcopy2 $G
r g16 $O/imp3_16.tsv $I $G
r d16 $O/imp3_16.tsv $I $D
