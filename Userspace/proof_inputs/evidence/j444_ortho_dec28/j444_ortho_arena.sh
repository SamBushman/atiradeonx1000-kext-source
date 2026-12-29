export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
export FNFUZZ_ARENA_KB=320
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; H=$U/fnf_F/h7; D=$H/led2277; W=$H/or440
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
mkdir -p $W
awk -F'\t' '/^#anchor/||$2=="_glOrtho_Exec"||$2=="_glPNTrianglesiATIX_Exec"' $D/gle277_02_x2.tsv > $W/ledger.tsv
awk -F'\t' '$1==22117||$1==22061' $D/b277_02.tsv > $W/blocks.tsv
echo "$(date "+%b %d %H:%M:%S") pid=$$ j444 H: _glOrtho_Exec more-trials pair rerun with FNFUZZ_ARENA_KB=320 (j440 hit pool exhaustion, st=99, no evidence) (300 trials, equal-length tags or440a/b; G audit: rot both-normal 20 lines = 10 distinct trials) ledger = anchor+Ortho+PNTrianglesiATIX partner, spec fam_gleng_exec_02 seedoff 78ae0 nolc, head 6a22a35c" >> $U/inflight.txt
for T in h7_f444_oa h7_f444_ob; do
  sh gleng_pt_spec_nolc_legs.sh $T $I $W/ledger.tsv $W/blocks.tsv $H/famF27/fam_gleng_exec_02.spec 78ae0 300 > $T.log 2>&1
done
echo "$(date "+%b %d %H:%M:%S") j444 done" >> $U/inflight.txt
