/* gl_feature_renderer_switch_test.c - tiger-opengl2-backport #27: regression test.
 * A program that indexes a local array with a run-time index (ARL) makes the GLEngine switch to the software renderer and back. The stock
 * _gleSwitchToNonRevertRenderer selected the primitive/vertex-submit functions BEFORE storing the new hardware-mode flag (ctx+0x7580), so after the
 * switch back the engine kept writing software-transformed vertices while the driver dispatched the hardware inline primitives: the next
 * glClear + glBegin(GL_QUADS) drew garbage (black).  Sequence per case: draw with the dyn program (red expected), bind a plain green program,
 * glClear, draw a quad (green expected).  Also the same after a plain first program (control) and with a glViewport after the clear (the old
 * "healing" call).  Fails ("RESULT: FAIL") on a GLEngine without the ordering fix. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/gl.h>

extern void *gl_window_make_ctx(int w, int h);   /* gl_window_ctx.m */
static const char *VS = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; }\n";
static const char *FS_DYN = "float a[3];\nvoid main(){ a[0] = 0.0; a[1] = 0.5; a[2] = 1.0; int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(a[i], 0.0, 0.0, 1.0); }\n";
static const char *FS_PLAIN = "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n";
static const char *FS_GREEN = "void main(){ gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }\n";

static GLuint mk(GLenum type, const char *src) {
    GLuint s = glCreateShader(type); glShaderSource(s, 1, &src, NULL); glCompileShader(s); return s;
}
static GLuint prog(const char *fs) {
    GLuint p = glCreateProgram(); glAttachShader(p, mk(GL_VERTEX_SHADER, VS)); glAttachShader(p, mk(GL_FRAGMENT_SHADER, fs)); glLinkProgram(p);
    GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok); return ok ? p : 0;
}
static void quad(void) { glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd(); }
static void centre(unsigned char *px) { glFinish(); glReadPixels(16, 16, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); }

static int check(const char *what, const unsigned char *px, int r, int g, int b) {
    int okc = (abs(px[0] - r) < 8 && abs(px[1] - g) < 8 && abs(px[2] - b) < 8);
    printf("%-52s got %3u,%3u,%3u want %3d,%3d,%3d %s\n", what, px[0], px[1], px[2], r, g, b, okc ? "OK" : "MISMATCH");
    return !okc;
}
static void setup(void) {
    glViewport(0, 0, 32, 32); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glClearColor(0, 0, 0, 1); glDisable(GL_DEPTH_TEST);
}
/* first program -> bind green -> clear -> (optional glViewport) -> draw */
static int scenario(const char *name, GLuint first, GLuint green, int viewportAfterClear) {
    unsigned char px[4] = {7,7,7,7}; char what[96]; int bad = 0;
    glUseProgram(first); glClear(GL_COLOR_BUFFER_BIT); glColor4f(1,1,1,1); glUseProgram(first); quad(); glUseProgram(0); centre(px);
    snprintf(what, sizeof what, "%s: first draw", name); bad += check(what, px, 255, 0, 0);
    glUseProgram(green); glClear(GL_COLOR_BUFFER_BIT);
    if (viewportAfterClear) glViewport(0, 0, 32, 32);
    glColor4f(1,1,1,1); glUseProgram(green); quad(); glUseProgram(0); centre(px);
    snprintf(what, sizeof what, "%s: green after clear%s", name, viewportAfterClear ? " + glViewport" : "");
    bad += check(what, px, 0, 255, 0);
    glUseProgram(0);
    return bad;
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    /* an on-screen window drawable (like the GLUT probe that found #27): the software-renderer round trip is only exercised there; run from the Aqua session (Terminal) */
    if (!gl_window_make_ctx(32, 32)) { fprintf(stderr, "FAIL gl_window_make_ctx\n"); return 1; }
    glReadBuffer(GL_BACK);
    const char *glv = (const char *)glGetString(GL_VERSION);
    printf("GL_VERSION %s\n", glv ? glv : "?");
    if (!glv || glv[0] != '2') { printf("SKIP: run-time array indexing needs the GLSL 1.20 backport\nRESULT: PASS (skipped)\n"); return 0; }

    setup();
    GLuint dyn = prog(FS_DYN), plain = prog(FS_PLAIN), green = prog(FS_GREEN);
    if (!dyn || !plain || !green) { printf("FAIL: program link failed (dyn=%u plain=%u green=%u)\n", dyn, plain, green); return 1; }
    int bad = 0;
    bad += scenario("control (plain first)", plain, green, 0);
    bad += scenario("dyn first", dyn, green, 0);
    bad += scenario("dyn first", dyn, green, 1);
    bad += scenario("dyn first, repeated", dyn, green, 0);
    printf("RESULT: %s (%d mismatches)\n", bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
