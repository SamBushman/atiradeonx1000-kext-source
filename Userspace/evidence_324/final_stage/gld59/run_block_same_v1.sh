#!/bin/sh
# run_block_same_v1.sh (fork G, Dec 18): the same-copy control of run_block_v1 was INVALID (my blk_same.tsv carried the rebuilt anchor 1b810 instead of the stock anchor 1b1e0 -> 'rebuilt' anchor mismatch, 100/100 differ). Rerun with the correct anchor; waits for the coverage run (parent cap).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_block; cd $D; S=$U/proof_h/stockcopy_gld; B=$U/g181_g1/fnfuzz_stubfn_cov4
while [ ! -f $D/out_cov/all.done ]; do sleep 30; done
printf "#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n0\tBlock__ctor_e9f00\te9f00\te9f00\t252\tpp\ti\n" > blk_same.tsv
mkdir -p $O/same_invalid_run1; mv $O/b.*.same.* $O/same_invalid_run1/ 2>/dev/null
for V in 0 1 0x50001000 0x50004f40 '*Blk'; do N=$(echo $V | tr -d '*'); sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_STUBFN="1940a8=1940a8:$V,e8a08=e8a08:$V,e8938=e8938:$V,e8124=e8124:$V" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_block_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B blk_same.tsv $S $O/stockcopy2 100 > $O/b.$N.same.out 2> $O/b.$N.same.err; done
touch $O/same_rerun.done
