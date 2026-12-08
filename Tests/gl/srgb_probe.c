/* OpenGL 2.x backport (tiger-opengl2-backport #16): self-checking sRGB texture probe.
 * A texel stored as GL_SRGB8[_ALPHA8] must be linearised before filtering/shading: 8-bit sRGB value v -> linear.
 * Drawn with GL_REPLACE into the window and read back. Control: GL_RGBA8 with the same bytes must read back unchanged.
 * Build (Tiger): gcc -o srgb_probe srgb_probe.c -framework OpenGL -framework GLUT */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>
#ifndef GL_SRGB8
#define GL_SRGB 0x8C40
#define GL_SRGB8 0x8C41
#define GL_SRGB_ALPHA 0x8C42
#define GL_SRGB8_ALPHA8 0x8C43
#define GL_SLUMINANCE8_ALPHA8 0x8C45
#define GL_SLUMINANCE8 0x8C47
#define GL_COMPRESSED_SRGB 0x8C48
#define GL_COMPRESSED_SRGB_ALPHA 0x8C49
#endif
static int bad = 0, total = 0;
static int lin(int v) { double c = v / 255.0; c = c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4); return (int)(c * 255.0 + 0.5); }
static void quad(void) {
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1);
    glTexCoord2f(1,1); glVertex2f(1,1);   glTexCoord2f(0,1); glVertex2f(-1,1);
    glEnd();
}
static void one(const char *name, GLint ifmt, GLenum fmt, int v, int expect, int filter) {
    unsigned char texels[4 * 4 * 4], p[4] = {9,9,9,9}; GLuint t; int i, err;
    for (i = 0; i < 16; i++) { texels[i*4] = texels[i*4+1] = texels[i*4+2] = v; texels[i*4+3] = 255; }
    if (fmt == GL_LUMINANCE) for (i = 0; i < 16; i++) texels[i] = v;
    if (fmt == GL_LUMINANCE_ALPHA) for (i = 0; i < 16; i++) { texels[i*2] = v; texels[i*2+1] = 255; }
    if (fmt == GL_RGB) for (i = 0; i < 16; i++) { texels[i*3] = texels[i*3+1] = texels[i*3+2] = v; }
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    while (glGetError() != GL_NO_ERROR) {}
    glTexImage2D(GL_TEXTURE_2D, 0, ifmt, 4, 4, 0, fmt, GL_UNSIGNED_BYTE, texels);
    err = glGetError();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glViewport(0, 0, 128, 128); glClearColor(0.5f,0.5f,0.5f,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); glColor4f(1,1,1,1);
    quad(); glDisable(GL_TEXTURE_2D); glFinish();
    glReadBuffer(GL_BACK); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(64, 64, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p);
    total++; { int ok = err == GL_NO_ERROR && abs(p[0] - expect) <= 3 && abs(p[1] - expect) <= 3 && abs(p[2] - expect) <= 3; if (!ok) bad++;
    printf("  RESULT %s v=%d: got %d,%d,%d expect %d glerr=0x%x %s\n", name, v, p[0], p[1], p[2], expect, err, ok ? "OK" : "WRONG"); }
    glDeleteTextures(1, &t);
}
static GLhandleARB mk(GLenum t, const char *src) {
    GLhandleARB s = glCreateShaderObjectARB(t); GLint ok = 0; char log[1024] = "";
    glShaderSourceARB(s, 1, &src, NULL); glCompileShaderARB(s);
    glGetObjectParameterivARB(s, GL_OBJECT_COMPILE_STATUS_ARB, &ok); glGetInfoLogARB(s, sizeof log, NULL, log);
    if (!ok) printf("  compile FAILED: %s\n", log);
    return s;
}
/* sample an sRGB texture in a fragment shader (texture2D) */
static void shader_check(const char *name, GLint ifmt, GLenum fmt, int v, int expect) {
    unsigned char texels[4 * 4 * 4], p[4] = {9,9,9,9}; GLuint t; int i;
    GLhandleARB vs = mk(GL_VERTEX_SHADER_ARB, "void main(){gl_Position=ftransform();gl_TexCoord[0]=gl_MultiTexCoord0;}");
    GLhandleARB fs = mk(GL_FRAGMENT_SHADER_ARB, "uniform sampler2D s; void main(){gl_FragColor=texture2D(s,gl_TexCoord[0].xy);}");
    GLhandleARB pr = glCreateProgramObjectARB();
    for (i = 0; i < 16; i++) { texels[i*4] = texels[i*4+1] = texels[i*4+2] = v; texels[i*4+3] = 255; }
    glAttachObjectARB(pr, vs); glAttachObjectARB(pr, fs); glLinkProgramARB(pr);
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, ifmt, 4, 4, 0, fmt, GL_UNSIGNED_BYTE, texels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glViewport(0, 0, 128, 128); glClearColor(0.5f,0.5f,0.5f,1); glClear(GL_COLOR_BUFFER_BIT);
    glUseProgramObjectARB(pr); glUniform1iARB(glGetUniformLocationARB(pr, "s"), 0);
    glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1); glTexCoord2f(1,1); glVertex2f(1,1); glTexCoord2f(0,1); glVertex2f(-1,1); glEnd();
    glUseProgramObjectARB(0); glFinish();
    glReadBuffer(GL_BACK); glReadPixels(64, 64, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p);
    total++; { int ok = abs(p[0] - expect) <= 3 && abs(p[1] - expect) <= 3; if (!ok) bad++;
    printf("  RESULT %s v=%d: got %d,%d,%d expect %d %s\n", name, v, p[0], p[1], p[2], expect, ok ? "OK" : "WRONG"); }
    glDeleteTextures(1, &t);
}
static void runtests(void) {
    int vals[3] = {64, 128, 200}, i;
    { const char *ext = (const char *)glGetString(GL_EXTENSIONS); printf("GL_EXT_texture_sRGB advertised: %s\n", strstr(ext, "GL_EXT_texture_sRGB") ? "yes" : "no"); }
    for (i = 0; i < 3; i++) one("control-RGBA8", GL_RGBA8, GL_RGBA, vals[i], vals[i], GL_NEAREST);
    for (i = 0; i < 3; i++) one("SRGB8_ALPHA8-nearest", GL_SRGB8_ALPHA8, GL_RGBA, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) one("SRGB8-nearest", GL_SRGB8, GL_RGB, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) one("SRGB8_ALPHA8-linear", GL_SRGB8_ALPHA8, GL_RGBA, vals[i], lin(vals[i]), GL_LINEAR);
    for (i = 0; i < 3; i++) one("SLUMINANCE8-nearest", GL_SLUMINANCE8, GL_LUMINANCE, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) one("SLUMINANCE8_ALPHA8-nearest", GL_SLUMINANCE8_ALPHA8, GL_LUMINANCE_ALPHA, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) one("COMPRESSED_SRGB-nearest", GL_COMPRESSED_SRGB, GL_RGB, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) one("COMPRESSED_SRGB_ALPHA-nearest", GL_COMPRESSED_SRGB_ALPHA, GL_RGBA, vals[i], lin(vals[i]), GL_NEAREST);
    for (i = 0; i < 3; i++) shader_check("glsl-SRGB8_ALPHA8", GL_SRGB8_ALPHA8, GL_RGBA, vals[i], lin(vals[i]));
    shader_check("glsl-control-RGBA8", GL_RGBA8, GL_RGBA, 128, 128);
    one("control-RGBA8-after", GL_RGBA8, GL_RGBA, 128, 128, GL_NEAREST);
    printf("SUMMARY srgb_probe: %d checks, %d wrong\n", total, bad);
}
int main(int argc, char **argv) {
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE); glutInitWindowSize(128, 128); glutCreateWindow("srgb");
    runtests(); return bad ? 1 : 0;
}
