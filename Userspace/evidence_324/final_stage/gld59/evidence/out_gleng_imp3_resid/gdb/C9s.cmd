set confirm off
set height 0
handle SIGALRM nostop noprint pass
break *0x1d4d5b0
run /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/imp3_same_clr.tsv /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/stockcopy 100 gleClearPipelineProgram
break *0x1d4e08c
commands
silent
printf "STORE pc=%x r2=%x r9=%x r7=%x r0=%x r3=%x r4=%x ea=%x\n", $pc, $r2, $r9, $r7, $r0, $r3, $r4, $r2+0x8a98
continue
end
continue
