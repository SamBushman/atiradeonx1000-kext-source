set confirm off
set pagination off
break probe_ready
run
set $b = $r3
break *($b + 0x1fb8)
commands
silent
printf "STUB add_routine\n"
continue
end
break *($b + 0x1754)
commands
silent
printf "  TARGET _add_routine\n"
continue
end
break *($b + 0x1b5c)
commands
silent
printf "STUB run_routines 1b5c\n"
continue
end
break *($b + 0x1c98)
commands
silent
printf "STUB run_routines 1c98\n"
continue
end
break *($b + 0x18a0)
commands
silent
printf "  TARGET _run_routines\n"
continue
end
break *($b + 0x1694)
commands
silent
printf "STUB check_cxa_atexit\n"
continue
end
break *($b + 0x1160)
commands
silent
printf "  TARGET _check_cxa_atexit\n"
continue
end
break *($b + 0x16d4)
commands
silent
printf "STUB find_atexit_10_3\n"
continue
end
break *($b + 0x122c)
commands
silent
printf "  TARGET _find_atexit_10_3\n"
continue
end
break *($b + 0x1bbc - 0x2100)
commands
silent
printf "ROW _our_atexit\n"
continue
end
continue
