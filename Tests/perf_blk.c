/* perf_blk.c - slow-state investigation (Dec 3): per fresh-context iteration (as perf_baseline: clear+flush, then 100 triangles + glFlush) report, for the draw's glFlush only, the mean WALL time
 * and the mean CPU time (user+sys, getrusage) so that wall - cpu = time spent BLOCKED inside the kernel call.  Usage: perf_blk [N] */
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
static double now_us(void) { struct timeval tv; gettimeofday(&tv, 0); return tv.tv_sec * 1e6 + tv.tv_usec; }
static double cpu_us(void) { struct rusage r; getrusage(RUSAGE_SELF, &r); return (r.ru_utime.tv_sec + r.ru_stime.tv_sec) * 1e6 + r.ru_utime.tv_usec + r.ru_stime.tv_usec; }
static double sys_us(void) { struct rusage r; getrusage(RUSAGE_SELF, &r); return r.ru_stime.tv_sec * 1e6 + r.ru_stime.tv_usec; }
int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 400, i, q; double wall = 0, cpu = 0, sys = 0;
    for (i = 0; i < N; i++) {
        GLint npix = 0; CGLPixelFormatObj pf; CGLContextObj ctx; CGLPBufferObj pb; double w0, w1, c0, c1, s0, s1;
        CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
        if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx) || CGLCreatePBuffer(256, 256, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) return 1;
        CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
        glViewport(0, 0, 256, 256); glClearColor(.25f, .5f, .75f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glFlush();
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1, 1, -1, 1, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        for (q = 0; q < 100; q++) { glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(-.8f, -.8f); glColor3f(0, 1, 0); glVertex2f(.8f, -.8f); glColor3f(0, 0, 1); glVertex2f(0, .8f); glEnd(); }
        s0 = sys_us(); c0 = cpu_us(); w0 = now_us(); glFlush(); w1 = now_us(); c1 = cpu_us(); s1 = sys_us();
        wall += w1 - w0; cpu += c1 - c0; sys += s1 - s0;
        CGLSetCurrentContext(NULL); CGLDestroyContext(ctx); CGLDestroyPBuffer(pb); CGLDestroyPixelFormat(pf);
    }
    printf("draw glFlush: wall %.1f us, cpu(user+sys) %.1f us (sys %.1f), blocked = wall-cpu = %.1f us  (mean of %d)\n", wall / N, cpu / N, sys / N, (wall - cpu) / N, N);
    return 0;
}
