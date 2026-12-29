export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; W=$U/fnf_F/h7/plain537
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
export FNFUZZ_ARENA_KB=256 IMG=$I
L=$W/ledger_gleng_plain_d2_headfix.tsv; B=$W/blocks_gleng_plain_d2.tsv
[ "$(md5 -q $L)" = 59c27e8e45e1213b96f7d44f1d26a8bd ] && [ "$(md5 -q $B)" = 49e399e62e1b47df2748f68e6b5dbd07 ] || { echo "$(date "+%b %d %H:%M:%S") j537 wrong-input" >> $U/inflight.txt; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j537 H: coordinator PRIORITY: native plain typed-d a/b on head 6a22a35c for _glTexGeni_Comp, _gleLightExponentPow (G ledger e9beb967 with head addresses corrected to b1f10/eec40 -> 59c27e8e, blocks 49e399e6), no spec, 300 trials, gleng_pt_real_nolc_legs.sh" >> $U/inflight.txt
for X in a b; do T=h7_f537_plainhf_d_$X; [ -f $T/DONE ] || sh gleng_pt_real_nolc_legs.sh $T $I $L $B 300 < /dev/null > $T.log 2>&1; done
echo "$(date "+%b %d %H:%M:%S") j537 plain head done" >> $U/inflight.txt
