#!/bin/sh
# _glGetHistogramParameterfv_Exec / _glGetMinmaxParameterfv_Exec (plain27a rows): byte-copy control, real run, arena diff of the first differing trial
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
N='_glGetHistogramParameterfv_Exec|_glGetMinmaxParameterfv_Exec'
grep -E "^#|^[0-9]+	($N)	" $O/plain27.tsv > $O/hm2.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $O/hm2.tsv > $O/hm2_ctl.tsv
E="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000"
env $E $FZ $O/hm2_ctl.tsv $S $Z/GLEngine_stockcopy2 12 "" > $O/hm2_ctl.out 2> $O/hm2_ctl.err
echo "ctl DIFF=`grep -cF 'DIFF ' $O/hm2_ctl.out`"
env $E FNFUZZ_VERBOSE=1 FNFUZZ_DUMPARENA=$O/ar_hm $FZ $O/hm2.tsv $S $I 12 "" > $O/hm2.out 2> $O/hm2.err
echo "real DIFF=`grep -cF 'DIFF ' $O/hm2.out`"; grep -F "DIFF " $O/hm2.out | cut -c1-330; ls $O | grep "^ar_hm"
