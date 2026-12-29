export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/drawe2
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_drawelem_v.tsv)" = 35b2956a22c558a56f24e6588a4a140f ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_drawelem_v.tsv)" = 9b2ea86445f3264b17665c18bc8b4a03 ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/drawelem_ctx.spec)" = befcb4c2987b28699c6185ea5cc8049a ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_drawelem_v.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j462_drawelem_v2 H: typed-v NUMERIC-ONLY DrawElements IMM/VAR/CVA with G's partners (never strict) ledger 35b2956a22c558a56f24e6588a4a140f blocks 9b2ea86445f3264b17665c18bc8b4a03 spec befcb4c2987b28699c6185ea5cc8049a, graph mode no LISTCTX, ARENA_KB=256, 300 trials, repeat b" >> $U/inflight.txt
export IMG=$I
awk -F"\t" 'BEGIN{OFS="\t"} /^#/{print;next}{if($7=="v")$7="i";print}' $W/ledger_drawelem_v.tsv > $W/ledger_addr_i.tsv; sh $U/fnf_F/retchk.sh $W/ledger_addr_i.tsv GLEngine > $W/retchk_f462.out 2>&1 || { tail -2 $W/retchk_f462.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk_f462.out >> $U/inflight.txt
for T in h7_f462_va h7_f462_vb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_drawelem_v.tsv $W/blocks_drawelem_v.tsv $W/drawelem_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j462_drawelem_v2 done" >> $U/inflight.txt
