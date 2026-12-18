#!/bin/sh
# gleng_filtered_controls.sh STAGEDIR LABEL LEDGER IMAGE SHPID [THEN_SCRIPT args...]   (fork G, Dec 18; run ON the G5, backgrounded)
# Waits for STAGEDIR/LABEL_head.rc (the head stage of a gleng_head_rerun.sh / gleng_ctx30_rerun.sh run), then kills that run's `sh` (SHPID) and the control child it just started, by PID
# (the running script is NOT edited), and runs the same-copy and rotated controls ONLY on the rows whose head result is informative: rows that are not UNINF/DIFF/ND/nondeterministic in LABEL_head.out
# (UNINF = every trial a signal in both images, DIFF = already a difference, neither can close). 100 trials, CPU watchdog, identity gate (the same image/stockcopy as the head stage). Row lists and counts are written to STAGEDIR.
# Then, when THEN_SCRIPT is given, it is run in this slot (parent cap): e.g. gleng_imp3_rerun.sh after ctx30.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$1; L=$2; LED=$3; I=$4; SHP=$5; shift 5; Z=$U/gleng_fz; S=$Z/GLEngine_stockcopy; T=100
while [ ! -f $O/${L}_head.rc ]; do sleep 5; done
kill $SHP 2>/dev/null; sleep 1; for c in $(ps -axww -o pid,ppid | awk -v p=$SHP '$2==p{print $1}'); do kill $c; done; sleep 2
$HOME/rung3/gld59/image_identity $S $I gliAttachDrawable > $O/identity_controls.txt 2>&1 || { echo "INVALID: identity gate" > $O/INVALID_controls; exit 3; }
grep -a "^UNINF\|^DIFF\|^ND" $O/${L}_head.out | awk '{print $2}' | sort -u > $O/${L}_excluded_names.txt
awk -F'\t' 'NR==FNR{x[$1]=1; next} /^#/{print; next} !($2 in x){print}' $O/${L}_excluded_names.txt $LED > $O/${L}_informative.tsv
echo "$(date '+%H:%M:%S') ${L}: ledger rows $(grep -vc '^#' $LED), excluded (UNINF/DIFF/ND) $(wc -l < $O/${L}_excluded_names.txt), controls run on $(grep -vc '^#' $O/${L}_informative.tsv)" > $O/${L}_filter_counts.txt
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $O/${L}_informative.tsv > $O/${L}_same.tsv
python3 - $O/${L}_informative.tsv $O/${L}_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
rm -f $O/${L}_same.out $O/${L}_rot.out
wd() { P=$1; while kill -0 $P 2>/dev/null; do ps -axww -o pid,ppid,time | awk -v p=$P '$2==p && $3 ~ /^[0-9]+:[0-9][0-9]\./ {split($3,a,":"); if (a[1]*60+a[2] >= 12) print $1}' | while read c; do echo "$(date +%T) killed child $c of $P" >> $O/watchdog.log; kill $c; done; sleep 4; done; }
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
cp -f $S $O/stockcopy 2>/dev/null
echo "$(date '+%b %d %H:%M:%S') pid=$$ gleng_filtered_controls $L out=$O (fork G)" >> $U/inflight.txt
env $ENV FNFUZZ_TRIALLOG=$O/${L}_same.trials $U/fnf_F/fnfuzz_F344b $O/${L}_same.tsv $S $O/stockcopy $T > $O/${L}_same.out 2> $O/${L}_same.err & P=$!; wd $P; wait $P; echo $? > $O/${L}_same.rc
env $ENV FNFUZZ_TRIALLOG=$O/${L}_rot.trials $U/fnf_F/fnfuzz_F344b $O/${L}_rot.tsv $S $I $T > $O/${L}_rot.out 2> $O/${L}_rot.err & P=$!; wd $P; wait $P; echo $? > $O/${L}_rot.rc
touch $O/${L}_controls.done
[ -n "$1" ] && exec "$@"
