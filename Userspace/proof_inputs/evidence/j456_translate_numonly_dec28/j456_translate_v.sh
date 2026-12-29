export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/trans
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_translate_v.tsv)" = 43bb57ef5de7d604913e92c16834b603 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_translate_v.tsv)" = 96f5cb7766ad6da693a354352f4525e2 ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/translate_ctx.spec)" = 018264a291ae2b9500e9439fba3f720d ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_translate_v.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j456 H: G's _glDrawRangeElements_{VBO,VAR,CVA,plain}_Exec typed-v NUMERIC-ONLY run for RUC routing (coordinator ruling Dec 28; same ledger/spec as j452, ret column v, never strict): ledger f680eff9 blocks 3e0a59b5 spec drawrange_ctx2 f423c3d5, graph mode no LISTCTX, ARENA_KB=256, 300 trials, equal-length tags 456a/b, head 6a22a35c" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_translate.tsv GLEngine > $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }  # addrchk on the typed-i ledger (v ledger would be refused by exact2 by design)
tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f456_va h7_f456_vb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_translate_v.tsv $W/blocks_translate.tsv $W/translate_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j456 done" >> $U/inflight.txt
