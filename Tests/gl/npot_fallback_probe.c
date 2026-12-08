/* NPOT software-fallback caps probe (#9, Dec 8 2026): does an NPOT texture the hardware driver refuses (mirrored wrap)
 * switch the context to the software renderer, and does a later NPOT glTexImage2D then fail with GL_INVALID_VALUE?
 * Build (Tiger): gcc -o npot_fallback_probe npot_fallback_probe.c -framework OpenGL -framework GLUT */
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>

static void quad(void) {
    glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(2,0); glVertex2f(1,-1);
    glTexCoord2f(2,2); glVertex2f(1,1); glTexCoord2f(0,2); glVertex2f(-1,1); glEnd();
}
static void upload(const char *tag, GLuint t, int w, int h, GLenum wrap, GLenum filt) {
    unsigned char *d = malloc(w * h * 4); GLenum e; int i;
    for (i = 0; i < w * h; i++) { d[4*i] = (i % w) * 2; d[4*i+1] = (i / w) * 4; d[4*i+2] = 128; d[4*i+3] = 255; }
    glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glGetError(); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); e = glGetError();
    printf("  %-28s glTexImage2D %dx%d -> error 0x%04x (%s)\n", tag, w, h, e, e == 0 ? "ok" : (e == 0x501 ? "GL_INVALID_VALUE" : "other"));
    free(d);
}
static void draw(const char *tag) {
    unsigned char px[4]; GLenum e;
    glViewport(0, 0, 64, 64); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); quad(); glDisable(GL_TEXTURE_2D);
    glFinish(); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); e = glGetError();
    printf("  %-28s draw: centre %u,%u,%u error 0x%04x renderer \"%s\"\n", tag, px[0], px[1], px[2], e, (const char *)glGetString(GL_RENDERER));
}
static void display(void) {
    GLuint t[4]; glGenTextures(4, t);
    printf("start renderer \"%s\" ARB_npot=%s\n", (const char *)glGetString(GL_RENDERER), strstr((const char *)glGetString(GL_EXTENSIONS), "GL_ARB_texture_non_power_of_two") ? "yes" : "no");
    printf("[F1] NPOT CLAMP texture before any fallback\n"); upload("NPOT 100x60 CLAMP", t[0], 100, 60, GL_CLAMP_TO_EDGE, GL_NEAREST); draw("NPOT 100x60 CLAMP");
    printf("[F2] NPOT MIRRORED_REPEAT (hardware refuses -> fallback expected)\n"); upload("NPOT 100x60 MIRROR", t[1], 100, 60, GL_MIRRORED_REPEAT, GL_NEAREST); draw("NPOT 100x60 MIRROR");
    printf("[F3] NPOT specified after the mirrored draw\n"); upload("NPOT 80x40 CLAMP", t[2], 80, 40, GL_CLAMP_TO_EDGE, GL_NEAREST); draw("NPOT 80x40 CLAMP");
    printf("[F4] NPOT REPEAT after the mirrored draw\n"); upload("NPOT 90x50 REPEAT", t[3], 90, 50, GL_REPEAT, GL_NEAREST); draw("NPOT 90x50 REPEAT");
    fflush(stdout); exit(0);
}
int main(int argc, char **argv) {
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(64, 64); glutCreateWindow("npot_fallback_probe");
    glutDisplayFunc(display); glutShowWindow(); glutMainLoop(); return 0;
}
