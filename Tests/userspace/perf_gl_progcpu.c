/* perf_gl_progcpu.c (name of the binary: perf_gl_progcpu) - issue #315: phase split of the GLSL program-switch loop of perf_gl_statechange
 * (CPU cost of 100 glUseProgram+drawquad pairs between glFinish calls, us per pair).
 *
 * Same methodology as the other perf_gl_*.c files: mach_absolute_time, warmup, N timed repetitions, p10
 * headline, METRIC line format for Tools/perf_compare.py.
 *
 * Usage: perf_gl_progcpu [iterations, default 20000] [mode: 0 alternate, 1 same program]
 * Build:  gcc -arch ppc -std=gnu99 -w -o perf_gl_progcpu perf_gl_progcpu.c -framework OpenGL
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mach/mach_time.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#ifndef GL_SAMPLES_PASSED_ARB
#define GL_SAMPLES_PASSED_ARB 0x8914
#endif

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

static void drawquad(void) { glBegin(GL_QUADS); glVertex2f(-0.9f,-0.9f); glVertex2f(0.9f,-0.9f); glVertex2f(0.9f,0.9f); glVertex2f(-0.9f,0.9f); glEnd(); }

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 20000, mode = argc > 2 ? atoi(argv[2]) : 0, warm = 200, i;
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
    glDisable(GL_DEPTH_TEST);
    glColor3f(1,1,1);
    const char *vsrc = "#version 110\nvoid main() { gl_Position = gl_Vertex; }\n";
    const char *fsrc0 = "#version 110\nvoid main() { gl_FragColor = vec4(1.0,0.0,0.0,1.0); }\n";
    const char *fsrc1 = "#version 110\nvoid main() { gl_FragColor = vec4(0.0,1.0,0.0,1.0); }\n";
    GLuint vs = glCreateShader(GL_VERTEX_SHADER); glShaderSource(vs,1,&vsrc,NULL); glCompileShader(vs);
    GLuint fs0 = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fs0,1,&fsrc0,NULL); glCompileShader(fs0);
    GLuint fs1 = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fs1,1,&fsrc1,NULL); glCompileShader(fs1);
    GLuint p0 = glCreateProgram(); glAttachShader(p0,vs); glAttachShader(p0,fs0); glLinkProgram(p0);
    GLuint p1 = glCreateProgram(); glAttachShader(p1,vs); glAttachShader(p1,fs1); glLinkProgram(p1);
    glUseProgram(p0);
    /* CPU-only view: BATCH use+draw pairs between two glFinish calls (the kernel round trip stays out of the timed window) */
    {
        enum { BATCH = 100 };
        double acc = 0, accu = 0; int rep;
        for (rep = 0; rep < warm + N; rep++) {
            int q; double t0 = now_us(), tu_ = 0, a, b;
            for (q = 0; q < BATCH; q++) {
                a = now_us(); glUseProgram(mode ? p0 : (q & 1 ? p1 : p0)); b = now_us(); tu_ += b - a;
                drawquad();
            }
            double t1 = now_us(); glFinish();
            if (rep >= warm) { acc += t1 - t0; accu += tu_; }
        }
        printf("progcpu mode=%d per use+draw pair us: %.4f (of which glUseProgram incl. timer %.4f)\n", mode, acc / N / BATCH, accu / N / BATCH);
    }
    return 0;
}
