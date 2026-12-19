#!/bin/sh
# run_ea270_cov_v1.sh (fork G, Dec 18): stock-side coverage of Block__dtor_ea270 (106, H's 19 true-extent blocks cov/dlist_blocks.tsv) on the head353 image: the SAME run as run_ea270_v1.sh head (spec gld_operand_v3.spec, DListNode__clear stubbed), 100 trials.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_ea270_cov; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt
export FNFUZZ_COVBLOCKS=$D/cov/dlist_blocks.tsv; rm -f $O/covout.txt
env FNFUZZ_STUBFN="193fb4=1ace94:0" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_operand_v3.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVOUT=$O/covout.txt $B out_ea270/head.tsv $S $N 100 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
touch $O/all.done
