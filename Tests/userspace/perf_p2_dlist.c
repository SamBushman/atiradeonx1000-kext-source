/* perf_p2_dlist.c - PERF_PLAN P2 (4/4): display-list compile and call. Lists of 10 / 100 / 1000 immediate-mode vertices (GL_TRIANGLES, glColor3f+glVertex3f each) and a
 * 50-state-change list (glEnable/glDisable/glColor/glLineWidth mix). One iteration of "compile" = glGenLists, glNewList(GL_COMPILE), the commands, glEndList, glFinish;
 * "call" = glCallList + glFinish (the list is called 5 times per sample, time divided by 5 to stay above timer granularity); "call.nofinish" = glCallList x5 without a
 * glFinish inside the timer (CPU-side cost only), the finish follows after t1.
 * METRIC p2.dlist.<kind>.<n>.compile | .call | .call_nofinish.   Usage: perf_p2_dlist [iterations, default 200]
 * Build (G5, Tiger): gcc -arch ppc -std=gnu99 -w -o perf_p2_dlist perf_p2_dlist.c -framework OpenGL */
#include "perf_p2_common.h"

static void emit(int kind, int n, int salt) {
    int j;
    if (kind == 0) { glBegin(GL_TRIANGLES); for (j = 0; j < n; j++) { float t = (float)((j * 37 + salt) & 255) / 256.0f; glColor3f(t, 1.0f - t, 0.5f); glVertex3f(t - 0.5f, 0.5f - t * 0.5f, 0.0f); } glEnd(); }
    else for (j = 0; j < n; j++) { switch (j & 3) { case 0: glEnable(GL_BLEND); break; case 1: glColor4f((float)((j + salt) & 7) / 8.0f, 0.5f, 0.25f, 1.0f); break; case 2: glDisable(GL_BLEND); break; default: glLineWidth(1.0f + (float)(j & 3)); } }
}

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 200, c, i, r; double *tc = malloc(N * sizeof(double)), *tk = malloc(N * sizeof(double)), *tn = malloc(N * sizeof(double));
    static const int KIND[4] = { 0, 0, 0, 1 }, CNT[4] = { 10, 99, 999, 50 };
    static const char *KN[4] = { "verts", "verts", "verts", "states" };
    if (p2_ctx(64, 64)) return 1;
    printf("perf_p2_dlist: %d iterations per case\n", N);
    for (c = 0; c < 4; c++) {
        char nm[96];
        for (i = -5; i < N; i++) {
            GLuint l; double t0, t1, t2, t3;
            glFinish(); t0 = p2_now();
            l = glGenLists(1); glNewList(l, GL_COMPILE); emit(KIND[c], CNT[c], i); glEndList(); glFinish(); t1 = p2_now();
            for (r = 0; r < 5; r++) glCallList(l); glFinish(); t2 = p2_now();
            for (r = 0; r < 5; r++) glCallList(l); t3 = p2_now(); glFinish();
            if (i >= 0) { tc[i] = t1 - t0; tk[i] = (t2 - t1) / 5.0; tn[i] = (t3 - t2) / 5.0; }
            glDeleteLists(l, 1); glDisable(GL_BLEND);
        }
        sprintf(nm, "p2.dlist.%s.%d.compile", KN[c], CNT[c]); p2_metric(nm, tc, N);
        sprintf(nm, "p2.dlist.%s.%d.call", KN[c], CNT[c]); p2_metric(nm, tk, N);
        sprintf(nm, "p2.dlist.%s.%d.call_nofinish", KN[c], CNT[c]); p2_metric(nm, tn, N);
    }
    printf("RESULT perf_p2_dlist done\n");
    return 0;
}
