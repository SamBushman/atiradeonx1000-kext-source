/* perf_gl_displaylist_phases.c - splits the display-list COMPILE cost of perf_gl_pipeline (gl.displaylist.compile_100tri) into its phases per iteration:
 * glGenLists+glNewList, the 500 recorded items (100 x glBegin + 3 glVertex2f + glEnd), glEndList (optimizer + hash insert), glDeleteLists. Usage: perf_gl_displaylist_phases [iterations, default 2000]; run under Tests/with_gl_holder.sh, stock vs rebuilt GLEngine (issue: display-list compile gap after #313).
 * Build: gcc -arch ppc -std=gnu99 -w -o perf_gl_displaylist_phases perf_gl_displaylist_phases.c -framework OpenGL */
/* perf_gl_pipeline.c - issue #44 follow-up: feature-level costs that are qualitatively different from a
 * per-draw render cost (perf_gl_features.c covers that) - one-shot/setup-phase costs that #128's
 * correctness tests never measured: GLSL shader compile+link time, FBO render-target switch cost, display
 * list compile vs replay vs immediate-mode cost, and VBO-backed vs client-array draw cost (the correctness
 * of VBO draws was confirmed identical in gl_feature_vbo_correctness_test.c - this measures whether using
 * one actually buys anything on this driver, or costs something, since neither was ever measured here).
 *
 * Same methodology as Tests/perf_methods.c / perf_gl_features.c: mach_absolute_time, warmup() burn, N
 * repeated timed operations, p10 headline, same METRIC line format for Tools/perf_compare.py.
 *
 * Usage: perf_gl_pipeline [iterations per metric, default 500]
 * Build:  gcc -arch ppc -std=gnu99 -w -o perf_gl_pipeline perf_gl_pipeline.c -framework OpenGL
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mach/mach_time.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>

#define W 64
#define H 64

static double ticks_to_us;
static double now_us(void) { return (double)mach_absolute_time() * ticks_to_us; }
static void warmup(void) { double t0 = now_us(); volatile double x = 1.0; while (now_us() - t0 < 700000.0) { int k; for (k = 0; k < 1000; k++) x = x * 1.0000001 + 0.5; } }
static int cmp_d(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }

static void report_metric(const char *name, double *s, int n) {
    qsort(s, n, sizeof(double), cmp_d);
    printf("METRIC %s n=%d min_us=%.2f p10_us=%.2f median_us=%.2f p90_us=%.2f max_us=%.2f\n", name, n, s[0], s[(int)(n * 0.1)], s[n / 2], s[(int)(n * 0.9)], s[n - 1]);
}

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 500, warm = 10, i;
    mach_timebase_info_data_t tb; double *samp;
    mach_timebase_info(&tb); ticks_to_us = (double)tb.numer / tb.denom / 1000.0;
    setvbuf(stdout, NULL, _IONBF, 0);
    samp = malloc(N * sizeof(double));

    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize,32, (CGLPixelFormatAttribute)0 };
    CGLError err = CGLChoosePixelFormat(attrs, &pf, &npix);
    if (err || npix == 0 || !pf) { fprintf(stderr, "ChoosePixelFormat failed\n"); return 1; }
    CGLContextObj ctx = NULL; err = CGLCreateContext(pf, NULL, &ctx);
    if (err) { fprintf(stderr, "CreateContext failed\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pbuf = NULL; err = CGLCreatePBuffer(W, H, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf);
    if (err) { fprintf(stderr, "CreatePBuffer failed\n"); return 1; }
    err = CGLSetCurrentContext(ctx); if (err) { fprintf(stderr, "SetCurrentContext failed\n"); return 1; }
    err = CGLSetPBuffer(ctx, pbuf, 0, 0, 0); if (err) { fprintf(stderr, "SetPBuffer failed\n"); return 1; }
    glViewport(0, 0, W, H);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();

    {
        int dN = argc > 1 ? atoi(argv[1]) : 2000; double tg=0,tb_=0,te=0,td=0,tt=0; double t0,t1;
        for (i = 0; i < 20 + dN; i++) {
            int rec = i >= 20; double a,b,c,d,e;
            a = now_us(); GLuint list = glGenLists(1); glNewList(list, GL_COMPILE); b = now_us();
            int q; for (q=0;q<100;q++) { glBegin(GL_TRIANGLES); glVertex2f(-0.8f,-0.8f); glVertex2f(0.8f,-0.8f); glVertex2f(0,0.8f); glEnd(); }
            c = now_us(); glEndList(); d = now_us(); glDeleteLists(list, 1); e = now_us();
            if (rec) { tg += b-a; tb_ += c-b; te += d-c; td += e-d; tt += d-a; }
        }
        printf("per iter us: gen+newlist %.3f  items(300v+100b+100e) %.3f  endlist %.3f  (compile total %.3f)  deletelists %.3f\n", tg/dN, tb_/dN, te/dN, tt/dN, td/dN);
    }
    return 0;
}
