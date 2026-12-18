#!/bin/sh
# gleng_head_rerun.sh TAG IMAGE LEDGERDIR [TRIALS=100] [SET=changed|all]   (run ON the G5, one fnfuzz at a time; needs the G5 to be free of other fuzz/GL jobs)
# Re-establishes the GLEngine differential on a NEW head image (text moved: every closure proved on the old image is void): per ledger (plain27, ctx30) the three runs of H's scale_gleng.sh -
# stock-copy control (rebuilt column = stock column, image = byte copy of stock), rotated-offset control (rebuilt addresses shifted by one row, image = head), head run - plus the imp3 interposer ledger
# (default + graph profile, H's imp3_chain.sh settings).  LEDGERDIR holds <ledger>_<TAG>[_changed].tsv made by gleng_ledger_retarget.py from the new nm.  SET=changed runs only the rows whose
# instruction stream differs between the old head and the new image (Tools/userspace/image_stream_diff.py), the priority list; SET=all the full row set.  Output $HOME/rung3/gleng_rerun_<TAG>/.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; TAG=${1:?tag}; I=${2:?image}; D=${3:?ledgerdir}; T=${4:-100}; SET=${5:-changed}
O=$U/gleng_rerun_${TAG}_$SET; mkdir -p $O; C=$U/proof_h/cov; S=$U/gleng_fz/GLEngine_stockcopy; Z=$U/gleng_fz; SFX=""; [ $SET = changed ] && SFX="_changed"
cp $S $O/stockcopy; md5 -q $S > $O/stock_md5.txt; md5 -q $I > $O/image_md5.txt; sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
# identity gate (Dec 18): the rebuilt side must be a different mapping whose memory text is its own file (not the stock, not a copy of it); abort + INVALID otherwise
$HOME/rung3/gld59/image_identity $S $I gliAttachDrawable > $O/identity.txt 2>&1 || { echo "INVALID: image identity gate failed, see $O/identity.txt" | tee $O/INVALID; exit 3; }
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
for L in plain27 ctx30; do
  LED=$D/${L}_${TAG}${SFX}.tsv; BL=$C/gl_blocks.tsv; [ $L = ctx30 ] && BL=$C/gl_blocks_ctx30.tsv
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
  echo "$(date '+%b %d %H:%M:%S') pid=$$ gleng_head_rerun $L $TAG $SET trials=$T out=$O (fork G)" >> $U/inflight.txt
  rm -f $O/${L}_covout.txt
  env $ENV FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/${L}_covout.txt FNFUZZ_TRIALLOG=$O/${L}_head.trials $C/fnfuzz_cov $LED $Z/GLEngine_stockcopy $I $T > $O/${L}_head.out 2> $O/${L}_head.err; echo $? > $O/${L}_head.rc
  env $ENV FNFUZZ_TRIALLOG=$O/${L}_same.trials $U/fnf_F/fnfuzz_F344b $O/${L}_same.tsv $Z/GLEngine_stockcopy $O/stockcopy $T > $O/${L}_same.out 2> $O/${L}_same.err; echo $? > $O/${L}_same.rc
  env $ENV FNFUZZ_TRIALLOG=$O/${L}_rot.trials $U/fnf_F/fnfuzz_F344b $O/${L}_rot.tsv $Z/GLEngine_stockcopy $I $T > $O/${L}_rot.out 2> $O/${L}_rot.err; echo $? > $O/${L}_rot.rc
done
# imp3 (import interposer): default then graph profile (H's imp3_chain.sh recipe; data addresses for the new image: data_addrs_${TAG}.tsv in LEDGERDIR)
for PR in default graph; do
  [ $PR = default ] && PF= || PF=graph
  FNFUZZ_PROFILE=$PF FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$D/data_addrs_${TAG}.tsv FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $D/imp3_head_${TAG}${SFX}.tsv $Z/GLEngine_stockcopy $I $T > $O/imp3_$PR.out 2> $O/imp3_$PR.err; echo $? > $O/imp3_$PR.rc
done
touch $O/all.done
