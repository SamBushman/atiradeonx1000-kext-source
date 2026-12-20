set confirm off
set pagination off
break probe_ready
run
printf "BASE %x\n", $r3
set $b = $r3
break probe_registered
commands
silent
printf "PHASE registered\n"
printf "find_atexit_10_3 -> %x\n", ((int (*)(void))($b + 0x122c))()
printf "our_atexit -> %d\n", ((int (*)(void *))($b + 0x1bbc))($b + 0x1bbc)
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
printf "CXA wrapper=%x entry=%x dso=%x\n", $r3, $r4, $r5
continue
end
break *($b + 0x10c0)
commands
silent
printf "ROW _cxa_atexit_check_2\n"
continue
end
break *($b + 0x10e8)
commands
silent
printf "ROW _cxa_atexit_check_1\n"
continue
end
break *($b + 0x1160)
commands
silent
printf "ROW _check_cxa_atexit\n"
continue
end
break *($b + 0x122c)
commands
silent
printf "ROW _find_atexit_10_3\n"
continue
end
break *($b + 0x1424)
commands
silent
printf "ROW pic_jump_strcmp_1424\n"
continue
end
break *($b + 0x1444)
commands
silent
printf "ROW pic_jump_dyld_func_lookup_1444\n"
continue
end
break *($b + 0x1464)
commands
silent
printf "ROW _get_globals\n"
continue
end
break *($b + 0x1674)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1674\n"
continue
end
break *($b + 0x1694)
commands
silent
printf "ROW pic_jump_check_cxa_atexit_1694\n"
continue
end
break *($b + 0x16b4)
commands
silent
printf "ROW pic_jump_dlsym_16b4\n"
continue
end
break *($b + 0x16d4)
commands
silent
printf "ROW pic_jump_find_atexit_10_3_16d4\n"
continue
end
break *($b + 0x16f4)
commands
silent
printf "ROW pic_jump_dlopen_16f4\n"
continue
end
break *($b + 0x1714)
commands
silent
printf "ROW pic_jump_calloc_1714\n"
continue
end
break *($b + 0x1734)
commands
silent
printf "ROW pic_jump_keymgr_get_and_lock_processwide_ptr_1734\n"
continue
end
break *($b + 0x1754)
commands
silent
printf "ROW _add_routine\n"
continue
end
break *($b + 0x1860)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1860\n"
continue
end
break *($b + 0x1880)
commands
silent
printf "ROW pic_jump_malloc_1880\n"
continue
end
break *($b + 0x18a0)
commands
silent
printf "ROW _run_routines\n"
continue
end
break *($b + 0x19c4)
commands
silent
printf "ROW pic_jump_keymgr_get_and_lock_processwide_ptr_19c4\n"
continue
end
break *($b + 0x19e4)
commands
silent
printf "ROW pic_jump_free_19e4\n"
continue
end
break *($b + 0x1a04)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1a04\n"
continue
end
break *($b + 0x1a24)
commands
silent
printf "ROW _cxa_atexit_wrapper\n"
continue
end
break *($b + 0x1b5c)
commands
silent
printf "ROW pic_jump_run_routines_1b5c\n"
continue
end
break *($b + 0x1b7c)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1b7c\n"
continue
end
break *($b + 0x1b9c)
commands
silent
printf "ROW pic_jump_keymgr_get_and_lock_processwide_ptr_1b9c\n"
continue
end
break *($b + 0x1bbc)
commands
silent
printf "ROW _our_atexit\n"
continue
end
break *($b + 0x1c78)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1c78\n"
continue
end
break *($b + 0x1c98)
commands
silent
printf "ROW pic_jump_run_routines_1c98\n"
continue
end
break *($b + 0x1cb8)
commands
silent
printf "ROW pic_jump_keymgr_get_and_lock_processwide_ptr_1cb8\n"
continue
end
break *($b + 0x1cd8)
commands
silent
printf "ROW _atexit_common\n"
continue
end
break *($b + 0x1f78)
commands
silent
printf "ROW pic_jump_malloc_1f78\n"
continue
end
break *($b + 0x1f98)
commands
silent
printf "ROW pic_jump_keymgr_set_and_unlock_processwide_ptr_1f98\n"
continue
end
break *($b + 0x1fb8)
commands
silent
printf "ROW pic_jump_add_routine_1fb8\n"
continue
end
break *($b + 0x1fd8)
commands
silent
printf "ROW pic_jump_get_globals_1fd8\n"
continue
end
break *($b + 0x1ff8)
commands
silent
printf "ROW ___cxa_atexit\n"
continue
end
break *($b + 0x2058)
commands
silent
printf "ROW pic_jump_atexit_common_2058\n"
continue
end
break *($b + 0x2078)
commands
silent
printf "ROW _atexit\n"
continue
end
break *($b + 0x20d4)
commands
silent
printf "ROW pic_jump_atexit_common_20d4\n"
continue
end
continue
