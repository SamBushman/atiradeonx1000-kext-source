#!/bin/sh
# run_nn_nullthis2_v1.sh (fork G, Dec 18, #353): LoopHeader/LoopFooter deleting dtors (ids 37/39) on the flag image nne4ec8d07. nn offsets by vtable pairing: head 1be620 (vtable word 0xb0c8) <-> nn 1be0e0, head 1be670 (0xb120) <-> nn 1be160 (arbIrPrintPrecisionSuffix = 0xb120);
# callee Block__dtor_ea270 stock ea270 / nn fd710 stubbed identically (0 and 1), cov10 MAPZERO_ALL + PAGE0DIGEST, 200 trials, same-copy (SADDR=SADDR) and rotated controls, after run_nn_nullthis_v1.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nn_nullthis2; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
while [ ! -f $D/out_nn_nullthis/all.done ]; do sleep 20; done
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
printf '#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n37\tLoopHeader__deleting_dtor\t1cdfd8\t1be0e0\t104\tpnnn\ti\n39\tLoopFooter__deleting_dtor\t1ce064\t1be160\t104\tpnnn\ti\n' > $O/nn.tsv
awk -F'\t' 'BEGIN{OFS="\t"}{$4=$3;print}' $O/nn.tsv > $O/same.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{id[++n]=$0; ro[n]=$4} END{for(i=1;i<=n;i++){split(id[i],f,"\t"); f[4]=ro[(i%n)+1]; print f[1],f[2],f[3],f[4],f[5],f[6],f[7]}}' $O/nn.tsv > $O/rot_rows.tsv; (head -1 $O/nn.tsv; cat $O/rot_rows.tsv) > $O/rot.tsv
for V in 0 1; do for L in nn same rot; do case $L in same) I=$O/stockcopy2; F=same; ST="ea270=ea270:$V";; *) I=$N; F=$L; ST="ea270=fd710:$V";; esac
  env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_STUBFN="$ST" FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $O/$F.tsv $S $I 200 > $O/$V.$L.out 2> $O/$V.$L.err; echo $? > $O/$V.$L.rc
done; done; touch $O/all.done
