export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/drawe
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_drawelem.tsv)" = ca9bf0f99b2b89d58fab4e0a957b1f57 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_drawelem.tsv)" = bee351a312d8bbafd8d7327b33ac41d9 ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/drawelem_ctx.spec)" = befcb4c2987b28699c6185ea5cc8049a ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_drawelem.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j453 H: G's _glDrawElements_{IMM,VBO,VAR,CVA,STD,Exec} + _glDrawElementArrayAPPLE_Exec (G 077ebbd59): ledger ca9bf0f9 blocks bee351a3 spec drawelem_ctx befcb4c2, graph mode no LISTCTX, ARENA_KB=256, 300 trials, equal-length tags 453a/b, head 6a22a35c" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_drawelem.tsv GLEngine > $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f453_ea h7_f453_eb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_drawelem.tsv $W/blocks_drawelem.tsv $W/drawelem_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j453 done" >> $U/inflight.txt
