#!/bin/sh
# gleng_imp3_rerun.sh TAG IMAGE LEDGERDIR [TRIALS=100]  (fork G, Dec 18; run ON the G5): the imp3 (import interposer) stage of gleng_head_rerun.sh as its own parent, with the identity gate, a CPU watchdog and, for BOTH profiles (default, graph), head + stock-copy control + rotated control.
# Same environment as H's imp3_chain.sh recipe. Output $HOME/rung3/gleng_rerun_<TAG>_imp3/.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; TAG=${1:?tag}; I=${2:?image}; D=${3:?ledgerdir}; T=${4:-100}
O=$U/gleng_rerun_${TAG}_imp3; mkdir -p $O; S=$U/gleng_fz/GLEngine_stockcopy; Z=$U/gleng_fz
cp $S $O/stockcopy; md5 -q $S > $O/stock_md5.txt; md5 -q $I > $O/image_md5.txt; sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
$HOME/rung3/gld59/image_identity $S $I gliAttachDrawable > $O/identity.txt 2>&1 || { echo "INVALID: image identity gate failed" | tee $O/INVALID; exit 3; }
LED=$D/imp3_head_${TAG}.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $LED > $O/imp3_same.tsv
python3 - $LED $O/imp3_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
wd() { P=$1; while kill -0 $P 2>/dev/null; do ps -axww -o pid,ppid,time | awk -v p=$P '$2==p && $3 ~ /^[0-9]+:[0-9][0-9]\./ {split($3,a,":"); if (a[1]*60+a[2] >= 12) print $1}' | while read c; do echo "$(date +%T) killed child $c of $P" >> $O/watchdog.log; kill $c; done; sleep 4; done; }
echo "$(date '+%b %d %H:%M:%S') pid=$$ gleng_imp3_rerun $TAG trials=$T out=$O (fork G)" >> $U/inflight.txt
for PR in default graph; do
  [ $PR = default ] && PF= || PF=graph
  for L in head same rot; do
    case $L in head) TS=$LED; IM=$I;; same) TS=$O/imp3_same.tsv; IM=$O/stockcopy;; rot) TS=$O/imp3_rot.tsv; IM=$I;; esac
    env FNFUZZ_PROFILE=$PF FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$D/data_addrs_${TAG}.tsv FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $TS $S $IM $T > $O/imp3_${PR}_$L.out 2> $O/imp3_${PR}_$L.err & P=$!; wd $P; wait $P; echo $? > $O/imp3_${PR}_$L.rc
  done
done
touch $O/all.done
