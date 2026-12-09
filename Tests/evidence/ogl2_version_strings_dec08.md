# GL_VERSION 2.1 / GL_SHADING_LANGUAGE_VERSION 1.20 (#17, #18) - Dec 8

User go-ahead given Dec 8 after all feature issues were done on the test stack.

* #17: `_gldGetString` case 0x1f02 in `Userspace/ATIRadeonX1000GLDriver/ppc/part_005.c`: `"1.5 ATI-1.4.19"` -> `"2.1 ATI-1.4.19"` (vendor suffix kept).
* #18: the mechanism is in GLEngine (`gleGetString`, `Userspace/GLEngine/ppc/part_001.c`, name 0x8b8c): a hardcoded `"1.10"` -> `"1.20"` (not derived from the
  compiler's version table; #18's hypothesis was wrong, see the Nov 8 finding).
* Images: `gld_0184ea78`, `gleng_0184ea78` on the G5; env `ut_env_ver`.
* Probe (`glGetString` after glutCreateWindow): redirect stack `GL_VERSION=2.1 ATI-1.4.19`, `GLSL=1.20`; stock stack `1.5 ATI-1.4.19` / `1.10`.
* GL suite `npot44_gl`: 84 programs, same 2 non-zero exits. After removing the `gld_redirect` path lines and mapping the two strings, every output equals
  `npot39_gl` except `pbo_test.out` (mapped address). glsl_probe full run: 227 results identical to the previous run (`cx3`).
* Not installed in the system paths yet: the strings change only on the redirect stack until the final install.

## Installed in the system paths (Dec 8 22:08-22:20, user: "do it")

* `Tools/g5_swap_stack.sh` (= `/Library/ATIRadeonX1000-Rebuilt/swap.sh`, previous copy `swap.sh.nov8`) got a third mode `gl2`: GLDriver 7f46a1e3, GA 82bb0231,
  VADriver 8d5b7636, libGL cfc2e7a8, libGLProgrammability a338b1b4, GLEngine 73c166e8 from `/Library/ATIRadeonX1000-Rebuilt/gl2/` (md5.txt inside), md5-checked
  and atomically moved; the kernel extension is not touched (everything was tested with the stock kext, 9c7a9fff, which is installed). `stock` mode now also
  restores the stock GLEngine (02f4a285, saved as `stock/gleng_GLEngine`). Rollback: `sudo sh /Library/ATIRadeonX1000-Rebuilt/swap.sh stock; sudo reboot`.
* DRY run ok, install ok, reboot 22:09, up 22:15 (Finder+Dock). panic.log unchanged (Nov 13).
* On the installed system, with no DYLD_*/redirect environment: `glGetString` = `2.1 ATI-1.4.19` / GLSL `1.20`; md5 of the six installed files as above.
* GL suite on the installed system (`npot45_gl`): 84 programs, 2 non-zero exits (same two), identical to `npot44_gl` except the context address and `pbo_test` mapped address.
* nsu_probe (non-square uniforms, arrays, attributes) 22/22 OK; glsl_probe 227 results equal to the redirect run except 3 rows of the known `return StructCtor` miscompile
  (trx-c2, trv-B-locals, trv-C-swz: #23) whose WRONG pixel value is uninitialised data and changes run to run in both environments (255,255,0 / 0,0,0 / 106,106,0).
