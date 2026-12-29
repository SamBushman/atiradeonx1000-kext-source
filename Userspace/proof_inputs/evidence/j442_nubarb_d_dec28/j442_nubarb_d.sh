export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; H=$U/fnf_F/h7; D=$H/rr12; W=$H/nb442
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
mkdir -p $W
echo "$(date "+%b %d %H:%M:%S") pid=$$ j442 H: _glVertexAttrib4NubARB_Exec typed D rerun (j433d typed it i; exact2 need is d: generator reverse check refused it), rotfixi rr12 ledger/blocks rows NubARB + partner _glIndexi_Exec (rotfixi.map), 100 trials, equal-length-tag pair nba/nbb" >> $U/inflight.txt
awk -F'\t' '/^#anchor/||$2=="_glVertexAttrib4NubARB_Exec"||$2=="_glIndexi_Exec"' $D/rotfixi_x2.tsv > $W/ledger0.tsv
RETNEED=$U/fnf_F/ret_need_exact2.tsv python3 $U/fnf_F/retchk.py $W/ledger0.tsv GLEngine --fix $W/ledger.tsv >> $U/inflight.txt 2>&1
awk -F'\t' '$1==21||$1==4' $D/rotfixi_b.tsv > $W/blocks.tsv
printf '_glVertexAttrib4NubARB_Exec\t_glIndexi_Exec\n_glIndexi_Exec\t_glVertexAttrib4NubARB_Exec\n' > $W/rot.map
for T in h7_f442_nba h7_f442_nbb; do
  sh gleng_pt_rotmap_legs.sh $T $I $W/ledger.tsv $W/blocks.tsv 100 $W/rot.map > $T.log 2>&1
done
echo "$(date "+%b %d %H:%M:%S") j442 done" >> $U/inflight.txt
