/* perf_p2_common.h - shared by the PERF_PLAN P2 microbenchmarks (perf_p2_shader.c, perf_p2_readback.c, perf_p2_arbprog.c, perf_p2_dlist.c).
 * Same conventions as perf_gl_upload.c: CGL pbuffer context, mach_absolute_time, warm-up, METRIC lines for Tools/perf_compare.py:
 *   METRIC <name> n=<N> min_us=.. p10_us=.. median_us=.. p90_us=.. max_us=..      (one sample = one iteration of the operation, microseconds)
 * Every program also prints its GL_RENDERER / GL_VERSION line and the loaded GL images (via the dyld image list) so a run can prove which userspace set it used. */
#ifndef PERF_P2_COMMON_H
#define PERF_P2_COMMON_H
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mach/mach_time.h>
#include <mach-o/dyld.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

static double p2_ticks_to_us;
static double p2_now(void) { return (double)mach_absolute_time() * p2_ticks_to_us; }
static int p2_cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
static void p2_warmup(void) { double t0 = p2_now(); volatile double x = 1.0; while (p2_now() - t0 < 700000.0) { int k; for (k = 0; k < 1000; k++) x = x * 1.0000001 + 0.5; } }
static void p2_metric(const char *name, double *s, int n) {
    qsort(s, n, sizeof(double), p2_cmp);
    printf("METRIC %s n=%d min_us=%.2f p10_us=%.2f median_us=%.2f p90_us=%.2f max_us=%.2f\n", name, n, s[0], s[(int)(n * 0.1)], s[n / 2], s[(int)(n * 0.9)], s[n - 1]);
}
/* print the images that matter for "which set did this process load" (rule 2 of PERF_PLAN section 0) */
static void p2_print_images(void) {
    unsigned i, n = _dyld_image_count();
    for (i = 0; i < n; i++) { const char *nm = _dyld_get_image_name(i);
        if (strstr(nm, "GLDriver") || strstr(nm, "GLEngine") || strstr(nm, "GLProgrammability") || strstr(nm, "libGL.dylib") || strstr(nm, "ATIRadeonX1000GA") || strstr(nm, "VADriver") || strstr(nm, "gld_redirect")) printf("IMAGE %s\n", nm); }
}
/* pbuffer context of w x h (RGBA 32): returns 0 on success */
static int p2_ctx(int w, int h) {
    CGLPixelFormatObj pf; GLint npix = 0; CGLContextObj ctx = NULL; CGLPBufferObj pbuf = NULL; mach_timebase_info_data_t tb;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    mach_timebase_info(&tb); p2_ticks_to_us = (double)tb.numer / tb.denom / 1000.0; setvbuf(stdout, NULL, _IONBF, 0);
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || !pf) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    if (CGLCreatePBuffer(w, h, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf)) { fprintf(stderr, "FAIL CreatePBuffer %dx%d\n", w, h); return 1; }
    if (CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL SetCurrent/SetPBuffer\n"); return 1; }
    glViewport(0, 0, w, h); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glDisable(GL_DEPTH_TEST);
    printf("GL_RENDERER %s\nGL_VERSION %s\n", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION));
    p2_print_images();
    return 0;
}
#endif
