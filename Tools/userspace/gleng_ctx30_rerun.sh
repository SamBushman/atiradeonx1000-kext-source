#!/bin/sh
# gleng_ctx30_rerun.sh TAG IMAGE LEDGERDIR [TRIALS=100]  (fork G, Dec 18; run ON the G5): only the ctx30 stage of gleng_head_rerun.sh (head with coverage, stock-copy control, rotated control), as its own fnfuzz parent, with the identity gate and a CPU watchdog
# (a trial child of this parent with >= 12 s CPU is killed by PID and logged: SIGALRM did not stop a spinning trial once on plain27 row 1177). Output $HOME/rung3/gleng_rerun_<TAG>_ctx30/.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; TAG=${1:?tag}; I=${2:?image}; D=${3:?ledgerdir}; T=${4:-100}
O=$U/gleng_rerun_${TAG}_ctx30; mkdir -p $O; C=$U/proof_h/cov; S=$U/gleng_fz/GLEngine_stockcopy; Z=$U/gleng_fz
cp $S $O/stockcopy; md5 -q $S > $O/stock_md5.txt; md5 -q $I > $O/image_md5.txt; sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
$HOME/rung3/gld59/image_identity $S $I gliAttachDrawable > $O/identity.txt 2>&1 || { echo "INVALID: image identity gate failed" | tee $O/INVALID; exit 3; }
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
L=ctx30; LED=$D/${L}_${TAG}.tsv; BL=$C/gl_blocks_ctx30.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $LED > $O/${L}_same.tsv
python3 - $LED $O/${L}_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
wd() { P=$1; W=$2; while kill -0 $P 2>/dev/null; do ps -axww -o pid,ppid,time | awk -v p=$P '$2==p && $3 ~ /^[0-9]+:[0-9][0-9]\./ {split($3,a,":"); if (a[1]*60+a[2] >= 12) print $1}' | while read c; do echo "$(date +%T) killed child $c of $P" >> $O/watchdog.log; kill $c; done; sleep 4; done; }
echo "$(date '+%b %d %H:%M:%S') pid=$$ gleng_ctx30_rerun $TAG trials=$T out=$O (fork G)" >> $U/inflight.txt
rm -f $O/${L}_covout.txt
env $ENV FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/${L}_covout.txt FNFUZZ_TRIALLOG=$O/${L}_head.trials $C/fnfuzz_cov $LED $S $I $T > $O/${L}_head.out 2> $O/${L}_head.err & P=$!; wd $P; wait $P; echo $? > $O/${L}_head.rc
env $ENV FNFUZZ_TRIALLOG=$O/${L}_same.trials $U/fnf_F/fnfuzz_F344b $O/${L}_same.tsv $S $O/stockcopy $T > $O/${L}_same.out 2> $O/${L}_same.err & P=$!; wd $P; wait $P; echo $? > $O/${L}_same.rc
env $ENV FNFUZZ_TRIALLOG=$O/${L}_rot.trials $U/fnf_F/fnfuzz_F344b $O/${L}_rot.tsv $S $I $T > $O/${L}_rot.out 2> $O/${L}_rot.err & P=$!; wd $P; wait $P; echo $? > $O/${L}_rot.rc
touch $O/all.done
