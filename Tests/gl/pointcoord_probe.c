/* OpenGL 2.x backport (tiger-opengl2-backport #14): gl_PointCoord (GLSL 1.20). Draws a 32px GL_POINTS sprite with a 1.20 shader that outputs
 * vec4(gl_PointCoord,0,1) and compares against a 1.10 shader reading gl_TexCoord[0] with GL_COORD_REPLACE on unit 0 (the established,
 * working path). Also checks that gl_PointCoord is rejected under #version 110.
 * Build (Tiger): gcc -o pointcoord_probe pointcoord_probe.c -framework OpenGL -framework GLUT */
#include <stdio.h>
#include <stdlib.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>
#ifndef GL_POINT_SPRITE
#define GL_POINT_SPRITE 0x8861
#define GL_COORD_REPLACE 0x8862
#endif
static int bad = 0, total = 0;
static GLhandleARB mk(GLenum t, const char *src, int *okp) {
    GLhandleARB s = glCreateShaderObjectARB(t); GLint ok = 0; char log[1024] = "";
    glShaderSourceARB(s, 1, &src, NULL); glCompileShaderARB(s);
    glGetObjectParameterivARB(s, GL_OBJECT_COMPILE_STATUS_ARB, &ok); glGetInfoLogARB(s, sizeof log, NULL, log);
    if (!ok) printf("  compile log: %s\n", log);
    *okp = ok; return s;
}
static GLhandleARB prog(const char *fs, int *okp) {
    int ok1, ok2; GLint linked = 0;
    GLhandleARB vs = mk(GL_VERTEX_SHADER_ARB, "void main(){gl_Position=ftransform();gl_PointSize=32.0;}", &ok1);
    GLhandleARB f = mk(GL_FRAGMENT_SHADER_ARB, fs, &ok2);
    GLhandleARB p = glCreateProgramObjectARB();
    glAttachObjectARB(p, vs); glAttachObjectARB(p, f); glLinkProgramARB(p);
    glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &linked);
    *okp = ok1 && ok2 && linked; return p;
}
static void draw(GLhandleARB p, int replace0, unsigned char px[4][4]) {
    static const int off[4][2] = {{-12,0},{12,0},{0,12},{0,-12}}; int i;
    glViewport(0,0,128,128); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0,128,0,128,-1,1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_POINT_SPRITE);
    glActiveTexture(GL_TEXTURE0); glTexEnvi(GL_POINT_SPRITE, GL_COORD_REPLACE, replace0 ? GL_TRUE : GL_FALSE);
    glUseProgramObjectARB(p); glEnable(GL_VERTEX_PROGRAM_POINT_SIZE_ARB);
    glBegin(GL_POINTS); glVertex2f(64, 64); glEnd();
    glUseProgramObjectARB(0); glFinish();
    glReadBuffer(GL_BACK); glPixelStorei(GL_PACK_ALIGNMENT, 1);
    for (i = 0; i < 4; i++) glReadPixels(64 + off[i][0], 64 + off[i][1], 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px[i]);
}
static void runtests(void) {
    int ok120, ok110, okref, i; unsigned char a[4][4], b[4][4];
    const char *names[4] = {"left", "right", "top", "bottom"};
    GLhandleARB pr = prog("#version 120\nvoid main(){gl_FragColor=vec4(gl_PointCoord,0.0,1.0);}", &ok120);
    GLhandleARB ref = prog("void main(){gl_FragColor=vec4(gl_TexCoord[0].xy,0.0,1.0);}", &okref);
    GLhandleARB neg = prog("void main(){gl_FragColor=vec4(gl_PointCoord,0.0,1.0);}", &ok110);
    total++; if (ok110) { bad++; printf("  RESULT gl_PointCoord-110-rejected: WRONG (compiled)\n"); } else printf("  RESULT gl_PointCoord-110-rejected: OK\n");
    total++; if (!ok120 || !okref) { bad++; printf("  RESULT build: WRONG (120 ok=%d ref ok=%d)\n", ok120, okref); return; }
    draw(ref, 1, b); draw(pr, 0, a);
    for (i = 0; i < 4; i++) {
        int ok = abs(a[i][0]-b[i][0]) <= 6 && abs(a[i][1]-b[i][1]) <= 6;
        total++; if (!ok) bad++;
        printf("  RESULT pointcoord-%s: got %d,%d expect(ref) %d,%d %s\n", names[i], a[i][0], a[i][1], b[i][0], b[i][1], ok ? "OK" : "WRONG");
    }
    { int nz = (a[1][0] > a[0][0] + 40); total++; if (!nz) bad++; printf("  RESULT pointcoord-varies-across-sprite: %s\n", nz ? "OK" : "WRONG"); }
    printf("SUMMARY pointcoord_probe: %d checks, %d wrong\n", total, bad);
}
int main(int argc, char **argv) {
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE); glutInitWindowSize(128, 128); glutCreateWindow("pc");
    runtests(); return bad ? 1 : 0;
}
