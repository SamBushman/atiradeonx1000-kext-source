#!/bin/sh
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $O; export PATH=/usr/local/bin:$PATH
for SIDE in S R; do
 if [ $SIDE = S ]; then B=0x1d879fc; OFF=0x48; else B=0x2880a2c; OFF=0x40; fi
 printf 'set confirm off\nbreak *%s\nrun\nprintf "AFTER-CALL r1=%%x slot=%%x r3=%%x\\n", $r1, *(int*)($r1+%s), $r3\nx/4wx $r1+%s\nquit\n' $B $OFF $OFF > hist3_$SIDE.cmd
 FNFUZZ_ONE=$SIDE:0 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 gdb -batch -x hist3_$SIDE.cmd --args $U/fnf_F/fnfuzz_F344b $O/hm2.tsv $Z/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 12 _glGetHistogramParameterfv_Exec 2>&1 | grep -E "AFTER|^0x|at 0x|Breakpoint 1," | cut -c1-110
done
