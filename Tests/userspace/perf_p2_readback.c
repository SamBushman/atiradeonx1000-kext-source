/* perf_p2_readback.c - PERF_PLAN P2 (2/4): glReadPixels at 64x64, 512x512, 1920x1080 in RGBA/GL_UNSIGNED_BYTE, BGRA/GL_UNSIGNED_BYTE and BGRA/GL_UNSIGNED_INT_8_8_8_8_REV
 * (the native fast path on Mac OS X). The pbuffer is cleared + a quad drawn before each read so the read cannot hit an unchanged-surface shortcut; glFinish before the
 * timer starts so only the transfer is measured. METRIC p2.readback.<w>x<h>.<format>.<type>.
 * Usage: perf_p2_readback [iterations, default 200; the 1920x1080 case runs max(20, N/5) iterations]
 * Build (G5, Tiger): gcc -arch ppc -std=gnu99 -w -o perf_p2_readback perf_p2_readback.c -framework OpenGL */
#include "perf_p2_common.h"

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 200, c, f, i;
    static const int W[3] = { 64, 512, 1920 }, H[3] = { 64, 512, 1080 };
    static const GLenum FMT[3] = { GL_RGBA, GL_BGRA, GL_BGRA }, TYP[3] = { GL_UNSIGNED_BYTE, GL_UNSIGNED_BYTE, GL_UNSIGNED_INT_8_8_8_8_REV };
    static const char *FN[3] = { "rgba.ubyte", "bgra.ubyte", "bgra.8888rev" };
    GLubyte *buf = malloc(1920 * 1080 * 4 + 64); double *samp;
    if (p2_ctx(1920, 1080)) return 1;
    samp = malloc(N * sizeof(double));
    printf("perf_p2_readback: %d iterations (large size max(20,N/5)), pbuffer 1920x1080\n", N);
    for (c = 0; c < 3; c++) for (f = 0; f < 3; f++) {
        int n = c == 2 ? (N / 5 > 20 ? N / 5 : 20) : N; char nm[96];
        glViewport(0, 0, W[c], H[c]);
        for (i = -5; i < n; i++) {
            double t0, t1; float g = (float)(i & 15) / 16.0f;
            glClearColor(g, 0.25f, 0.5f, 1.0f); glClear(GL_COLOR_BUFFER_BIT);
            glColor3f(1.0f - g, g, 0.5f); glBegin(GL_QUADS); glVertex2f(-0.5f, -0.5f); glVertex2f(0.5f, -0.5f); glVertex2f(0.5f, 0.5f); glVertex2f(-0.5f, 0.5f); glEnd();
            glFinish();
            t0 = p2_now(); glReadPixels(0, 0, W[c], H[c], FMT[f], TYP[f], buf); t1 = p2_now();
            if (i >= 0) samp[i] = t1 - t0;
        }
        sprintf(nm, "p2.readback.%dx%d.%s", W[c], H[c], FN[f]); p2_metric(nm, samp, n);
        printf("CHECK %s px0=%02x%02x%02x%02x\n", nm, buf[0], buf[1], buf[2], buf[3]);
    }
    printf("RESULT perf_p2_readback done\n");
    return 0;
}
