/* perf_p2_arbprog.c - PERF_PLAN P2 (3/4): glProgramStringARB load time (GL_ARB_vertex_program and GL_ARB_fragment_program) at three program sizes; one iteration = glGenProgramsARB,
 * glBindProgramARB, glProgramStringARB (text changes every iteration to defeat a cache), query GL_PROGRAM_ERROR_POSITION_ARB, glDeleteProgramsARB.
 * METRIC p2.arbprog.vp.<n>ins / p2.arbprog.fp.<n>ins.   Usage: perf_p2_arbprog [iterations, default 200]
 * Build (G5, Tiger): gcc -arch ppc -std=gnu99 -w -o perf_p2_arbprog perf_p2_arbprog.c -framework OpenGL */
#include "perf_p2_common.h"

static const int SIZES[3] = { 4, 24, 64 };

static int genvp(char *b, int n, int salt) {
    char *p = b; int i;
    p += sprintf(p, "!!ARBvp1.0\nPARAM c[4] = { program.local[0..3] };\nTEMP r;\nATTRIB pos = vertex.position;\nMOV r, pos;\nMAD r, r, c[0], {%d.5, 0, 0, 0};\n", salt);
    for (i = 0; i < n; i++) p += sprintf(p, "MAD r, r, c[%d], c[%d];\n", i & 3, (i + 1) & 3);
    p += sprintf(p, "MOV result.position, r;\nEND\n");
    return (int)(p - b);
}
static int genfp(char *b, int n, int salt) {
    char *p = b; int i;
    p += sprintf(p, "!!ARBfp1.0\nPARAM c[4] = { program.local[0..3] };\nTEMP r;\nMOV r, fragment.color;\nMAD r, r, c[0], {%d.25, 0, 0, 0};\n", salt);
    for (i = 0; i < n; i++) p += sprintf(p, "MAD r, r, c[%d], c[%d];\n", i & 3, (i + 2) & 3);
    p += sprintf(p, "MOV result.color, r;\nEND\n");
    return (int)(p - b);
}

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 200, k, s, i, bad = 0; static char txt[32768]; double *samp = malloc(N * sizeof(double));
    if (p2_ctx(64, 64)) return 1;
    printf("perf_p2_arbprog: %d iterations per size\n", N);
    for (k = 0; k < 2; k++) {
        GLenum tgt = k ? GL_FRAGMENT_PROGRAM_ARB : GL_VERTEX_PROGRAM_ARB;
        for (s = 0; s < 3; s++) {
            char nm[96];
            for (i = -5; i < N; i++) {
                GLuint id; GLint pos = -1; int len; double t0, t1;
                len = k ? genfp(txt, SIZES[s], i + 1000) : genvp(txt, SIZES[s], i + 1000);
                glGenProgramsARB(1, &id); glBindProgramARB(tgt, id);
                t0 = p2_now(); glProgramStringARB(tgt, GL_PROGRAM_FORMAT_ASCII_ARB, len, txt); t1 = p2_now();
                glGetIntegerv(GL_PROGRAM_ERROR_POSITION_ARB, &pos); if (pos != -1) bad++;
                if (i >= 0) samp[i] = t1 - t0;
                glDeleteProgramsARB(1, &id);
            }
            sprintf(nm, "p2.arbprog.%s.%dins", k ? "fp" : "vp", SIZES[s]); p2_metric(nm, samp, N);
        }
    }
    printf("RESULT perf_p2_arbprog failures=%d (program error position != -1 counts, expected 0)\n", bad);
    return bad ? 2 : 0;
}
