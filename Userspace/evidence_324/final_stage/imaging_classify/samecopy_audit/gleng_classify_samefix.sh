#!/bin/sh
# fork G Dec 19: stock-vs-byte-copy controls of the 9 non-imaging rows of gleng_classify_11fe9981 re-run with the correct `#anchor stock stock` line
# (the Dec 18 run used rowsame ledgers that kept the rebuilt anchor 12b470 and, for imp3 rows, the rebuilt data_addrs file). One process at a time, no fill (imp3: STACKFILL=0), as the control was specified.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_classify_11fe9981_samefix; C=$U/gleng_classify_11fe9981; S=$U/gleng_fz/GLEngine_stockcopy; Z=$U/gleng_fz; B=$U/fnf_F/fnfuzz_F344b
mkdir -p $O; cd $O; cp $S stockcopy; md5 -q $B > binary_md5.txt
BASE="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000"
IMP="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$U/gleng_rerun_11fe9981_imp3/data_addrs_same.tsv"
while read L N; do
  awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $C/row.$N.tsv > same.$N.tsv
  X=""; FL=""; [ $L = imp3 ] && { X="$IMP"; FL="FNFUZZ_STACKFILL=0"; }
  echo "$(date +%T) $N same-fixed" >> progress.txt
  env $BASE $X $FL $B same.$N.tsv $S stockcopy 100 > $N.same.out 2> $N.same.err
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
EOT
touch all.done
