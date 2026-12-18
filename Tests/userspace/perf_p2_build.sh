#!/bin/sh
# perf_p2_build.sh [outdir]: build the PERF_PLAN P2 microbenchmarks + the lookup-count interposer on a Tiger PPC box. BUILD ONLY (no GL run).
# Usage on the G5: cd <this dir>; sh perf_p2_build.sh ~/rung3/perf_p2/bin
OUT=${1:-./bin}; mkdir -p "$OUT" || exit 1
# Apple gcc 4.0.1 (/usr/bin/gcc) on purpose: gcc-7 frames get their locals zeroed by the driver glReadPixels_entry (callee writes the caller parameter area gcc-7 does not reserve), see smoke/README
CC=${CC:-/usr/bin/gcc}; rc=0
for p in perf_p2_shader perf_p2_readback perf_p2_arbprog perf_p2_dlist; do
  $CC -arch ppc -std=gnu99 -w -o "$OUT/$p" $p.c -framework OpenGL && echo "built $p" || { echo "FAILED $p"; rc=1; }
done
$CC -arch ppc -std=gnu99 -dynamiclib -o "$OUT/gl_lookup_count_interpose.dylib" gl_lookup_count_interpose.c -framework OpenGL -framework AGL -framework GLUT && echo "built gl_lookup_count_interpose.dylib" || { echo "FAILED gl_lookup_count_interpose"; rc=1; }
$CC -arch ppc -std=gnu99 -w -o "$OUT/perf_p2_lookup_smoke" perf_p2_lookup_smoke.c -framework OpenGL && echo "built perf_p2_lookup_smoke" || { echo "FAILED perf_p2_lookup_smoke"; rc=1; }
$CC -arch ppc -std=gnu99 -w -o "$OUT/gl_d16_lookup_timing_test" gl_d16_lookup_timing_test.c -framework OpenGL 2>/dev/null && echo "built gl_d16_lookup_timing_test" || echo "skip gl_d16_lookup_timing_test (not in this tree)"
exit $rc
