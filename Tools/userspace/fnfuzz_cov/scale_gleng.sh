#!/bin/sh
# scale_gleng.sh LEDGER(plain27|ctx30) TRIALS - GLEngine head: coverage run over ALL rows + per-row controls (stock-copy, rotated). fork H proof ledger, Dec 15
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; C=$U/proof_h/cov; O=$U/proof_h/gl; mkdir -p $O; cd $C
L=$1; T=$2; LED=$O/$L.tsv; cp $U/wi_g324/f7ee837fgh/$L.tsv $LED
S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; [ -f $O/stockcopy ] || cp $S $O/stockcopy
BL=$C/gl_blocks.tsv; [ $L = ctx30 ] && BL=$C/gl_blocks_ctx30.tsv
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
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
note() { echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=$1 ledger=$2 trials=$T out=$3 (fork H GLEngine scale $L)" >> $U/inflight.txt; }
rm -f $O/${L}_covout.txt
note fnfuzz_cov $LED $O/${L}_cov.out
env $ENV FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/${L}_covout.txt FNFUZZ_TRIALLOG=$O/${L}_cov.trials $C/fnfuzz_cov $LED $S $I $T > $O/${L}_cov.out 2> $O/${L}_cov.err; echo $? > $O/${L}_cov.rc
note fnfuzz_F344b $O/${L}_same.tsv $O/${L}_same.out
env $ENV FNFUZZ_TRIALLOG=$O/${L}_same.trials $U/fnf_F/fnfuzz_F344b $O/${L}_same.tsv $S $O/stockcopy $T > $O/${L}_same.out 2> $O/${L}_same.err; echo $? > $O/${L}_same.rc
note fnfuzz_F344b $O/${L}_rot.tsv $O/${L}_rot.out
env $ENV FNFUZZ_TRIALLOG=$O/${L}_rot.trials $U/fnf_F/fnfuzz_F344b $O/${L}_rot.tsv $S $I $T > $O/${L}_rot.out 2> $O/${L}_rot.err; echo $? > $O/${L}_rot.rc
touch $O/${L}.done
