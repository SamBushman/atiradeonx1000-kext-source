#!/bin/sh
# the 7 imaging rows on the fixed image gleng_8998cb83gc (4-arg glgConvertType), Dec 7 graph recipe + default profile with nargs, F344b, alarm 3 s; head image on the same rows for reference
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; I=$U/gleng_8998cb83gc/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
nm $I > $O/fix.nm
python3 gleng_ledger_retarget.py gl1ec1_imp3_n25.tsv $O/fix.nm > $O/imp3_fix.tsv 2> $O/imp3_fix.retarget.err
N='_CopySourceSubImageToTexture|_gleImagingUnpackData|_gleImagingPackData|_gleConvolutionFilter1D|_gleConvolutionFilter2D|_gleSeparableFilter2D|_gleGenerateMipmapData'
grep -E "^#|^[0-9]+	($N)	" $O/imp3_fix.tsv > $O/imp3_fix7.tsv
echo "fix7 rows `grep -vc '^#' $O/imp3_fix7.tsv`" >> $O/fix7_result.txt
python3 gleng_data_addrs.py 2>/dev/null; 
G="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=3000000"
D="FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000"
r() { n=$1; led=$2; img=$3; shift 3
 ( env "$@" FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $led $S $img 200 "" > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
 q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$led trials=200 out=$O/$n.out err=$O/$n.err (g324 fix7 $n)" >> $U/inflight.txt; wait $q
 echo "`date +%T` $n rc=`cat $O/$n.rc` DIFF=`grep -cF 'DIFF ' $O/$n.out` $(grep -h '^fnfuzz:' $O/$n.out | cut -c1-120)" >> $O/fix7_result.txt; }
r fix7_g $O/imp3_fix7.tsv $I $G
r fix7_d $O/imp3_fix7.tsv $I $D
