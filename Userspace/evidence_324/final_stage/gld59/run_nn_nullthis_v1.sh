#!/bin/sh
# run_nn_nullthis_v1.sh (fork G, Dec 18, #353): NULL-this differential of the 5 deleting dtors 41/43/45/47/49 on the -fno-delete-null-pointer-checks image (nne4ec8d07) vs stock.
# Normal batch (cov10: FNFUZZ_MAPZERO_ALL maps page 0 in every trial child, FNFUZZ_PAGE0DIGEST folds page-0 words), spec gld_nullthis_v1.spec (arg0 NULL ~50%), 200 trials; controls same-copy (stock vs byte copy) and rotated.
# nn ledger rows: nn reb offsets found by walking the nn image: 41=1c40e0 43=1c4130 45=1c4430 47=1c44a0 49=1c4510 (anchor _gldAllocVertexBuffer 1b0e0). Identity gate first.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nn_nullthis; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
printf '#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n41\tLoopRegister__deleting_dtor\t1d7c18\t1c40e0\t72\tpnnn\ti\n43\tLoopIndexedSet__deleting_dtor\t1d7c94\t1c4130\t72\tpnnn\ti\n45\tLoopIndexedConstSet__deleting_dtor\t1d8134\t1c4430\t88\tpnnn\ti\n47\tLoopIndexedInputSet__deleting_dtor\t1d81d0\t1c44a0\t88\tpnnn\ti\n49\tLoopIndexedOutputSet__deleting_dtor\t1d826c\t1c4510\t88\tpnnn\ti\n' > $O/nn.tsv
awk -F'\t' 'BEGIN{OFS="\t"}{$4=$3;print}' $O/nn.tsv > $O/same.tsv
# rotated: each row's reb offset is the next row's (45->47->49->41->43)
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{id[++n]=$0; ro[n]=$4} END{for(i=1;i<=n;i++){split(id[i],f,"\t"); f[4]=ro[(i%n)+1]; print f[1],f[2],f[3],f[4],f[5],f[6],f[7]}}' $O/nn.tsv > $O/rot_rows.tsv
(head -1 $O/nn.tsv; cat $O/rot_rows.tsv) > $O/rot.tsv
for L in nn same rot; do case $L in same) I=$O/stockcopy2; F=same;; *) I=$N; F=$L;; esac
  env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$L.trials $B $O/$F.tsv $S $I 200 > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done; touch $O/all.done
