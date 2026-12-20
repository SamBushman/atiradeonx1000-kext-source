set confirm off
set pagination off
break probe_ready
run
printf "BASE %x ANCHOR %x\n", $r3, $r4
set $wrap = $r3 + 0x20f4
break probe_init_done
commands
silent
printf "PHASE init_done\n"
continue
end
break probe_dlclose_begin
commands
silent
printf "PHASE dlclose_begin\n"
continue
end
break probe_dlclose_end
commands
silent
printf "PHASE dlclose_end\n"
continue
end
break *0x90101fa0
commands
silent
printf "CXA wrapper=%x entry=%x dso=%x fn=%x\n", $r3, $r4, $r5, *(unsigned int *)$r4
continue
end
break *$wrap
commands
silent
printf "WRAP entry=%x fn=%x\n", $r3, *(unsigned int *)$r3
continue
end
continue
