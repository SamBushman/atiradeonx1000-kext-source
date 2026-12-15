#!/bin/sh
# gleng_st14.sh - the 7 ctx30 rows with st=14 on one side, rerun alone, one sequential job, 30 s watchdog (FNFUZZ_ALARM_US=30000000)
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z
export PATH=/usr/local/bin:$PATH
STOCK=$Z/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt
grep -E '^#|^[0-9]+	(_CopySourceSubImageToTexture|_gleImagingUnpackData|_gleImagingPackData|_gleConvolutionFilter1D|_gleConvolutionFilter2D|_gleSeparableFilter2D|_gleGenerateMipmapData)	' $O/ctx30.tsv > $O/st14_ctx.tsv
echo "st14 rows: `grep -vc '^#' $O/st14_ctx.tsv`" >> $O/st14_result.txt
( env FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=30000000 FNFUZZ_TRIALLOG=$O/trial_st14.log FNFUZZ_TRIALLOG_EVERY=20 $U/fnf_F/fnfuzz_F344b $O/st14_ctx.tsv $STOCK $I 24 "" > $O/st14.out 2> $O/st14.err; echo $? > $O/st14.rc ) &
q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/st14_ctx.tsv trials=24 ALARM_US=30000000 out=$O/st14.out err=$O/st14.err (g324 GLEngine st=14 rows alone)" >> $U/inflight.txt
wait $q; echo "`date +%T` st14 rc=`cat $O/st14.rc` DIFF=`grep -cF 'DIFF ' $O/st14.out`" >> $O/st14_result.txt
