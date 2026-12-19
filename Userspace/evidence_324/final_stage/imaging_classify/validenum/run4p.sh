#!/bin/sh
# fork G Dec 19: closure-grade run v4. G2 harness = F344b/cov + ARGSET/STACKSET/TWICE. Sequential, one process at a time.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; V=$U/gleng_imaging_validenum; O=$V/v4p; C=$U/gleng_classify_11fe9981_img; S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; B=$U/fnf_F/fnfuzz_G2_cov
mkdir -p $O; cd $O; . $V/env_common.sh; md5 -q $B > binary_md5.txt; cp $V/blocks.tsv .; cp $S stockcopy
ROWS=${ROWS:-"gleConvolutionFilter1D gleConvolutionFilter2D gleSeparableFilter2D gleImagingUnpackData gleImagingPackData"}
for N in $ROWS; do
  argset $N; T=""; case $N in gleConvolution*|gleSeparable*) T="FNFUZZ_TWICE=1";; esac
  cp $C/row.$N.tsv row.$N.tsv
  awk -F"\t" 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' row.$N.tsv > same.$N.tsv
  run() { tag=$1; shift; echo "$(date +%T) $N $tag" >> progress.txt; env $BASE $T ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" "$@" > $N.$tag.out 2> $N.$tag.err; }
  run head0 FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/$N.covout $B row.$N.tsv $S $I 100
  run same0 FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/$N.same.covout $B same.$N.tsv $S stockcopy 100
  for F in 01010101 ffffffff; do run head$F FNFUZZ_STACKFILL=$F $B row.$N.tsv $S $I 100; done
done
touch all.done
