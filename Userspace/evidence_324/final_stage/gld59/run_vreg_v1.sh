#!/bin/sh
# run_vreg_v1.sh (fork G, Dec 18): VRegInfo__ctor_12379c with the real Arena__alloc (193e18 is VERIFIED-DIFFERENTIAL) in both images; head/same/rot, 300 trials. Waits for run_block_v1 (parent cap).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_vreg; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while [ ! -f $D/out_block/all.done ]; do sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cp $S $O/stockcopy2
for L in head same rot; do case $L in same) I=$O/stockcopy2;; *) I=$H;; esac
  env FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_vreg_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $D/vr_$L.tsv $S $I 300 > $O/v.$L.out 2> $O/v.$L.err; echo $? > $O/v.$L.rc; done
touch $O/all.done
