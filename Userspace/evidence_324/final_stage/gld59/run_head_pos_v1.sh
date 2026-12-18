#!/bin/sh
# run_head_pos_v1.sh (fork G, Dec 18, #353): POSITIVE control for the nn NULL-this run: the same cov10 batch (MAPZERO_ALL + PAGE0DIGEST, gld_nullthis_v1.spec, 200 trials) on the HEAD image (no null test) for the 5 deleting dtors 41/43/45/47/49: must DIFF on the NULL trials.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_head_pos; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt
(head -1 gld59_head.tsv; grep -aE "^(41|43|45|47|49)	" gld59_head.tsv) > $O/head.tsv
env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $O/head.tsv $S $H 200 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc; touch $O/all.done
