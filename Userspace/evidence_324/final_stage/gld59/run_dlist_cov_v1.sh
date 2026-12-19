#!/bin/sh
# run_dlist_v1.sh (fork G, Dec 18): DListNode__clear (193fb4 / nn 1ace94) and its callee DList__initSentinel (193fa4 / nn 1ab200) on the head353 image: variant a = empty list, variant b = two embedded nodes with a no-op virtual callback (gs_nop, identical in both images). 100 trials, head / same-copy (stock anchor) / rot (heads swapped between the two rows), identity gate, cov10 (+ coverage when cov/dlist_blocks.tsv exists).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_dlist_cov; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'
printf "$A"'107\tDListNode__clear\t193fb4\t1ace94\t104\tpnnn\ti\n108\tDList__initSentinel\t193fa4\t1ab200\t16\tpnnn\ti\n' > $O/head.tsv
printf "$AS"'107\tDListNode__clear\t193fb4\t193fb4\t104\tpnnn\ti\n108\tDList__initSentinel\t193fa4\t193fa4\t16\tpnnn\ti\n' > $O/same.tsv
printf "$A"'107\tDListNode__clear\t193fb4\t1ab200\t104\tpnnn\ti\n108\tDList__initSentinel\t193fa4\t1ace94\t16\tpnnn\ti\n' > $O/rot.tsv
[ -f $D/cov/dlist_blocks.tsv ] && export FNFUZZ_COVBLOCKS=$D/cov/dlist_blocks.tsv
for V in a b; do for L in head same rot; do case $L in same) I=$O/stockcopy2;; *) I=$N;; esac; rm -f $O/covout_$V$L.txt
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_dlist_$V.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVOUT=$O/covout_$V$L.txt FNFUZZ_TRIALLOG=$O/$V.$L.trials $B $O/$L.tsv $S $I 100 > $O/$V.$L.out 2> $O/$V.$L.err; echo $? > $O/$V.$L.rc
done; done; touch $O/all.done
