export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/misc2
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_misc_wp_i.tsv)" = e74a2f5e6b7a346e07db487cec4a7811 ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_misc.tsv)" = 0f3a67250f09baf6d3dd48c06efdbf5d ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/misc_exec_ctx4.spec)" = 214f8fbed5c45a7efdf4136f4e7a2152 ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_misc_wp_i.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j467_misc_wp_i H: G misc v2 run A: WindowPos3d/3dv/3fv typed-i (shows the r3 DT, condition b), partners ElementArrayAPPLE/DrawElements/DrawRangeElements ledger e74a2f5e6b7a346e07db487cec4a7811 blocks 0f3a67250f09baf6d3dd48c06efdbf5d spec 214f8fbed5c45a7efdf4136f4e7a2152, graph mode no LISTCTX, ARENA_KB=256, 300 trials, repeat b" >> $U/inflight.txt
export IMG=$I
RL=$W/ledger_misc_wp_i.tsv
sh $U/fnf_F/retchk.sh $RL GLEngine > $W/retchk_f467.out 2>&1 || { tail -2 $W/retchk_f467.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk_f467.out >> $U/inflight.txt
for T in h7_f467_va h7_f467_vb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_misc_wp_i.tsv $W/blocks_misc.tsv $W/misc_exec_ctx4.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j467_misc_wp_i done" >> $U/inflight.txt
