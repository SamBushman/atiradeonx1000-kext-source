set confirm off
set height 0
handle SIGALRM nostop noprint pass
break *0x282f6e0
run /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/imp3_head_2.tsv /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy /Users/bushmas/rung3/gleng_11fe9981/gleng_link/GLEngine_rebuilt 100 glePPParse
echo ===ENTRY===\n
x/2wx 0x50015ca8
watch *(int*)0x50015ca8
continue
echo ===WATCH1===\n
printf "pc=%x\n", $pc
x/6i $pc-16
info registers r0 r1 r2 r3 r4 r5 r6 r7 r30 r31
x/2wx 0x50015ca8
continue
echo ===WATCH2===\n
printf "pc=%x\n", $pc
x/2wx 0x50015ca8
