export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/vert
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $W/ledger_vertex_A.tsv)" = 48e55838a3ce59772b052d078a0e837e ] || { echo wrong-ledger; exit 1; }
[ "$(md5 -q $W/blocks_vertex.tsv)" = 89d44e94d5b63c29b90a7580461e517d ] || { echo wrong-blocks; exit 1; }
[ "$(md5 -q $W/vertex_ctx.spec)" = 7c6760c682d03a928dbdd8e7cf7f397a ] || { echo wrong-spec; exit 1; }
export FNFUZZ_ARENA_KB=256
need_arena $W/ledger_vertex_A.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j463_vertexA H: typed-d Vertex Exec x9 (ledger A) ledger 48e55838a3ce59772b052d078a0e837e blocks 89d44e94d5b63c29b90a7580461e517d spec 7c6760c682d03a928dbdd8e7cf7f397a, graph mode no LISTCTX, ARENA_KB=256, 300 trials, repeat b" >> $U/inflight.txt
export IMG=$I
sh $U/fnf_F/retchk.sh $W/ledger_vertex_A.tsv GLEngine > $W/retchk_f463.out 2>&1 || { tail -2 $W/retchk_f463.out >> $U/inflight.txt; exit 1; }
tail -2 $W/retchk_f463.out >> $U/inflight.txt
for T in h7_f463_va h7_f463_vb; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger_vertex_A.tsv $W/blocks_vertex.tsv $W/vertex_ctx.spec next 300 > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j463_vertexA done" >> $U/inflight.txt
