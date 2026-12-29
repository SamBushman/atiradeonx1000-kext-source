export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/trans
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_translate.tsv)" = 54b3b464974e60d0fb45aef2d87d9a79 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_translate.tsv)" = 96f5cb7766ad6da693a354352f4525e2 ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/translate_ctx.spec)" = 018264a291ae2b9500e9439fba3f720d ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_translate.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j454 H: G's _glTranslate_Exec ctx-spec native run (336519d85): ledger 54b3b464 blocks 96f5cb77 spec translate_ctx 018264a2, graph mode no LISTCTX, ARENA_KB=256, 300 trials, equal-length tags 454a/b, head 6a22a35c; credit _glTranslate_Exec only (partner _glFlushRender_Exec)" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_translate.tsv GLEngine > $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f454_ta h7_f454_tb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_translate.tsv $W/blocks_translate.tsv $W/translate_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j454 done" >> $U/inflight.txt
