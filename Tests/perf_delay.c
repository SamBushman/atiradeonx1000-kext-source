/* perf_delay.c - slow-state investigation (Dec 3): perf_baseline's clear+flush / draw+flush / readback sequence with an optional sleep between the clear flush and the draw,
 * timing ONLY the draw's glFlush (and the draw call loop separately).  Usage: perf_delay ITER D1 [D2 ...]  (delays in microseconds; each iteration cycles through the list)
 * Prints per-delay median of: draw-loop CPU time, glFlush time, and total. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
static double now_ms(void) { struct timeval tv; gettimeofday(&tv, 0); return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0; }
static int cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
static double med(double *v, int n) { qsort(v, n, sizeof *v, cmp); return v[n / 2]; }
int main(int argc, char **argv) {
    int N = atoi(argv[1]), nd = argc - 2, i, q, d; int D[16]; double *cpu[16], *fl[16]; int cnt[16] = {0}; GLubyte px[256 * 256 * 4];
    for (d = 0; d < nd; d++) { D[d] = atoi(argv[2 + d]); cpu[d] = malloc(N * sizeof(double)); fl[d] = malloc(N * sizeof(double)); }
    for (i = 0; i < N; i++) {
        GLint npix = 0; CGLPixelFormatObj pf; CGLContextObj ctx; CGLPBufferObj pb; double t0, t1, t2; d = i % nd;
        CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
        if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx) || CGLCreatePBuffer(256, 256, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) return 1;
        CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
        glViewport(0, 0, 256, 256); glClearColor(.25f, .5f, .75f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glFlush();
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1, 1, -1, 1, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        if (D[d]) usleep(D[d]);
        t0 = now_ms();
        for (q = 0; q < 100; q++) { glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(-.8f, -.8f); glColor3f(0, 1, 0); glVertex2f(.8f, -.8f); glColor3f(0, 0, 1); glVertex2f(0, .8f); glEnd(); }
        t1 = now_ms(); glFlush(); t2 = now_ms();
        cpu[d][cnt[d]] = t1 - t0; fl[d][cnt[d]] = t2 - t1; cnt[d]++;
        glReadPixels(0, 0, 256, 256, GL_RGBA, GL_UNSIGNED_BYTE, px);
        CGLSetCurrentContext(NULL); CGLDestroyContext(ctx); CGLDestroyPBuffer(pb); CGLDestroyPixelFormat(pf);
    }
    for (d = 0; d < nd; d++) printf("delay %6d us: draw-calls %.3f ms, glFlush %.3f ms (n=%d)\n", D[d], med(cpu[d], cnt[d]), med(fl[d], cnt[d]), cnt[d]);
    return 0;
}
