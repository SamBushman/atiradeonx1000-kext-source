#!/bin/sh
# run_dtor_v1.sh (fork G, Dec 18): the 14 dtor / deleting-dtor rows of gld59 with gld_dtor_v1.spec; the deleting dtors of LoopHeader/LoopFooter call ea270 (head fde40): stubbed identically with 4 return values;
# the others have no direct callee. Controls: same-copy (SADDR=SADDR) and rotated. Identity gate first. 100 trials.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_dtor; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov2
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cp $S $O/stockcopy2; RE='dtor'
for L in head same rot; do (head -1 gld59_$L.tsv; grep -aE "$RE" gld59_$L.tsv) > $O/d.$L.tsv; done
for V in 0 1 0x50001000 0x50004f40; do for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="ea270=ea270:$V";; *) I=$H; ST="ea270=fde40:$V";; esac
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_dtor_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/d.$V.$L.trials $B $O/d.$L.tsv $S $I 100 > $O/d.$V.$L.out 2> $O/d.$V.$L.err; echo $? > $O/d.$V.$L.rc
done; done; touch $O/all.done
