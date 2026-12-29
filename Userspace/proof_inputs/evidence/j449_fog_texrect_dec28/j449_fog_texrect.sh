export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/fogtr
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_fog_texrect.tsv)" = 6b94bf9e958e08ef03e8622eb84ce40f ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_fog_texrect.tsv)" = 78e0cedfab9512e7143b44013d4705b2 ] || { echo wrong-blocks; exit 1; }
need_arena $W/ledger_fog_texrect.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j449 H: G's _gleFogExp2 (typed d) + _gleSetEnable_TEXTURE_RECTANGLE_EXT (typed i), ledger 6b94bf9e blocks 78e0cedf (G 7d3e84190), plain mode (no spec), each the other's rot partner, 600 trials, equal-length tags 449a/b, head 6a22a35c" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_fog_texrect.tsv GLEngine > $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f449_fa h7_f449_fb; do
  sh gleng_pt_real_legs.sh $T $I $W/ledger_fog_texrect.tsv $W/blocks_fog_texrect.tsv 600 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j449 done" >> $U/inflight.txt
