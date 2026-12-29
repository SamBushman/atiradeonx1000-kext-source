export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/misc
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_misc.tsv)" = 368e02371e39768bc6721bde10760320 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_misc.tsv)" = 0f3a67250f09baf6d3dd48c06efdbf5d ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/misc_exec_ctx.spec)" = 84f5a44c2d416dc67f2160fa4f4a6448 ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_misc.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j458 H: G misc Exec rows (36f9b79e0): WindowPos3d/3dv/3fv, FlushRender, ProgramLocalParameter4fvARB/4fARB/4dARB/4dvARB, ConvolutionParameterfv: ledger 368e0237 blocks 0f3a6725 spec misc_exec_ctx 84f5a44c, graph mode no LISTCTX, ARENA_KB=256, 300 trials, equal-length tags 458a/b, head 6a22a35c" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_misc.tsv GLEngine > $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f458_ma h7_f458_mb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_misc.tsv $W/blocks_misc.tsv $W/misc_exec_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j458 done" >> $U/inflight.txt
