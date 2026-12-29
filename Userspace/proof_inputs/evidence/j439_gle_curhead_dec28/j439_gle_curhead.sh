export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/c439
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger.tsv)" = 945772a4af4f13859bef1f7c5e2fd2fa ] || { echo wrong-ledger; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j439 H: G's corrected 30-row current-head GLEngine ledger (gleng_current_head_retyped_ledger.tsv 945772a4, blocks from G lead_s.tsv, 30 rows typed i, 15 with inferred pc) native, plain LISTCTX real legs, head 6a22a35c, 100 trials, equal-length tags c439a/c439b (D43 repeat)" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger.tsv GLEngine > $W/retchk.out 2>&1; tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f439_ca h7_f439_cb; do
  sh gleng_pt_real_legs.sh $T $I $W/ledger.tsv $W/blocks.tsv 100 > $T.log 2>&1
done
echo "$(date "+%b %d %H:%M:%S") j439 done" >> $U/inflight.txt
