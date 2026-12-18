#!/bin/sh
# gld59_run.sh [TRIALS=100]  (fork G, G5): the 50 COUNT-MATCH GLDriver functions (stock has a symbol, head holds them anonymous) run stock-vs-head-piece with controls.
# ledgers gld59_{head,same,rot}.tsv in $HOME/rung3/gld59/ ; stock = proof_h/stockcopy_gld (md5 must be 5d63b5e3), head = swap_head/head/gld_ATIRadeonX1000GLDriver (bb5744bd)
ulimit -u 280; T=${1:-100}; U=$HOME/rung3; D=$U/gld59; O=$D/out; mkdir -p $O; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/fnf_F/fnfuzz_F344b
md5 -q $S > $O/stock_md5.txt; md5 -q $H > $O/head_md5.txt; cp $S $O/stockcopy2
# identity gate (Dec 18): abort + INVALID unless the head image is its own file mapped separately from the stock and its text differs from the stock text
$U/gld59/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo "INVALID: image identity gate failed, see $O/identity.txt" | tee $O/INVALID; exit 3; }
ENVV="FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20"
for L in head same rot; do
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  case $L in head) I=$H;; same) I=$O/stockcopy2;; rot) I=$H;; esac
  echo "$(date '+%b %d %H:%M:%S') pid=$$ gld59 $L start" >> $U/inflight.txt
  env $ENVV FNFUZZ_TRIALLOG=$O/$L.trials $B $D/gld59_$L.tsv $S $I $T > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done
touch $O/all.done
