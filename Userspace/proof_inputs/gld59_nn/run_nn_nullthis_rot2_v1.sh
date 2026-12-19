#!/bin/sh
# run_nn_nullthis_rot2_v1.sh (fork G, Dec 18, #353): re-run of the ROTATED control for the nn NULL-this row with partners whose stores DIFFER (H's partner rule): the earlier rot used another deleting dtor
# (same vtable store + free tail) and did not discriminate (0 differ). Partners here are the non-deleting dtors (no Arena__free tail, different size): 41->48, 43->46, 45->40, 47->42, 49->44 (nn addrs 1c44e0, 1c4470, 1c40c0, 1c4110, 1c4400).
# Same batch as run_nn_nullthis_v1.sh (cov10, MAPZERO_ALL, PAGE0DIGEST, gld_nullthis_v1.spec, 200 trials) on the nn image; the rot control is VALID only if it DIFFs.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nn_nullthis_rot2; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt
printf '#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n41\tLoopRegister__deleting_dtor\t1d7c18\t1c44e0\t72\tpnnn\ti\n43\tLoopIndexedSet__deleting_dtor\t1d7c94\t1c4470\t72\tpnnn\ti\n45\tLoopIndexedConstSet__deleting_dtor\t1d8134\t1c40c0\t88\tpnnn\ti\n47\tLoopIndexedInputSet__deleting_dtor\t1d81d0\t1c4110\t88\tpnnn\ti\n49\tLoopIndexedOutputSet__deleting_dtor\t1d826c\t1c4400\t88\tpnnn\ti\n' > $O/rot2.tsv
env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/rot2.trials $B $O/rot2.tsv $S $N 200 > $O/rot2.out 2> $O/rot2.err; echo $? > $O/rot2.rc; touch $O/all.done
