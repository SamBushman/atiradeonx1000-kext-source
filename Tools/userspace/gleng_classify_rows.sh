#!/bin/sh
# gleng_classify_rows.sh TAG IMAGE OUTDIR  (fork G, Dec 18; run ON the G5, one process at a time = a light job, not a sweep parent)
# Standard method per DIFF row of the 11fe9981 rerun: the row alone, 100 trials, with the stack fill off (as in the sweep), STACKFILL 0 / 01010101 / ffffffff (a stack slot the function never writes then holds the same known word in both images), NANCANON=1,
# plus the stock-copy control (stock vs a byte copy of stock) without a fill. A row whose DIFF count falls to 0 under every fill is stack residue; a row that persists is investigated by hand (FNFUZZ_ONE + arena dump).
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; TAG=${1:?tag}; I=${2:?image}; O=${3:?outdir}; D=$U/gleng_rerun_ledgers_$TAG; S=$U/gleng_fz/GLEngine_stockcopy; Z=$U/gleng_fz; B=$U/fnf_F/fnfuzz_F344b
mkdir -p $O; cp $S $O/stockcopy; md5 -q $B > $O/binary_md5.txt
BASE="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000"
IMP="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$D/data_addrs_$TAG.tsv"
while read L N; do
  LED=$D/${L}_$TAG.tsv; [ $L = imp3 ] && LED=$D/imp3_head_$TAG.tsv
  (grep -a '^#' $LED | head -1; awk -F'\t' -v n="_$N" '$2==n' $LED) > $O/row.$N.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3;print}' $O/row.$N.tsv > $O/rowsame.$N.tsv
  X=""; [ $L = imp3 ] && X="$IMP"
  for F in none 0 01010101 ffffffff; do FL=""; [ $F != none ] && FL="FNFUZZ_STACKFILL=$F"; [ $L = imp3 ] && [ $F = none ] && FL="FNFUZZ_STACKFILL=0"
    echo "$(date +%T) $N head fill=$F" >> $O/progress.txt
    env $BASE $X $FL $B $O/row.$N.tsv $S $I 100 > $O/$N.head.$F.out 2> $O/$N.head.$F.err
  done
  env $BASE $X $FL $B $O/rowsame.$N.tsv $S $O/stockcopy 100 > $O/$N.same.out 2> $O/$N.same.err
done <<EOT
plain27 glUniformMatrix4fvARB_Comp
plain27 glUniformMatrix4fvARB_CompExec
plain27 gleColorSubTable
ctx30 gleTextureImagePut_Slow
ctx30 gleGenerateMipmapData
imp3 glePPParse
imp3 gleClearPipelineProgram
imp3 glLinkProgramARB_Exec
ctx30 glepUnloadRenderers
ctx30 gleImagingUnpackData
ctx30 gleImagingPackData
ctx30 gleConvolutionFilter1D
ctx30 gleConvolutionFilter2D
ctx30 gleSeparableFilter2D
EOT
touch $O/all.done
