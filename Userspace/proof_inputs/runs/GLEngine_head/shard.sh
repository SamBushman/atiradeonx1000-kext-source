#!/bin/sh
# shard.sh N - GLEngine head, 60 trials/row: fnfuzz_cov coverage run + stock-copy control + rotated control over one shard of the COVERED-LOW-TRIALS rows (fork H, Dec 15)
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; C=$P/cov; O=$P/gl60; N=$1; L=$O/s$N.tsv; T=60
S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; BL=$C/gl_blocks.tsv
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $L > $O/s${N}_same.tsv
python3 - $L $O/s${N}_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
note() { echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=$1 ledger=$2 trials=$T out=$3 (fork H GLEngine 60-trial shard $N)" >> $U/inflight.txt; }
rm -f $O/s${N}_covout.txt
note fnfuzz_cov $L $O/s${N}_cov.out
env $ENV FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/s${N}_covout.txt FNFUZZ_TRIALLOG=$O/s${N}_cov.trials $C/fnfuzz_cov $L $S $I $T > $O/s${N}_cov.out 2> $O/s${N}_cov.err; echo $? > $O/s${N}_cov.rc
note fnfuzz_F344b $O/s${N}_same.tsv $O/s${N}_same.out
env $ENV FNFUZZ_TRIALLOG=$O/s${N}_same.trials $U/fnf_F/fnfuzz_F344b $O/s${N}_same.tsv $S $P/gl/stockcopy $T > $O/s${N}_same.out 2> $O/s${N}_same.err; echo $? > $O/s${N}_same.rc
note fnfuzz_F344b $O/s${N}_rot.tsv $O/s${N}_rot.out
env $ENV FNFUZZ_TRIALLOG=$O/s${N}_rot.trials $U/fnf_F/fnfuzz_F344b $O/s${N}_rot.tsv $S $I $T > $O/s${N}_rot.out 2> $O/s${N}_rot.err; echo $? > $O/s${N}_rot.rc
touch $O/s$N.done
