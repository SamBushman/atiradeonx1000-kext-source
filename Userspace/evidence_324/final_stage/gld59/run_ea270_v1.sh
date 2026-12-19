#!/bin/sh
# run_ea270_v1.sh (fork G, Dec 18): Block__dtor_ea270 (ea270 / nn fd710) on the head353 image with the REAL Arena__free (closed in out_operand) and DListNode__clear (193fb4 / nn 1ace94) stubbed identically (constant 0); spec gld_operand_v3.spec, 100 trials.
# Controls: same-copy (stock anchor, SADDR=SADDR) and rot with partner IRInst__getOperandSource (heads swapped). Identity gate first.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_ea270; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'
printf "$A"'106\tBlock__dtor_ea270\tea270\tfd710\t260\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\t118e70\t56\tpnnn\ti\n' > $O/head.tsv
printf "$AS"'106\tBlock__dtor_ea270\tea270\tea270\t260\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\t105594\t56\tpnnn\ti\n' > $O/same.tsv
printf "$A"'106\tBlock__dtor_ea270\tea270\t118e70\t260\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\tfd710\t56\tpnnn\ti\n' > $O/rot.tsv
for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="193fb4=193fb4:0";; *) I=$N; ST="193fb4=1ace94:0";; esac
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_operand_v3.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$L.trials $B $O/$L.tsv $S $I 100 > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done; touch $O/all.done
