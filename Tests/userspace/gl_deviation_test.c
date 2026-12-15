/* gl_deviation_test.c - asserts the DOCUMENTED behaviour of the deviations in Userspace/DEVIATIONS.md that had no test (Dec 15 2026):
 *   D01/D02/D07  GL_VERSION "2.1 ATI-1.4.19", GL_SHADING_LANGUAGE_VERSION "1.20", GL_EXTENSIONS = the expected list (Tests/evidence/gl_extensions_expected_rebuilt.txt,
 *                the 88 names of the installed rebuilt stack, Dec 8) incl. the three backport additions; every expected name present, no extra name.
 *   D29 (#305)   _PPParserGetPart: #define replacement texts of 250..1000 bytes compile and give the right value (stock overruns a 260-byte local for >= 260).
 *   D30/D31 (#306/#307) constant matrix / array operands in a fragment shader give the right components (record of the path the rebuilt fixes; whether the
 *                shader actually reaches the fixed line is NOT established - a PASS here shows the documented result, not that the path was hit).
 * Run (G5, pbuffer, no GUI): gl_deviation_test [expected_extensions_file]   Exit 0 = all PASS.
 * Build: gcc -o gl_deviation_test gl_deviation_test.c -framework OpenGL */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#define W 64
typedef char GLch;
static int bad = 0, total = 0;
static void check(int ok, const char *fmt, const char *a, const char *b) { total++; if (!ok) bad++; printf("  %s ", ok ? "OK   " : "WRONG"); printf(fmt, a, b); printf("\n"); }
static GLuint mk(GLenum type, const char *src, int *ok) {
    GLuint s = glCreateShader(type); GLint st = 0; glShaderSource(s, 1, (const GLch **)&src, NULL); glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &st); *ok = st; return s;
}
/* draw a full-viewport quad with FS, return the centre pixel; returns 0 when compile/link failed */
static int shade(const char *fs, unsigned char px[4]) {
    static const char *vs = "void main(){ gl_Position = ftransform(); }\n";
    int ok1, ok2; GLint linked = 0; GLuint v = mk(GL_VERTEX_SHADER, vs, &ok1), f = mk(GL_FRAGMENT_SHADER, fs, &ok2), p;
    if (!ok1 || !ok2) return 0;
    p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &linked);
    if (!linked) return 0;
    glUseProgram(p); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd();
    glFinish(); glUseProgram(0); glReadPixels(W/2, W/2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glDeleteProgram(p); glDeleteShader(v); glDeleteShader(f);
    return 1;
}
static void expect_px(const char *tag, const char *fs, int er, int eg, int eb) {
    unsigned char px[4] = {7,7,7,7}; char buf[64];
    total++;
    if (!shade(fs, px)) { bad++; printf("  WRONG %s: compile/link failed\n", tag); return; }
    sprintf(buf, "got %u,%u,%u expect %d,%d,%d", px[0], px[1], px[2], er, eg, eb);
    if (abs(px[0]-er) <= 2 && abs(px[1]-eg) <= 2 && abs(px[2]-eb) <= 2) printf("  OK    %s: %s\n", tag, buf); else { bad++; printf("  WRONG %s: %s\n", tag, buf); }
}
int main(int argc, char **argv) {
    CGLPixelFormatObj pf; GLint npix = 0; CGLContextObj ctx = NULL; CGLPBufferObj pbuf = NULL; CGLError err;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    const char *extfile = argc > 1 ? argv[1] : "gl_extensions_expected_rebuilt.txt";
    setvbuf(stdout, NULL, _IONBF, 0);
    err = CGLChoosePixelFormat(attrs, &pf, &npix); if (err || !npix) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    err = CGLCreateContext(pf, NULL, &ctx); if (err) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    if (CGLCreatePBuffer(W, W, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf) || CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL pbuffer\n"); return 1; }
    glViewport(0, 0, W, W); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    printf("[D07 version strings]\n");
    check(!strcmp((const char *)glGetString(GL_VERSION), "2.1 ATI-1.4.19"), "GL_VERSION '%s' expect '%s'", (const char *)glGetString(GL_VERSION), "2.1 ATI-1.4.19");
    check(!strcmp((const char *)glGetString(0x8B8C), "1.20"), "GL_SHADING_LANGUAGE_VERSION '%s' expect '%s'", (const char *)glGetString(0x8B8C), "1.20");
    printf("[D01/D02 GL_EXTENSIONS]\n");
    {
        const char *e = (const char *)glGetString(GL_EXTENSIONS); FILE *f = fopen(extfile, "r"); char line[256]; int nexp = 0, missing = 0, extra = 0;
        char *have = strdup(e); char *tok;
        if (!f) { total++; bad++; printf("  WRONG cannot open expected list %s\n", extfile); }
        else {
            while (fgets(line, sizeof line, f)) {
                char *nl = strchr(line, '\n'); char pat[260];
                if (nl) *nl = 0; if (strncmp(line, "GL_", 3)) continue; nexp++;
                sprintf(pat, " %s ", line);
                { char *hv = malloc(strlen(e) + 3); sprintf(hv, " %s ", e); if (!strstr(hv, pat)) { missing++; printf("  missing %s\n", line); } free(hv); }
            }
            rewind(f);
            for (tok = strtok(have, " "); tok; tok = strtok(NULL, " ")) {
                int found = 0; rewind(f);
                while (fgets(line, sizeof line, f)) { char *nl = strchr(line, '\n'); if (nl) *nl = 0; if (!strcmp(line, tok)) { found = 1; break; } }
                if (!found) { extra++; printf("  extra %s\n", tok); }
            }
            fclose(f);
            { char b1[32], b2[32]; sprintf(b1, "%d", missing); sprintf(b2, "%d", extra); check(missing == 0 && extra == 0, "expected-list names missing=%s extra=%s", b1, b2); }
            { const char *add[3] = {"GL_ARB_texture_non_power_of_two", "GL_ARB_draw_buffers", "GL_EXT_texture_sRGB"}; int i; char *hv = malloc(strlen(e) + 3); sprintf(hv, " %s ", e);
              for (i = 0; i < 3; i++) { char pat[96]; sprintf(pat, " %s ", add[i]); check(strstr(hv, pat) != NULL, "%s advertised%s", add[i], ""); } free(hv); }
        }
    }
    printf("[D29 #305 long #define replacement text]\n");
    {
        static const int lens[] = {250, 258, 259, 260, 261, 270, 300, 400, 1000}; int i;
        for (i = 0; i < (int)(sizeof lens / sizeof lens[0]); i++) {
            static char fs[4096]; char tag[40]; int n = 0, L = lens[i], k;
            n += sprintf(fs + n, "#define V (1.0");
            /* pad the replacement text to L bytes with "+0.0" groups, then close */
            k = L - (int)strlen("(1.0") - 1; while (k >= 4) { n += sprintf(fs + n, "+0.0"); k -= 4; } while (k-- > 0) fs[n++] = ' ';
            n += sprintf(fs + n, ")\nvoid main(){ gl_FragColor = vec4(V, 0.0, 0.0, 1.0); }\n");
            sprintf(tag, "macro-len-%d", L);
            expect_px(tag, fs, 255, 0, 0);
        }
    }
    printf("[D30/D31 #306/#307 constant matrix and array operands (path reach NOT established)]\n");
    expect_px("const-mat4-index", "const mat4 M = mat4(0.0,0.0,0.0,0.0, 0.0,0.0,1.0,0.0, 0.0,0.0,0.0,0.0, 0.5,0.0,0.0,0.0);\nvoid main(){ gl_FragColor = vec4(M[1][2], M[3][0], M[0][0], 1.0); }\n", 255, 128, 0);
    expect_px("const-mat3-mul", "const mat3 M = mat3(1.0,0.0,0.0, 0.0,0.5,0.0, 0.0,0.0,0.25);\nvoid main(){ vec3 v = M * vec3(1.0, 1.0, 1.0); gl_FragColor = vec4(v, 1.0); }\n", 255, 128, 64);
    expect_px("const-vec4-lanes", "const vec4 C = vec4(1.0, 0.5, 0.25, 0.0);\nvoid main(){ gl_FragColor = vec4(C.x, C.y, C.z, 1.0); }\n", 255, 128, 64);
    printf("RESULT: %s (%d wrong of %d checks)\n", bad ? "FAIL" : "PASS", bad, total);
    return bad ? 1 : 0;
}
