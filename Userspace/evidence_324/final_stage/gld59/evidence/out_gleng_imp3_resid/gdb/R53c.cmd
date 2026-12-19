set confirm off
set height 0
handle SIGALRM nostop noprint pass
break *0x28305fc
commands
silent
printf "SETUPCALL pc=%x r3=%x r4=%x r5=%x r6=%x\n", $pc, $r3, $r4, $r5, $r6
continue
end
run /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/imp3_head_2.tsv /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy /Users/bushmas/rung3/gleng_11fe9981/gleng_link/GLEngine_rebuilt 100 glePPParse
