#!/bin/sh
# run_nullthis2_ctl_v1.sh (fork G, Dec 18, #353): controls for the nn NULL-this row 37/39 (LoopHeader/LoopFooter deleting dtors): (a) positive control on the HEAD image bb5744bd (no NULL test; rows head 1be620/1be670, callee ea270 stub fde40), must DIFF;
# (b) rot2 on the nn image with differing-stores partners: 37 -> LoopFooter__dtor (nn 1be150), 39 -> LoopHeader__dtor (nn 1be0d0) (plain dtors: no ea270 call, no free tail). Stub values 0 and 1, 200 trials, cov10 MAPZERO_ALL + PAGE0DIGEST, gld_nullthis_v1.spec, identity gates.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nullthis2_ctl; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity_head.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity_nn.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $H > $O/head_md5.txt; md5 -q $N > $O/nn_md5.txt
printf '#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b810\n37\tLoopHeader__deleting_dtor\t1cdfd8\t1be620\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be670\t104\tpnnn\ti\n' > $O/head.tsv
printf '#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n37\tLoopHeader__deleting_dtor\t1cdfd8\t1be150\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be0d0\t104\tpnnn\ti\n' > $O/rot2.tsv
for V in 0 1; do
  env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_STUBFN="ea270=fde40:$V" FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $O/head.tsv $S $H 200 > $O/$V.head.out 2> $O/$V.head.err; echo $? > $O/$V.head.rc
  env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_STUBFN="ea270=fd710:$V" FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $O/rot2.tsv $S $N 200 > $O/$V.rot2.out 2> $O/$V.rot2.err; echo $? > $O/$V.rot2.rc
done; touch $O/all.done
