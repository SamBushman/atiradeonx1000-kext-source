#!/bin/sh
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
S=$Z/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; FZ=$U/fnf_F/fnfuzz_F344b
grep -E "^#|^[0-9]+	_glUniformMatrix4fvARB_Comp	" $O/plain27.tsv > $O/um4.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $O/um4.tsv > $O/um4_ctl.tsv
E="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000"
env $E $FZ $O/um4_ctl.tsv $S $Z/GLEngine_stockcopy2 12 "" > $O/um4_ctl.out 2>/dev/null; echo "ctl DIFF=`grep -cF 'DIFF ' $O/um4_ctl.out`"
env $E $FZ $O/um4.tsv $S $I 12 "" > $O/um4.out 2>/dev/null; echo "real DIFF=`grep -cF 'DIFF ' $O/um4.out`"; grep -F "DIFF " $O/um4.out | cut -c1-300
