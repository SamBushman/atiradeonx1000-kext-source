#!/bin/sh
# fork G Dec 19: v5 = (a) Unpack/Pack with the ctx flag bytes set (FNFUZZ_PATCHES) for the flag blocks, head+same-copy with covout; (b) rot control for all five rows. Sequential.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; V=$U/gleng_imaging_validenum; O=$V/v6; C=$U/gleng_classify_11fe9981_img; S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; B=$U/fnf_F/fnfuzz_G2_cov
mkdir -p $O; cd $O; . $V/env_common.sh; md5 -q $B > binary_md5.txt; cp $V/blocks.tsv .; cp $S stockcopy
for N in gleImagingUnpackData gleImagingPackData; do
  argset $N; case $N in gleImagingUnpackData) PT="31e4:1,31e5:1";; *) PT="31c8:1,31c9:1";; esac
  cp $C/row.$N.tsv row.$N.tsv; awk -F"\t" 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' row.$N.tsv > same.$N.tsv
  echo "$(date +%T) $N flags head" >> progress.txt
  env $BASE ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" FNFUZZ_CTXPOKE=$PT FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/$N.flags.covout $B row.$N.tsv $S $I 100 > $N.flags.out 2> $N.flags.err
  echo "$(date +%T) $N flags same" >> progress.txt
  env $BASE ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" FNFUZZ_CTXPOKE=$PT $B same.$N.tsv $S stockcopy 100 > $N.flagssame.out 2> $N.flagssame.err
done
touch $O/all.done
