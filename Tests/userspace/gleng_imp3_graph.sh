#!/bin/sh
# gleng_imp3_graph.sh IMG  (run ON the G5, detached) - the GLEngine interposer differential with the GRAPH profile (Nov 12 recipe, EVIDENCE_fnfuzz.md "interposer re-run with fnfuzz_gs41"), Dec 7 follow-up.
# Inputs: ~/rung3/wi_dec07/IMG/imp3.tsv (ledger retargeted by name), data_addrs_IMG.tsv (gleng_data_addrs.py for this image), gleng_import_nargs2.tsv, gleng_graph_spec.txt, harness fnfuzz_gs85.
# Stages: graph 200 trials (all rows); mismatch control FNFUZZ_IMPORT_CTL=malloc 20 trials (must show DIFFs in malloc-using functions). Output ~/rung3/wi_dec07/IMG/graph/.
IMG=${1:?img}; U=$HOME/rung3; Z=$U/gleng_fz; I=$U/gleng_$IMG/gleng_link/GLEngine_rebuilt; O=$U/wi_dec07/$IMG/graph; mkdir -p $O; cd $Z
export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH
STOCK=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
L=$U/wi_dec07/$IMG/imp3.tsv
( while :; do sh $Z/rotate_crashlogs.sh 20 wig_$IMG >> $O/rotate.log 2>&1; sleep 120; done ) &
RP=$!; echo $RP > $O/rotate.pid
md5 $L $Z/gleng_import_nargs2.tsv $Z/gleng_graph_spec.txt $Z/data_addrs_$IMG.tsv $Z/fnfuzz_gs85 $I > $O/inputs.md5
COMMON="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_$IMG.tsv"
echo "`date +%H:%M:%S` start graph" >> $O/result.txt
env $COMMON ./fnfuzz_gs85 $L $STOCK $I 200 > $O/graph.out 2>&1; touch $O/graph.done
{ echo "== graph"; grep -E "^DIFF|differ|RESULT" $O/graph.out | tail -n 60; } >> $O/result.txt
echo "`date +%H:%M:%S` start control" >> $O/result.txt
env $COMMON FNFUZZ_IMPORT_CTL=malloc ./fnfuzz_gs85 $L $STOCK $I 20 > $O/ctl_malloc.out 2>&1; touch $O/ctl.done
{ echo "== control malloc"; grep -E "^DIFF|differ|RESULT" $O/ctl_malloc.out | tail -n 30; } >> $O/result.txt
echo "`date +%H:%M:%S` ALL DONE" >> $O/result.txt
kill $RP
