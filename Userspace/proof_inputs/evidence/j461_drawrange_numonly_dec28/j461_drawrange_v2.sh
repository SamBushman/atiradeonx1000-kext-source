export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/drawr2
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_drawrange_v.tsv)" = 4c35ead52383325994379cb8415bef80 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_drawrange_v.tsv)" = 3e0a59b5331c1a2365e5cf830ce8c80a ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/drawrange_ctx2.spec)" = f423c3d5077b51edf1a791817d97e6ee ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_drawrange_v.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j461_drawrange_v2 H: typed-v NUMERIC-ONLY DrawRange x4 with G's behaviour-differing rot partners (ruc_numeric_only, never strict) ledger 4c35ead52383325994379cb8415bef80 blocks 3e0a59b5331c1a2365e5cf830ce8c80a spec f423c3d5077b51edf1a791817d97e6ee, graph mode no LISTCTX, ARENA_KB=256, 300 trials, repeat b" >> $U/inflight.txt
export IMG=$I
awk -F"\t" 'BEGIN{OFS="\t"} /^#/{print;next}{if($7=="v")$7="i";print}' $W/ledger_drawrange_v.tsv > $W/ledger_addr_i.tsv; sh $U/fnf_F/retchk.sh $W/ledger_addr_i.tsv GLEngine > $W/retchk_f461.out 2>&1 || { tail -2 $W/retchk_f461.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk_f461.out >> $U/inflight.txt
for T in h7_f461_va h7_f461_vb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_drawrange_v.tsv $W/blocks_drawrange_v.tsv $W/drawrange_ctx2.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j461_drawrange_v2 done" >> $U/inflight.txt
