# #319 psnReportError / psnDumpPixelShader stack varargs — verification (Dec 9 2026)

Images: stock GLDriver (md5 5d63b5e3d86e770daa6aee657bc784c2); rebuilt `fin1` (tree = main 209e22db + the 12-site fix, built with `IMAGE_TAG=fin1 Tools/userspace/build_userspace_images.sh`);
controls: `beb44191` (before 814e3b50: 8-word `psnReportError`, no stack words) and `319A` (814e3b50: `psnReportError` takes 13 words, only 6 of the 12 `psnDumpPixelShader` call sites pass their stack words).

Harness: `Tools/userspace/emu/trace_diff.py` (unicorn), new knobs `TD_GSET=name=0xvalue` (an image global set at every run start; here the debug-sink globals `psnSinkCallbacks_001fa61c` / `psnSinkContext_001fa618`, so the sink path that formats the line runs) and
`TD_REB_HOOKS=symbol:name` (the rebuilt's copy of the `printf$LDBL128` lazy-binding thunks run as the call-outs `sprintf/printf/vsnprintf/vsprintf`, as `TD_STOCK_HOOKS` does for the stock). With them the `vsprintf` call-out record contains the va_list words the format consumes (`va_canon`).
```
export TD_STOCK_HOOKS=1a32d0:sprintf,1a337c:printf,1a3428:vsnprintf,1a34d4:vsprintf
export TD_REB_HOOKS=printf_LDBLStub_1a32d0:sprintf,printf_LDBLStub_1a337c:printf,printf_LDBLStub_1a3428:vsnprintf,printf_LDBLStub_1a34d4:vsprintf
python3 psn319.py  STOCK REBUILT LEDGER SYMMAP NM      # psnReportError row, sink on, six formats of 2..11 variadic words, stack words passed at entry-sp+0x38.., both stack fills
python3 psn_dump.py STOCK REBUILT LEDGER SYMMAP NM 200 # psnDumpPixelShader, random inputs (same 200 for every image), sink on, vsprintf va_list words compared
```
## Results
| image | psnReportError row (12 runs) | psnDumpPixelShader, 200 trials: EFFECTS (va_list words differ) |
|---|---|---|
| beb44191 (control, no fix) | 10 of 12 not IDENTICAL (every format of 7..11 words); the 2-word format IDENTICAL | 16 |
| 319A / 814e3b50 (6 of 12 call sites) | 0 of 12 | 15 |
| fin1 (12 call sites) | 0 of 12 (`psn319_result_319A_319B.txt` is 319B = same tree) | **0** |

119 `vsprintf` calls with more than 6 variadic words in 21 of the 200 trials. Files: `psn319_control_beb44191.txt`, `psn319_result_319A_319B.txt`, `dump_*_*sites.txt`.
Other verdicts in the 200 trials are the same count in all four images (REORDERED 57, READ_SET 21, TIMEOUT 25 for the fixed image; the 21 READ_SET are the same trials in the control images, e.g. trial 19 `only stock reads (1342570824, 2)`, a dead 16-bit read: unrelated to the varargs, cause not established).
