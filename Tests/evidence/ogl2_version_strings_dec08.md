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
