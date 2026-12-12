# #327 `___initialize_Cplusplus`: stock returns, rebuilt takes status 31 (guarded wild branch)

## Cause (proven): harness artefact in the indirect-branch guard of `fnfuzz`, not a defect of the rebuilt image
1. The two functions are the same code. Both read the same string `__dyld_call_module_initializers_for_dylib` (stock 0x97c23d40, rebuilt 0xce8d8; bytes identical), call the image's own `__dyld_func_lookup` stub, `bctr` through `__dyld+4`, which holds `0x8fe01008` in both files (`macho_slots.py`: `__dyld` contents `8fe01000 8fe01008` in both), and then call the pointer found. `0x8fe01008` is dyld's own `_dyld_func_lookup` (`nm /usr/lib/dyld`: `8fe01008 T _dyld_func_lookup`, `8fe01000 T _stub_binding_helper`). The function that lookup returns, dyld's `__dyld_call_module_initializers_for_dylib` (0x8fe06388), ignores its argument (it only prints a warning when a debug flag is set), so the stock's slot-0 value (its prebound header address `0x97b7b000`) versus the rebuilt's `0` (no local relocation for it in either image; neither slot is slid) cannot matter. The lead in the issue (unslid header pointer) is ruled out for this reason.
2. The guard (`Tests/userspace/fnfuzz.c`, `guard_prepare`/`guard_code`) overwrites every `bcctr/bcctrl` in the image's `__text` by `tw` and ends the trial with status 31 when the target is not in an executable range of a loaded image. dyld's own text (0x8fe00000, not in `_dyld_image_count`) was not in the list, so the stub's `bctr` to `0x8fe01008` was "wild".
3. The stock image never has the guard: breadcrumbs of a run (`bc_R.txt`, `bc_A.txt`) show `T guard mprotect failed` for every stock trial (both `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib` and a user-owned copy at another load address), and `W wild branch to 8fe01008 at pc 2008884 (cur_img 1)` for every rebuilt trial (pc 0x884 = the `bctr` of the rebuilt `__dyld_func_lookup`). So the stock ran unguarded, the rebuilt guarded: that asymmetry, plus dyld missing from the accepted ranges, is the whole difference. Why `mprotect` fails on the stock's text is NOT established (a stock-copy of the stock fails the same way); it means the stock is unguarded in every fnfuzz glprog row, which the comment of the guard (`The same is done to both images`) does not say.
4. Control: `FNFUZZ_GUARD=0` with the unchanged harness gives 0 differ (`guard_on_off_gs85r.txt`); rebuilt-vs-rebuilt gives st=31 in both (uninformative), i.e. the status follows the guarded image, not the stock/rebuilt role.

## Fix (harness, `Tests/userspace/fnfuzz.c`)
`guard_prepare` also accepts dyld's `__TEXT` (the Mach-O header at 0x8fe00000, `MH_DYLINKER`) as an executable range. Built as `~/rung3/fnf_E/ic/fnfuzz_E3` (md5 5a90ed52…, gcc-7 -O1 -w -ldl, ld64).

## Result (ledger `led_ic.tsv`: ctx row 32 of `led_ctx.k325.tsv`, 12 trials, same env as the #181 final run: STACKFILL=0 STACKFILL2=5a5a5a5a RUNINIT NANCANON ARENA_KB=512 LAZYSTOCK2)
| run | result |
|---|---|
| final k325 sbs `1bde4a10…`, fixed harness | 0 differ: PASS |
| head image us_7851ee80 sbs `6e3363fe…`, fixed harness | 0 differ: PASS |
| known-bad: `mtctr r0` -> `mtctr r3` at 0x8bc of the k325 image (ctr = garbage r3) | 12/12 differ (rebuilt st=31): FAIL = the row sees it |
| stock-copy control (`oom/stock.dylib`, `led_self.tsv`) | 0 differ: PASS |
| old harness gs85r on the k325 image (the original symptom) | 1 function differs: FAIL |
