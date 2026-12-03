/* draw_loop.c - one pbuffer context, then N rounds of the perf_baseline draw phase (100 x glBegin/3 x (glColor3f+glVertex2f)/glEnd, then glFlush): prints the median ms per round and sleeps SECS
 * seconds at the end so that `sample PID` can be attached.  Usage: draw_loop N [SECS]   (issue: slow-state investigation, Dec 3) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
static double now_ms(void) { struct timeval tv; gettimeofday(&tv, 0); return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0; }
static int cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 2000, secs = argc > 2 ? atoi(argv[2]) : 0, i, q; GLint npix = 0; CGLPixelFormatObj pf; CGLContextObj ctx; CGLPBufferObj pb;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    static double t[100000];
    if (N > 100000) N = 100000;
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx) || CGLCreatePBuffer(256, 256, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) { fprintf(stderr, "setup failed\n"); return 1; }
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
    glViewport(0, 0, 256, 256); glClearColor(.25f, .5f, .75f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glFlush();
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1, 1, -1, 1, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    for (i = 0; i < N; i++) {
        double t0 = now_ms();
        for (q = 0; q < 100; q++) { glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(-.8f, -.8f); glColor3f(0, 1, 0); glVertex2f(.8f, -.8f); glColor3f(0, 0, 1); glVertex2f(0, .8f); glEnd(); }
        glFlush(); t[i] = now_ms() - t0;
    }
    qsort(t, N, sizeof t[0], cmp);
    printf("draw_loop: %d rounds in one context: min %.3f median %.3f max %.3f ms\n", N, t[0], t[N / 2], t[N - 1]);
    fflush(stdout); if (secs) sleep(secs);
    return 0;
}
