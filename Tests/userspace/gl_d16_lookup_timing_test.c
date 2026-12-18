/* gl_d16_lookup_timing_test.c - D16 (#336/#338): cost of NOT-FOUND uniform/attribute lookups (BindingTable::Find{Client,Attrib}BindingLocationByName).
 * Builds a program with many uniforms (mat4 array, float array, struct-free vec4s) and attributes, then times glGetUniformLocation / glGetAttribLocation
 * for names that do not exist (plain, array-suffixed, member-suffixed). Prints ns/call per name class. Compare the same binary on two userspace sets
 * (stock vs head): the documented target is "no more than a few x stock" (the unfixed #15 loops were 17.7x / 12x). Fork G, Dec 15.
 * Build: gcc -std=gnu99 -O1 -w -o gl_d16_lookup_timing_test gl_d16_lookup_timing_test.c -framework OpenGL   Run: gl_d16_lookup_timing_test [CALLS=20000] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
typedef char GLch;
static double now(void) { struct timeval t; gettimeofday(&t, 0); return t.tv_sec * 1e6 + t.tv_usec; }
int main(int argc, char **argv) {
    int calls = argc > 1 ? atoi(argv[1]) : 20000;
    CGLPixelFormatObj pf; GLint npix = 0; CGLContextObj ctx = NULL; CGLPBufferObj pbuf = NULL;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL ctx\n"); return 1; }
    if (CGLCreatePBuffer(64, 64, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf) || CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL pbuffer\n"); return 1; }
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("GL_VERSION %s\n", glGetString(GL_VERSION));
    static const char *vs = "attribute vec4 a0; attribute vec4 a1; attribute vec4 a2; attribute vec4 a3; uniform mat4 m[4]; uniform vec4 u0, u1, u2, u3, u4, u5, u6, u7; uniform float f[16];\n"
        "void main(){ gl_Position = m[1] * a0 + a1 + a2 + a3 + u0 + u1 + u2 + u3 + u4 + u5 + u6 + u7 + vec4(f[3]); }\n";
    static const char *fs = "uniform vec4 c0, c1, c2, c3; uniform mat3 n[3]; void main(){ gl_FragColor = c0 + c1 + c2 + c3 + vec4(n[1][1], 1.0); }\n";
    GLuint v = glCreateShader(GL_VERTEX_SHADER), f = glCreateShader(GL_FRAGMENT_SHADER), p = glCreateProgram(); GLint ok = 0;
    glShaderSource(v, 1, (const GLch **)&vs, NULL); glCompileShader(v); glShaderSource(f, 1, (const GLch **)&fs, NULL); glCompileShader(f);
    glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { printf("RESULT link failed\n"); return 1; }
    static const char *names[] = { "nothere", "m[9]", "m[1].x", "u0.nope", "f[40]", "n[1][2]x", "zz_long_name_not_present_in_program_0123456789" };
    for (int pass = 0; pass < 2; pass++) {
        for (unsigned i = 0; i < sizeof names / sizeof *names; i++) {
            volatile GLint r = 0; double t0 = now();
            for (int k = 0; k < calls; k++) r = pass ? glGetAttribLocation(p, names[i]) : glGetUniformLocation(p, names[i]);
            double t1 = now();
            printf("RESULT %s '%s' ret=%d ns_per_call=%.0f\n", pass ? "attrib " : "uniform", names[i], (int)r, (t1 - t0) * 1000.0 / calls);
        }
    }
    return 0;
}
