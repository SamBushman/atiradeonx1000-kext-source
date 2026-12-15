#!/bin/sh
# gleng_gdb2.sh NAME TRIAL - in-process ONE trial, breakpoints at the glgProcessPixels call sites; dump r3..r10 and 24 words at r4. stock sites base 0x1d1d000+{fa948,fbac8}, rebuilt 0x2808000+{11e788,11f454}
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $O; NAME=$1; T=$2
for SIDE in S R; do
 if [ $SIDE = S ]; then B1=0x1e17948; B2=0x1e18ac8; else B1=0x2926788; B2=0x2927454; fi
 cat > gdb2_${NAME}_$SIDE.cmd <<EOC
set confirm off
break *$B1
break *$B2
commands 1
printf "SITE1 r3=%x r4=%x r5=%x r6=%x r7=%x r8=%x r9=%x r10=%x\n", \$r3,\$r4,\$r5,\$r6,\$r7,\$r8,\$r9,\$r10
x/24wx \$r4
continue
end
commands 2
printf "SITE2 r3=%x r4=%x r5=%x r6=%x r7=%x r8=%x r9=%x r10=%x\n", \$r3,\$r4,\$r5,\$r6,\$r7,\$r8,\$r9,\$r10
x/24wx \$r4
continue
end
run
quit
EOC
 FNFUZZ_ONE=$SIDE:$T FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=30000000 gdb -batch -x gdb2_${NAME}_$SIDE.cmd --args $U/fnf_F/fnfuzz_F344b $O/st14_ctx.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 24 $NAME 2>&1 | grep -E "^SITE|^0x[0-9a-f]+:|exited|Breakpoint" | cut -c1-110 > gdb2_${NAME}_$SIDE.txt
done
