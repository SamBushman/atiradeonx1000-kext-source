/* perf_p2_lookup_smoke.c - validity check for gl_lookup_count_interpose.dylib: tiny program that links one GLSL program, makes 100 found + 100 not-found uniform lookups
 * and 100 not-found + 100 found attrib lookups, and 10 CGLFlushDrawable calls. Expected GLCOUNT: uniform calls=200 notfound=100, attrib calls=200 notfound=100, cglflush=10.
 * Build (G5): /usr/bin/gcc -arch ppc -std=gnu99 -w -o perf_p2_lookup_smoke perf_p2_lookup_smoke.c -framework OpenGL */
#include "perf_p2_common.h"
int main(void) {
    static const char *vs = "attribute vec4 a0; uniform vec4 u0; void main(){ gl_Position = a0 + u0; }\n", *fs = "void main(){ gl_FragColor = vec4(1.0); }\n";
    GLhandleARB v, f, p; GLint ok = 0; int k, nfu = 0, nfa = 0;
    if (p2_ctx(64, 64)) return 1;
    v = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB); f = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB); p = glCreateProgramObjectARB();
    glShaderSourceARB(v, 1, &vs, NULL); glShaderSourceARB(f, 1, &fs, NULL); glCompileShaderARB(v); glCompileShaderARB(f);
    glAttachObjectARB(p, v); glAttachObjectARB(p, f); glBindAttribLocationARB(p, 0, "a0"); glLinkProgramARB(p); glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &ok);
    if (!ok) { printf("RESULT link failed\n"); return 1; }
    for (k = 0; k < 100; k++) {
        if (glGetUniformLocation(p, "u0") == -1) nfu++; if (glGetUniformLocation(p, "nothere") == -1) nfu++;
        if (glGetAttribLocation(p, "a0") == -1) nfa++; if (glGetAttribLocation(p, "nothere") == -1) nfa++;
    }
    for (k = 0; k < 10; k++) CGLFlushDrawable(CGLGetCurrentContext());
    printf("RESULT lookup_smoke direct_notfound uniform=%d attrib=%d (expect 100/100)\n", nfu, nfa);
    return 0;
}
