# PERF_PLAN P2 microbenchmarks + A.2 lookup counter (fork F, Dec 18 2026)

Files (this directory): `perf_p2_common.h`, `perf_p2_shader.c`, `perf_p2_readback.c`, `perf_p2_arbprog.c`, `perf_p2_dlist.c`, `gl_lookup_count_interpose.c`, `perf_p2_build.sh`, `perf_p2_run.sh`.
All print `METRIC <name> n=.. min_us=.. p10_us=.. median_us=.. p90_us=.. max_us=..` (one sample = one iteration, microseconds; the format of `perf_gl_*.c`, readable by `Tools/perf_compare.py`), `GL_RENDERER`/`GL_VERSION` and `IMAGE <path>` lines (the GL images the process loaded: PERF_PLAN rule 2) and a final `RESULT` line.
* shader: GLSL compile/link/total of 5 sizes (4/12/32/64/128 multiply-add statements), 200 iterations, ARB shader-object entry points (run on both the 1.5 stock set and head), a literal changes every iteration.
* readback: glReadPixels 64x64 / 512x512 / 1920x1080 x (RGBA ubyte, BGRA ubyte, BGRA 8888_REV), pbuffer 1920x1080; the big size runs max(20, N/5) iterations.
* arbprog: glProgramStringARB load, vertex and fragment, 4/24/64 instructions.
* dlist: display-list compile (glNewList..glEndList+finish), call+finish and call (no finish), lists of 10/99/999 vertices and 50 state changes.
* gl_lookup_count_interpose.dylib: counts glGet{Uniform,Attrib}Location[ARB] calls, -1 returns and the time in them (mach_absolute_time, the PPC time base: the rdtsc counterpart), plus frame flushes (CGLFlushDrawable/aglSwapBuffers/glutSwapBuffers); `GLCOUNT` lines to `$GLCOUNT_OUT`, snapshot every `$GLCOUNT_EVERY` s.
Build: `sh perf_p2_build.sh <bindir>` on the G5 (Tiger gcc, -arch ppc). Run: `sh perf_p2_run.sh <bindir> <outfile> [iterations]` (GL, NOT before the coordinator frees the G5). Interposer: `DYLD_INSERT_LIBRARIES=<bindir>/gl_lookup_count_interpose.dylib GLCOUNT_OUT=<file> GLCOUNT_EVERY=10 <program>`; proof it loaded: the `GLCOUNT total` line exists and `frames > 0`.
Not done here: the matrix timing column (P4 dropped in the reduced plan).
