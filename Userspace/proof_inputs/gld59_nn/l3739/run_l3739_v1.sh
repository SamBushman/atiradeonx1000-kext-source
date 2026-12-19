#!/bin/sh
# run_l3739_v1.sh (fork G, Dec 18, #353): (1) coverage of the NULL-this runs for 37/39 on the head353 image with the ea270 stub values 0 and 1 (H's true-extent blocks l3739_blocks.tsv), same batch as run_nn_nullthis2_v1.sh (gld_nullthis_v1.spec, 200 trials, MAPZERO_ALL);
# (2) the REAL Block__dtor_ea270/DListNode__clear run (gld_nullthis_v2.spec, no stubs) with controls: head, same-copy (stock anchor), rot (partners = LoopFooter/LoopHeader plain dtors, nn 1be150 / 1be0d0), head-image positive control; (3) variant a2 of DListNode__clear (discriminating rot).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_l3739; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'; AH='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b810\n'
RW="DYLD_BIND_AT_LAUNCH=1 FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000"
printf "$A"'37\tLoopHeader__deleting_dtor\t1cdfd8\t1be0e0\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be160\t104\tpnnn\ti\n' > $O/nn.tsv
printf "$AS"'37\tLoopHeader__deleting_dtor\t1cdfd8\t1cdfd8\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1ce064\t104\tpnnn\ti\n' > $O/same.tsv
printf "$A"'37\tLoopHeader__deleting_dtor\t1cdfd8\t1be150\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be0d0\t104\tpnnn\ti\n' > $O/rot.tsv
printf "$AH"'37\tLoopHeader__deleting_dtor\t1cdfd8\t1be620\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be670\t104\tpnnn\ti\n' > $O/headimg.tsv
printf '37\t1cdfd8,1cdfe0,1ce008,1ce010,1ce02c\n39\t1ce064,1ce06c,1ce094,1ce09c,1ce0b8\n' > $O/l3739_blocks.tsv
# (1) coverage, stub values 0/1
for V in 0 1; do rm -f $O/covout_stub$V.txt
  env $RW FNFUZZ_STUBFN="ea270=fd710:$V" FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_COVBLOCKS=$O/l3739_blocks.tsv FNFUZZ_COVOUT=$O/covout_stub$V.txt $B $O/nn.tsv $S $N 200 > $O/stub$V.out 2> $O/stub$V.err; echo $? > $O/stub$V.rc; done
# (2) real ea270
for L in nn same rot headimg; do case $L in same) I=$O/stockcopy2;; headimg) I=$H;; *) I=$N;; esac; rm -f $O/covout_real_$L.txt
  env $RW FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v2.spec FNFUZZ_COVBLOCKS=$O/l3739_blocks.tsv FNFUZZ_COVOUT=$O/covout_real_$L.txt $B $O/$L.tsv $S $I 200 > $O/real.$L.out 2> $O/real.$L.err; echo $? > $O/real.$L.rc; done
# (3) DListNode__clear empty-list variant with discriminating rot
printf "$A"'107\tDListNode__clear\t193fb4\t1ace94\t104\tpnnn\ti\n100\tIRInst__getOperandRecord\t1054ec\t118db0\t168\tpnnn\ti\n' > $O/a2.head.tsv
printf "$AS"'107\tDListNode__clear\t193fb4\t193fb4\t104\tpnnn\ti\n100\tIRInst__getOperandRecord\t1054ec\t1054ec\t168\tpnnn\ti\n' > $O/a2.same.tsv
printf "$A"'107\tDListNode__clear\t193fb4\t118db0\t104\tpnnn\ti\n100\tIRInst__getOperandRecord\t1054ec\t1ace94\t168\tpnnn\ti\n' > $O/a2.rot.tsv
for L in head same rot; do case $L in same) I=$O/stockcopy2;; *) I=$N;; esac; rm -f $O/covout_a2_$L.txt
  env FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_dlist_a2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/dlist_blocks.tsv FNFUZZ_COVOUT=$O/covout_a2_$L.txt $B $O/a2.$L.tsv $S $I 100 > $O/a2.$L.out 2> $O/a2.$L.err; echo $? > $O/a2.$L.rc; done
touch $O/all.done
