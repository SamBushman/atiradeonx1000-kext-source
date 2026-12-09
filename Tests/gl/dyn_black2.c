/* dyn_black2.c - reduced copy of glsl_probe.c render() for #23 defect 1 bisection. */
/* glsl_probe.c - GLSL front-end probe for the Tiger OpenGL 2.x backport (tiger-opengl2-backport #10 #12 #13 #14 #15).
 * Compiles small shaders, prints compile status + info log, and for the ones that link also renders and checks pixels.
 * Build on the G5: gcc -o glsl_probe glsl_probe.c -framework OpenGL -framework GLUT        Run from a GUI session. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
typedef char GLch;
static int win; static int vm;
static GLuint mk(GLenum type, const char *src, int *ok, const char *tag) {
    GLuint s = glCreateShader(type); GLint st = 0, len = 0; char log[2048]; log[0] = 0;
    glShaderSource(s, 1, (const GLch **)&src, NULL); glCompileShader(s);
    if (vm & 1) st = 1; else { glGetShaderiv(s, GL_COMPILE_STATUS, &st); glGetShaderInfoLog(s, sizeof(log) - 1, &len, log); }
    if (!(vm & 16)) printf("  %s %s: compile %s%s%s\n", tag, type == GL_VERTEX_SHADER ? "VS" : "FS", st ? "OK" : "FAILED", len ? " log: " : "", len ? log : "");
    { char *n; while ((n = strchr(log, '\n'))) *n = ' '; }
    *ok = st; return s;
}
static const char *VS_PASS = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }\n";
/* Draw a full-window quad with FS (and VS), read the centre pixel, compare with the expected rgb. */
static const char *only_filter = 0;
static int render(const char *tag, const char *vs, const char *fs, int er, int eg, int eb, int points) {
    int ok1, ok2; GLuint v, f, p; GLint linked = 0; unsigned char px[4] = {7,7,7,7}; char log[1024]; GLint len = 0;
    if (only_filter && !strstr(tag, only_filter)) return 1;
    if (!(vm & 16)) printf("[%s]\n", tag);
    v = mk(GL_VERTEX_SHADER, vs, &ok1, tag); f = mk(GL_FRAGMENT_SHADER, fs, &ok2, tag);
    if (!ok1 || !ok2) { printf("  RESULT %s: compile failed\n", tag); return 0; }
    p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); if (vm & 2) linked = 1; else { glGetProgramiv(p, GL_LINK_STATUS, &linked);
    glGetProgramInfoLog(p, sizeof(log) - 1, &len, log); } if (len) { char *n; while ((n = strchr(log, '\n'))) *n = ' '; }
    if (!(vm & 16)) printf("  link %s%s%s\n", linked ? "OK" : "FAILED", len ? " log: " : "", len ? log : "");
    if (!linked) { printf("  RESULT %s: link failed\n", tag); return 0; }
    if (vm & 32) usleep(300000); glUseProgram(p); if (!(vm & 4)) { glViewport(0, 0, 64, 64); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); }
    if (!(vm & 512)) glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); if (!(vm & 256)) glColor4f(1, 1, 1, 1);
    if (points) { glEnable(GL_POINT_SPRITE_ARB); glTexEnvi(GL_POINT_SPRITE_ARB, GL_COORD_REPLACE_ARB, GL_TRUE); glPointSize(64.0f); glBegin(GL_POINTS); glVertex2f(0, 0); glEnd(); }
    else if (vm & 128) { glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd(); }
    else { glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1); glTexCoord2f(1,1); glVertex2f(1,1); glTexCoord2f(0,1); glVertex2f(-1,1); glEnd(); }
    if (vm & 8) glUseProgram(0); glFinish(); if (!(vm & 8)) glUseProgram(0); glReadBuffer(GL_BACK); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    printf("  RESULT %s: pixel %u,%u,%u expect %d,%d,%d %s  (glGetError 0x%04x)\n", tag, px[0], px[1], px[2], er, eg, eb,
           (abs(px[0]-er) <= 2 && abs(px[1]-eg) <= 2 && abs(px[2]-eb) <= 2) ? "OK" : "WRONG", glGetError());
    return 1;
}
static void runtests(void) {
    if (vm & 1024) printf("GL_VERSION %s\n", glGetString(GL_VERSION));
    if (vm & 2048) render("pre-plain", VS_PASS, "void main(){ gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    if (!(vm & 4096)) render("ctl-dyn-110", VS_PASS, "float a[3];\nvoid main(){ a[0] = 0.0; a[1] = 0.5; a[2] = 1.0; int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(a[i], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ctl-after-dyn-110", VS_PASS, "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ctl-after-dyn2-110", VS_PASS, "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n", 255, 0, 0, 0);
}
static void display(void) { static int done; if (done) return; done = 1; runtests(); printf("DONE\n"); exit(0); }
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0); if (argc > 1) vm = atoi(argv[1]);
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH); glutInitWindowSize(64, 64); win = glutCreateWindow("dyn_black2");
    glutDisplayFunc(display); glutMainLoop(); return 0;
}
