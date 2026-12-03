/* perf_csw.c - slow-state investigation (Dec 3): one context, N rounds of (100 triangles + glFlush); prints per-flush wall time and the process' voluntary/involuntary
 * context switches, page faults and user/system time per round (getrusage), to see whether the slow state makes the submit BLOCK (voluntary context switch) in the kernel.
 * Usage: perf_csw [N]. */
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
static double now_ms(void) { struct timeval tv; gettimeofday(&tv, 0); return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0; }
int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 3000, i, q, mode; GLint npix = 0; CGLPixelFormatObj pf; CGLContextObj ctx; CGLPBufferObj pb; struct rusage a, b; double t0, t1;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx) || CGLCreatePBuffer(256, 256, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) return 1;
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0); glViewport(0, 0, 256, 256);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1, 1, -1, 1, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    for (mode = 0; mode < 2; mode++) {          /* mode 0: 100 triangles + flush; mode 1: flush only (nothing pending) */
        glClear(GL_COLOR_BUFFER_BIT); glFlush();
        getrusage(RUSAGE_SELF, &a); t0 = now_ms();
        for (i = 0; i < N; i++) { if (mode == 0) for (q = 0; q < 100; q++) { glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(-.8f, -.8f); glColor3f(0, 1, 0); glVertex2f(.8f, -.8f); glColor3f(0, 0, 1); glVertex2f(0, .8f); glEnd(); } glFlush(); }
        t1 = now_ms(); getrusage(RUSAGE_SELF, &b);
        printf("%s: %.1f us/round wall | vcsw %.3f ivcsw %.3f faults %.3f per round | user %.1f sys %.1f us/round\n", mode ? "flush only    " : "100tri + flush", (t1 - t0) * 1000 / N,
               (double)(b.ru_nvcsw - a.ru_nvcsw) / N, (double)(b.ru_nivcsw - a.ru_nivcsw) / N, (double)(b.ru_minflt - a.ru_minflt) / N,
               ((b.ru_utime.tv_sec - a.ru_utime.tv_sec) * 1e6 + (b.ru_utime.tv_usec - a.ru_utime.tv_usec)) / N, ((b.ru_stime.tv_sec - a.ru_stime.tv_sec) * 1e6 + (b.ru_stime.tv_usec - a.ru_stime.tv_usec)) / N);
    }
    return 0;
}
