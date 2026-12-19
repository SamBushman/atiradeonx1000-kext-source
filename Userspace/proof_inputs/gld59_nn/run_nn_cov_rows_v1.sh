#!/bin/sh
# run_nn_cov_rows_v1.sh (fork G, Dec 18): stock-side basic-block coverage (true extent) + controls for rows 8 Lane__isValid and 34 lanesToRgbMask on the head353 image (name-based rows nn 103c44 / 1ae638), 100 trials each: head (nn), same-copy, rot. cov10 + FNFUZZ_COVBLOCKS=cov/blocks.tsv.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nn_cov_rows; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
for L in head same rot; do (head -1 out_nn_rerun/plain.$L.tsv; awk -F"\t" '$1==8||$1==34' out_nn_rerun/plain.$L.tsv) > $O/r.$L.tsv; done
export FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_ALARM_US=3000000
for L in head same rot; do case $L in same) I=$O/stockcopy2;; *) I=$N;; esac
  rm -f $O/covout_$L.txt; FNFUZZ_COVOUT=$O/covout_$L.txt $B $O/r.$L.tsv $S $I 100 > $O/r.$L.out 2> $O/r.$L.err; echo $? > $O/r.$L.rc
done; touch $O/all.done
