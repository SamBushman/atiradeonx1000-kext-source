#!/bin/sh
# post_c2.sh - fork H, Dec 15: after ctx30 c2 finishes (keeps <=4 jobs): (a) rotated control with new partners for the 17 ctx30 c1 rows, (b) imp3 stock-copy and rotated controls, default and graph (200 trials)
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
U=$HOME/rung3; Z=$U/gleng_fz; P=$U/proof_h; O=$P/imp3; G=$P/gl60x
I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; ST=$Z/GLEngine_stockcopy; CP=$Z/GLEngine_stockcopy2
while [ ! -f $G/c2.done ]; do sleep 60; done
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_F344b ledger=$G/rot17c.tsv trials=60 (fork H new-partner rotated control c1 rows)" >> $U/inflight.txt
FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $G/rot17c.tsv $ST $I 60 > $G/rot17c.out 2> $G/rot17c.err; echo $? > $G/rot17c.rc; touch $G/rot17c.done
cd $Z
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $O/imp3_head.tsv > $O/imp3_same.tsv
awk -F'\t' 'BEGIN{OFS="\t"} {print $1,$2,$2}' $Z/data_addrs_f7ee837fgh.tsv > $O/data_addrs_stockcopy.tsv
python3 $G/mkrot.py $O/imp3_head.tsv $O/imp3_rot.tsv
COMMON="FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000"
for PR in default graph; do
 [ $PR = default ] && PF= || PF=graph
 echo "$(date '+%b %d %H:%M:%S') pid=$$ imp3 $PR controls (fork H)" >> $U/inflight.txt
 env $COMMON FNFUZZ_PROFILE=$PF FNFUZZ_DATA=$O/data_addrs_stockcopy.tsv ./fnfuzz_gs85 $O/imp3_same.tsv $ST $CP 200 > $O/${PR}_same.out 2>&1; echo $? > $O/${PR}_same.rc
 env $COMMON FNFUZZ_PROFILE=$PF FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv ./fnfuzz_gs85 $O/imp3_rot.tsv $ST $I 200 > $O/${PR}_rot.out 2>&1; echo $? > $O/${PR}_rot.rc
done
touch $O/ctl.done
