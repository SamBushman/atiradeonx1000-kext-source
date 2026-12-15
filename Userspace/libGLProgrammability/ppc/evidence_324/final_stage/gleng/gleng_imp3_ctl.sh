#!/bin/sh
# control for the 16 imp3 DIFF rows: stock vs byte copy of the stock (must be 0 differ), same flags as imp3 (INTERPOSE, 200 trials, alarm 3 s)
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $U/gleng_fz; export PATH=/usr/local/bin:$PATH
N='_glUniform4fvARB_Exec|_glUniform3fvARB_Exec|_glUniform2fvARB_Exec|_glUniform4ivARB_Exec|_glUniform3ivARB_Exec|_glUniform1ivARB_Exec|_glUniformMatrix2fvARB_Exec|_glUniformMatrix4fvARB_Exec|_glGetProgramiv_Exec|_CopySourceSubImageToTexture|_gleImagingUnpackData|_gleImagingPackData|_gleConvolutionFilter1D|_gleConvolutionFilter2D|_gleSeparableFilter2D|_gleGenerateMipmapData'
grep -E "^#|^[0-9]+	($N)	" $O/imp3.tsv | awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' > $O/imp3_16_ctl.tsv
grep -E "^#|^[0-9]+	($N)	" $O/imp3.tsv > $O/imp3_16.tsv
echo "ctl rows: `grep -vc '^#' $O/imp3_16_ctl.tsv`" > $O/imp3_ctl_result.txt
( env FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/trial_imp3_ctl.log FNFUZZ_TRIALLOG_EVERY=20 $U/fnf_F/fnfuzz_F344b $O/imp3_16_ctl.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_fz/GLEngine_stockcopy2 200 "" > $O/imp3_ctl.out 2> $O/imp3_ctl.err; echo $? > $O/imp3_ctl.rc ) &
q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/imp3_16_ctl.tsv trials=200 out=$O/imp3_ctl.out err=$O/imp3_ctl.err (g324 imp3 16-row stock vs byte copy control)" >> $U/inflight.txt; wait $q
echo "`date +%T` ctl rc=`cat $O/imp3_ctl.rc` DIFF=`grep -cF 'DIFF ' $O/imp3_ctl.out`" >> $O/imp3_ctl_result.txt
echo "`date +%T` start real16" >> $O/imp3_ctl_result.txt
( env FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/trial_imp3_16.log FNFUZZ_TRIALLOG_EVERY=20 $U/fnf_F/fnfuzz_F344b $O/imp3_16.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 "" > $O/imp3_16.out 2> $O/imp3_16.err; echo $? > $O/imp3_16.rc ) &
q=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/imp3_16.tsv trials=200 out=$O/imp3_16.out err=$O/imp3_16.err (g324 imp3 16 DIFF rows rerun alone)" >> $U/inflight.txt; wait $q
echo "`date +%T` real16 rc=`cat $O/imp3_16.rc` DIFF=`grep -cF 'DIFF ' $O/imp3_16.out`" >> $O/imp3_ctl_result.txt
