#!/bin/sh
# run_operand_cov_v1.sh (fork G, Dec 18): stock-side basic-block coverage of the operand-chain rows 100-105 (H's true-extent blocks cov/operand_blocks.tsv) on the head353 image: the SAME runs as run_operand_v1.sh head (g1, g2, g3) with FNFUZZ_COVBLOCKS/COVOUT, 100 trials.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_operand_cov; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt
export FNFUZZ_COVBLOCKS=$D/cov/operand_blocks.tsv
for g in g1 g2 g3; do case $g in g1) ST="19423c=1ab3b4:0:*Data";; g2) ST="193cc0=1aad6c:0";; g3) ST="";; esac
  rm -f $O/covout_$g.txt
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_operand_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVOUT=$O/covout_$g.txt $B out_operand/$g.head.tsv $S $N 100 > $O/$g.head.out 2> $O/$g.head.err; echo $? > $O/$g.head.rc
done; touch $O/all.done
