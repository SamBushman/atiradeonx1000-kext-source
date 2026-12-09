/* dyn_black_probe.c - #23 defect 1: after a program that indexes an array with a run-time index has drawn, the NEXT draw is black.
 * Each scenario runs in a fresh process state order: draw sequence of programs, reading the centre pixel after every draw.
 * Build on the G5: gcc -o dyn_black_probe dyn_black_probe.c -framework OpenGL -framework GLUT. Run from a GUI session. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
typedef char GLch;
static const char *VS = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; }\n";
static const char *VS_TC = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }\n";
static int vsv, qv, sv, uav, slp, bfc;
static const char *FS_DYN = "float a[3];\nvoid main(){ a[0] = 0.0; a[1] = 0.5; a[2] = 1.0; int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(a[i], 0.0, 0.0, 1.0); }\n";
static const char *FS_PLAIN = "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n";
static const char *FS_PLAIN2 = "void main(){ gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }\n";
static GLuint mk1(GLenum type, const char *src) {
    GLuint s = glCreateShader(type); GLint st = 0, len = 0; char log[2048]; log[0] = 0;
    glShaderSource(s, 1, (const GLch **)&src, NULL); glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &st); glGetShaderInfoLog(s, sizeof(log) - 1, &len, log);
    return s;
}
static GLuint prog(const char *fs) {
    GLuint v, f, p; GLint linked = 0, len = 0; char log[1024];
    v = mk1(GL_VERTEX_SHADER, vsv ? VS_TC : VS); f = mk1(GL_FRAGMENT_SHADER, fs);
    p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &linked);
    glGetProgramInfoLog(p, sizeof(log) - 1, &len, log); return p;
}
static void setup(void) { glViewport(0, 0, 64, 64); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glClearColor(0, 0, 0, 1); }
static void quad(void) { glBegin(GL_QUADS); if (qv) glTexCoord2f(0,0); glVertex2f(-1,-1); if (qv) glTexCoord2f(1,0); glVertex2f(1,-1); if (qv) glTexCoord2f(1,1); glVertex2f(1,1); if (qv) glTexCoord2f(0,1); glVertex2f(-1,1); glEnd(); }
static void draw(const char *what, GLuint p, int flush) {
    unsigned char px[4] = {7,7,7,7};
    if (bfc) glUseProgram(p); if (bfc == 4) glFinish(); if (bfc == 5) glClear(GL_DEPTH_BUFFER_BIT); if (bfc == 6) { glViewport(0,0,64,64); } if (bfc == 7) { glClear(GL_COLOR_BUFFER_BIT); glClear(GL_COLOR_BUFFER_BIT); } if (bfc == 8) glFlush(); if (bfc == 3) { unsigned char q[4] = {7,7,7,7}; glClear(GL_COLOR_BUFFER_BIT); glFinish(); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, q); printf("      (after clear: %u,%u,%u)\n", q[0], q[1], q[2]); } if (sv) setup(); if (bfc != 4 && bfc != 5 && bfc != 6 && bfc != 8) glClear(GL_COLOR_BUFFER_BIT); else if (bfc == 4 || bfc == 5 || bfc == 6 || bfc == 8) { glClear(GL_COLOR_BUFFER_BIT); } glColor4f(1, 1, 1, 1); glUseProgram(p); if (bfc == 9) glFinish(); if (bfc == 10) glViewport(0,0,64,64); if (bfc == 11) glClear(GL_COLOR_BUFFER_BIT); if (bfc == 12) glFlush(); if (bfc == 13) glColor4f(1,1,1,1); quad(); if (bfc == 2) { unsigned char q[4] = {7,7,7,7}; glFinish(); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, q); printf("      (after 1st quad: %u,%u,%u)\n", q[0], q[1], q[2]); quad(); } if (!uav) glUseProgram(0);
    if (flush == 1) glFlush(); else if (flush == 2) glFinish();
    glFinish(); if (uav) glUseProgram(0); glReadBuffer(GL_BACK); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    printf("    %-34s pixel %3u,%3u,%3u err 0x%04x\n", what, px[0], px[1], px[2], glGetError()); fflush(stdout); if (slp) usleep(slp * 1000);
}
static void ffdraw(void) { unsigned char px[4] = {7,7,7,7}; glClear(GL_COLOR_BUFFER_BIT); glUseProgram(0); glColor4f(0, 0, 1, 1); quad(); glFinish(); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); printf("    %-34s pixel %3u,%3u,%3u\n", "(fixed function draw)", px[0], px[1], px[2]); }
static void scenario(const char *name, const char **seq, int *useDyn, int n) {
    int i; printf("[%s]\n", name);
    for (i = 0; i < n; i++) draw(seq[i], prog(useDyn[i] == 1 ? FS_DYN : useDyn[i] == 2 ? FS_PLAIN2 : FS_PLAIN), 0);
}
static const char *FS_UDYN = "uniform float u[3];\nvoid main(){ int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(u[i], 0.0, 0.0, 1.0); }\n";
static const char *FS_LOOP = "void main(){ float s = 0.0; for (int k = 0; k < 3; k++) s += 0.25; gl_FragColor = vec4(s + 0.25, 0.0, 0.0, 1.0); }\n";
static const char *FS_GREEN = "void main(){ gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }\n";
static int bcmode;
static void bindclear(const char *what, GLuint p) {
    unsigned char px[4] = {7,7,7,7};
    glUseProgram(p); if (bcmode == 1) { glEnable(GL_SCISSOR_TEST); glScissor(1, 1, 62, 62); } if (bcmode == 2) glDisable(GL_DITHER); if (bcmode == 3) glDisable(GL_DEPTH_TEST); glClear(GL_COLOR_BUFFER_BIT); if (bcmode == 1) glDisable(GL_SCISSOR_TEST); glColor4f(1, 1, 1, 1); glUseProgram(p); quad(); glFinish(); glUseProgram(0);
    glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); printf("    %-44s pixel %3u,%3u,%3u\n", what, px[0], px[1], px[2]);
}
static const char *FS_LONG = "void main(){ vec4 c = gl_Color; for (int k = 0; k < 1; k++) { } c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; c = c*0.99+0.01; gl_FragColor = vec4(c.r, 0.0, 0.0, 1.0); }\n";
static const char *FS_BRANCH = "void main(){ float r = 0.0; if (gl_Color.g > 0.5) r = 1.0; else r = 0.5; gl_FragColor = vec4(r, 0.0, 0.0, 1.0); }\n";
static const char *FS_DLOOP = "void main(){ float s = 0.0; int n = int(gl_Color.r * 3.0); for (int k = 0; k < n; k++) s += 0.25; gl_FragColor = vec4(s + 0.25, 0.0, 0.0, 1.0); }\n";
static const char *FS_CONSTIDX = "float a[3];\nvoid main(){ a[0] = 0.0; a[1] = 0.5; a[2] = 1.0; gl_FragColor = vec4(a[2], 0.0, 0.0, 1.0); }\n";
static char fs_big[16384];
static const char *bigprog(int n) {
    int i; strcpy(fs_big, "void main(){ vec4 c = gl_Color; ");
    for (i = 0; i < n; i++) strcat(fs_big, "c = c * 0.995 + 0.004; ");
    strcat(fs_big, "gl_FragColor = vec4(c.r, 0.0, 0.0, 1.0); }\n"); return fs_big;
}
static void sizes(void) {
    static int n; static const int ns[] = {20, 40, 60, 70, 100, 150, 250};
    GLuint g = prog(FS_GREEN); int k;
    setup(); printf("[Z plain program of N madd -> green (green expected)]\n");
    for (k = 0; k < 7; k++) { n = ns[k]; draw("big", prog(bigprog(n)), 0); printf("    ^ N=%d\n", n); bindclear("big -> green", g); }
}
static GLuint prog2(const char *vs, const char *fs) {
    GLuint v = mk1(GL_VERTEX_SHADER, vs), f = mk1(GL_FRAGMENT_SHADER, fs), p = glCreateProgram();
    glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); return p;
}
static void general(void) {
    const char *vs_tc = "varying vec4 t0; varying vec4 t1; void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; t0 = gl_Color; t1 = gl_Color * 0.5; gl_TexCoord[0] = gl_MultiTexCoord0; gl_TexCoord[1] = gl_MultiTexCoord0; }\n";
    GLuint g = prog(FS_GREEN); setup();
    printf("[G other first programs (no array) -> bind green, clear, draw; green expected]\n");
    draw("varyings t0,t1,texcoords", prog2(vs_tc, "varying vec4 t0; varying vec4 t1; void main(){ gl_FragColor = t0 + t1 + gl_TexCoord[0] + gl_TexCoord[1]; }\n"), 0); bindclear("varyings -> green", g);
    draw("texture-less 4 texcoords", prog2("void main(){ gl_Position = ftransform(); gl_TexCoord[0] = gl_MultiTexCoord0; gl_TexCoord[1] = gl_MultiTexCoord1; gl_TexCoord[2] = gl_MultiTexCoord2; gl_TexCoord[3] = gl_MultiTexCoord3; }\n", "void main(){ gl_FragColor = gl_TexCoord[0] + gl_TexCoord[1] + gl_TexCoord[2] + gl_TexCoord[3]; }\n"), 0); bindclear("4 texcoords -> green", g);
    draw("fragment depth write", prog(FS_BRANCH), 0); bindclear("branch -> green", g);
    draw("dyn", prog(FS_DYN), 0); bindclear("dyn -> green", g);
}
static void variants2(void) {
    GLuint g = prog(FS_GREEN);
    setup(); printf("[W first program kinds, then bind green + clear + draw (green expected)]\n");
    draw("long (40 madd)", prog(FS_LONG), 0); bindclear("long -> green", g);
    draw("branch (if/else)", prog(FS_BRANCH), 0); bindclear("branch -> green", g);
    draw("dynamic-bound loop", prog(FS_DLOOP), 0); bindclear("dloop -> green", g);
    draw("local array, constant index", prog(FS_CONSTIDX), 0); bindclear("const-index array -> green", g);
    draw("local array, dynamic index", prog(FS_DYN), 0); bindclear("dyn array -> green", g);
}
static void postcall(int m) {
    switch (m) {
    case 0: break;
    case 1: glViewport(0, 0, 64, 64); break;
    case 2: glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE); break;
    case 3: glDepthMask(GL_TRUE); break;
    case 4: glEnable(GL_DEPTH_TEST); glDisable(GL_DEPTH_TEST); break;
    case 5: glEnable(GL_BLEND); glDisable(GL_BLEND); break;
    case 6: glEnable(GL_CULL_FACE); glDisable(GL_CULL_FACE); break;
    case 7: glMatrixMode(GL_MODELVIEW); glLoadIdentity(); break;
    case 8: glScissor(0, 0, 64, 64); break;
    case 9: glDepthFunc(GL_LESS); break;
    case 10: glDisable(GL_SCISSOR_TEST); break;
    case 11: glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); break;
    case 12: glEnable(GL_DEPTH_TEST); break;
    case 13: glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); break;
    case 14: glActiveTexture(GL_TEXTURE0 + 1); glActiveTexture(GL_TEXTURE0); break;
    case 15: glDisable(GL_LIGHTING); break;
    }
}
static void state_sweep(void) {
    GLuint d = prog(FS_DYN), g = prog(FS_GREEN), pl = prog(FS_PLAIN); static int m; (void)pl;
    setup(); printf("[S state call between clear and draw (green expected 0,255,0)]\n");
    for (m = (getenv("DB_POST") ? atoi(getenv("DB_POST")) : 0); m <= (getenv("DB_POST") ? atoi(getenv("DB_POST")) : 15); m++) {
        static unsigned char px[16];
        draw("first", getenv("DB_FIRST") ? pl : d, 0);
        glUseProgram(g); glClear(GL_COLOR_BUFFER_BIT); postcall(m); glColor4f(1,1,1,1); glUseProgram(g); quad(); glFinish(); glUseProgram(0);
        glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); printf("    postcall %2d                               pixel %3u,%3u,%3u\n", m, px[0], px[1], px[2]);
    }
}
static void variants(void) {
    GLuint d = prog(FS_DYN), g = prog(FS_GREEN), ud = prog(FS_UDYN), lp = prog(FS_LOOP), pl = prog(FS_PLAIN);
    if (getenv("DB_BCMODE")) bcmode = atoi(getenv("DB_BCMODE"));
    setup(); printf("[V bind-before-clear after various first programs (expect green 0,255,0 unless noted)]\n");
    draw("warm", pl, 0); bindclear("plain -> green (control)", g);
    draw("dyn local array", d, 0); bindclear("dyn -> green", g);
    draw("dyn local array", d, 0); bindclear("dyn -> green again (same objects)", g);
    draw("dyn local array", d, 0); bindclear("dyn -> plain(red expected 255,0,0)", pl);
    draw("uniform array dyn index", ud, 0); bindclear("uniform-dyn -> green", g);
    draw("loop (static bounds)", lp, 0); bindclear("loop -> green", g);
    draw("dyn local array", d, 0); bindclear("dyn -> fresh green program", prog(FS_GREEN));
    draw("dyn local array", d, 0); bindclear("dyn -> dyn (red expected)", d);
    draw("dyn local array", d, 0); { unsigned char px[4] = {7,7,7,7}; glUseProgram(0); glClear(GL_COLOR_BUFFER_BIT); glColor4f(0,0,1,1); quad(); glFinish(); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); printf("    %-44s pixel %3u,%3u,%3u\n", "dyn -> fixed function (blue expected)", px[0], px[1], px[2]); }
}
static void runtests(void) {
    GLuint pd, pp, pq; (void)pd; (void)pp; (void)pq;
    printf("GL_VERSION %s | RENDERER %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));
    if (getenv("DB_GENERAL")) { general(); printf("DONE\n"); fflush(stdout); exit(0); }
    if (getenv("DB_SIZES")) { sizes(); printf("DONE\n"); fflush(stdout); exit(0); }
    if (getenv("DB_SWEEP")) { state_sweep(); printf("DONE\n"); fflush(stdout); exit(0); }
    if (getenv("DB_VARIANTS2")) { variants2(); printf("DONE\n"); fflush(stdout); exit(0); }
    if (getenv("DB_VARIANTS")) { variants(); printf("DONE\n"); fflush(stdout); exit(0); }
    setup();
    printf("variant vs=%d quad=%d setupEachDraw=%d\n", vsv, qv, sv);
    { const char *s_[] = {"dyn", "plain (new program)", "plain (new program)", "plain2 (new program)"}; int u[] = {1, 0, 0, 2}; scenario("B dyn then new plain programs", s_, u, 4); }
    printf("DONE\n"); fflush(stdout); exit(0);
}
static int usetimer = 1;
static void display(void) { static int done; if (!usetimer && !done) { done = 1; runtests(); } }
int main(int argc, char **argv) {
    glutInit(&argc, argv); if (argc > 1) vsv = atoi(argv[1]); if (argc > 2) qv = atoi(argv[2]); if (argc > 3) sv = atoi(argv[3]); if (argc > 4) uav = atoi(argv[4]); if (argc > 6) slp = atoi(argv[6]); if (argc > 7) bfc = atoi(argv[7]); glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE); glutInitWindowSize(64, 64); glutCreateWindow("dyn_black");
    glutDisplayFunc(display); if (argc > 5 && atoi(argv[5])) usetimer = 0; else glutTimerFunc(100, (void (*)(int))runtests, 0); glutMainLoop(); return 0;
}
