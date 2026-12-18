/* perf_p2_shader.c - PERF_PLAN P2 (1/4): GLSL compile + link time at five shader sizes (GL_ARB_shader_objects entry points, so it runs on both the
 * 1.5 stock driver and the head set). One iteration = create 2 shaders + program, glShaderSource, glCompileShader (vertex + fragment), glAttachShader,
 * glLinkProgram, then query COMPILE/LINK status (forces completion), then delete. A literal that changes every iteration defeats any source cache.
 * METRIC p2.shader.s<k>.<stmts>stmt.compile | .link | .total   (microseconds per iteration, median/p10/p90 over N)
 * Usage: perf_p2_shader [iterations, default 200]
 * Build (G5, Tiger): gcc -arch ppc -std=gnu99 -w -o perf_p2_shader perf_p2_shader.c -framework OpenGL */
#include "perf_p2_common.h"

static const int SIZES[5] = { 4, 12, 32, 64, 128 };      /* multiply-add statements in the fragment shader (the vertex shader gets half) */

static void gen(char *vs, char *fs, int stmts, int salt) {
    char *p; int i;
    p = vs; p += sprintf(p, "uniform vec4 u[8]; uniform mat4 m; attribute vec4 a0; varying vec4 v;\nvoid main(){ vec4 a = a0 + vec4(%d.5);\n", salt);
    for (i = 0; i < (stmts + 1) / 2; i++) p += sprintf(p, "  a = a * u[%d] + u[%d];\n", i & 7, (i * 3 + 1) & 7);
    sprintf(p, "  v = a; gl_Position = m * a; }\n");
    p = fs; p += sprintf(p, "uniform vec4 u[8]; varying vec4 v;\nvoid main(){ vec4 a = v + vec4(%d.25);\n", salt);
    for (i = 0; i < stmts; i++) p += sprintf(p, "  a = a * u[%d] + u[%d];\n", i & 7, (i * 5 + 2) & 7);
    sprintf(p, "  gl_FragColor = a; }\n");
}

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 200, s, i, bad = 0;
    double *tc = malloc(N * sizeof(double)), *tl = malloc(N * sizeof(double)), *tt = malloc(N * sizeof(double));
    static char vs[65536], fs[65536];
    if (p2_ctx(64, 64)) return 1;
    printf("perf_p2_shader: %d iterations per size\n", N);
    for (s = 0; s < 5; s++) {
        char nm[96];
        for (i = -5; i < N; i++) {                    /* five warm-up iterations */
            GLhandleARB v, f, p; GLint ok = 0; const char *sv = vs, *sf = fs; double t0, t1, t2;
            gen(vs, fs, SIZES[s], i + 1000);
            t0 = p2_now();
            v = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB); f = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB); p = glCreateProgramObjectARB();
            glShaderSourceARB(v, 1, &sv, NULL); glShaderSourceARB(f, 1, &sf, NULL);
            glCompileShaderARB(v); glCompileShaderARB(f);
            glGetObjectParameterivARB(v, GL_OBJECT_COMPILE_STATUS_ARB, &ok); if (!ok) bad++;
            glGetObjectParameterivARB(f, GL_OBJECT_COMPILE_STATUS_ARB, &ok); if (!ok) bad++;
            t1 = p2_now();
            glAttachObjectARB(p, v); glAttachObjectARB(p, f); glLinkProgramARB(p);
            glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &ok); if (!ok) bad++;
            t2 = p2_now();
            if (i >= 0) { tc[i] = t1 - t0; tl[i] = t2 - t1; tt[i] = t2 - t0; }
            glDeleteObjectARB(p); glDeleteObjectARB(v); glDeleteObjectARB(f);
        }
        sprintf(nm, "p2.shader.s%d.%dstmt.compile", s, SIZES[s]); p2_metric(nm, tc, N);
        sprintf(nm, "p2.shader.s%d.%dstmt.link", s, SIZES[s]); p2_metric(nm, tl, N);
        sprintf(nm, "p2.shader.s%d.%dstmt.total", s, SIZES[s]); p2_metric(nm, tt, N);
    }
    printf("RESULT perf_p2_shader failures=%d (compile/link status 0 counts, expected 0)\n", bad);
    return bad ? 2 : 0;
}
