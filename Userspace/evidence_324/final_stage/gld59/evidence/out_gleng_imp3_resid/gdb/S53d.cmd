set confirm off
set height 0
handle SIGALRM nostop noprint pass
break *0x1d3fdc0
run /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/imp3_head_2.tsv /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy /Users/bushmas/rung3/gleng_11fe9981/gleng_link/GLEngine_rebuilt 100 glePPParse
break *0x1d424d0
commands
silent
printf "CALL pc=%x r3=%x r4=%x r5=%x r6(slot)=%x slot_before=%x\n", $pc, $r3, $r4, $r5, $r6, *(unsigned*)$r6
continue
end
break *0x1d424d4
commands
silent
printf "RET  pc=%x r6=%x slot_after=%x\n", $pc, $r6, *(unsigned*)$r6
continue
end
continue
