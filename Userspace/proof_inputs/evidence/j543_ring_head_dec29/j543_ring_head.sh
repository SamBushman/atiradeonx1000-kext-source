export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/ring543
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
export FNFUZZ_ARENA_KB=256 IMG=$I
L=$W/ledger_rotring_d3.tsv; B=$W/blocks_rotring_d3.tsv
[ "$(md5 -q $L)" = 3b447d333aae47e0ff39291bdc7a804c ] && [ "$(md5 -q $B)" = 1127d14740afd88177f7c1f98d0b3117 ] || { echo "$(date "+%b %d %H:%M:%S") j543 wrong-input" >> $U/inflight.txt; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j543 H: coordinator PRIORITY: native plain typed-d rot-ring a/b on head 6a22a35c, G e053e34ef ledger_rotring_d3 3b447d33 blocks 1127d147 (credit only 46100/46102), no spec, 300 trials, deployed binaries" >> $U/inflight.txt
for X in a b; do T=h7_f543_ring_d_$X; [ -f $T/DONE ] || sh gleng_pt_real_nolc_legs.sh $T $I $L $B 300 < /dev/null > $T.log 2>&1; done
echo "$(date "+%b %d %H:%M:%S") j543 plain head done" >> $U/inflight.txt
