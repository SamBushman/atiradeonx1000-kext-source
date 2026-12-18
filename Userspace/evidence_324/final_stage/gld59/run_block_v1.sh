#!/bin/sh
# run_block_v1.sh (fork G, Dec 18): Block__ctor_e9f00 with callees DListNode__init(1940a8=1ab8b0) Block__initVectors(e8a08=fac20) Block__createEntryExitInsts(e8938=fab70) Program__allocateBitSetIndex(e8124=fa230) stubbed identically; 4 values x head/same/rot; 100 trials; waits for parent cap (<3).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_block; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while [ ! -f $D/out_ctor/g3_same_rerun.done ]; do sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cp $S $O/stockcopy2
for V in 0 1 0x50001000 0x50004f40 '*Blk'; do for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="1940a8=1940a8:$V,e8a08=e8a08:$V,e8938=e8938:$V,e8124=e8124:$V";; *) I=$H; ST="1940a8=1ab8b0:$V,e8a08=fac20:$V,e8938=fab70:$V,e8124=fa230:$V";; esac
  [ "$L" = rot ] && ST="1940a8=1ab8b0:$V,e8a08=fac20:$V,e8938=fab70:$V,e8124=fa230:$V"
  N=$(echo $V | tr -d '*')
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_block_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $D/blk_$L.tsv $S $I 100 > $O/b.$N.$L.out 2> $O/b.$N.$L.err; echo $? > $O/b.$N.$L.rc
done; done; touch $O/all.done
