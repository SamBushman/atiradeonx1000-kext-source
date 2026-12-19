#!/bin/sh
# run_operand_v2_v1.sh (fork G, Dec 18): directed Arena__free row (193cc0/nn 1aad6c) for the unhit blocks 193cec,193cfc (last==ptr path): spec gld_operand_v2.spec (Arena2: +0x14 = self, +8 = self+0x20, +0x28 = 1, arg1 = arg0). head (nn) + coverage, same-copy (stock anchor), rot (partner Arena__allocZeroed head), 100 trials.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_operand_v2; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'
printf "$A"'104\tArena__free\t193cc0\t1aad6c\t88\tpnnn\ti\n' > $O/head.tsv
printf "$AS"'104\tArena__free\t193cc0\t193cc0\t88\tpnnn\ti\n' > $O/same.tsv
printf "$A"'104\tArena__free\t193cc0\t1ab12c\t88\tpnnn\ti\n' > $O/rot.tsv
export FNFUZZ_COVBLOCKS=$D/cov/operand_blocks.tsv
for L in head same rot; do case $L in same) I=$O/stockcopy2;; *) I=$N;; esac; rm -f $O/covout_$L.txt
  env FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_operand_v2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVOUT=$O/covout_$L.txt FNFUZZ_TRIALLOG=$O/$L.trials $B $O/$L.tsv $S $I 100 > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done; touch $O/all.done
