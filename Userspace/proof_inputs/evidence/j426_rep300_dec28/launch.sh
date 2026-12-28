export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
cd $HOME/rung3/gleng_pt || exit 1; H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3; G=$H/g411
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $G/spec46.spec)" = 61dd5bb529ea0f4947fc58f56d5cdb15 ] || { echo wrong-spec; exit 1; }
[ "$(md5 -q $G/ledger_13.tsv)" = 2ead5a7aac4bbb37d6625abf9f946393 ] || { echo wrong-ledger; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j426 G spec46 61dd5bb5 spec46 ledger, 300-trial repeat of the 13 credited j408 rows (coordinator Dec 28 margin rule: RotateX_Comp rot both-normal 18 in j411); adds: 300-trial same-spec re-measure of rot both-normal for RotateX_Comp and the 12 other j408 rows (fork H)" >> $U/inflight.txt
export IMG=$I FNFUZZ_ARENA_KB=256
sh $U/fnf_F/retchk.sh $G/ledger_13.tsv GLEngine || exit 1
sh gleng_pt_spec_nolc_legs.sh h7_f426_s13r300 $I $G/ledger_13.tsv $G/blocks_13.tsv $G/spec46.spec next 300 > h7_f426_s13r300.log 2>&1
echo "$(date "+%b %d %H:%M:%S") j426 done" >> $U/inflight.txt
