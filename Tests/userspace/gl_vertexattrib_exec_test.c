/* gl_vertexattrib_exec_test.c - the 13 glVertexAttrib{1,2,3,4}{f,d}[v]ARB entry points (GLEngine _glVertexAttrib*ARB_Exec, made frameless tail calls in #313).
 * For attribute indices 1..3: set a known value through every entry point, read it back with glGetVertexAttribfvARB(GL_CURRENT_VERTEX_ATTRIB_ARB) (unspecified components must read 0,0,0,1).
 * For attribute 0 (aliases the position): draw a triangle with glBegin/glEnd through each entry point into a 32x32 pbuffer and print the FNV hash of the readback.
 * Output is compared between the stock and the rebuilt GLEngine (gld_redirect) - it must be identical. Build: gcc -arch ppc -std=gnu99 -w -o gl_vertexattrib_exec_test gl_vertexattrib_exec_test.c -framework OpenGL */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
static unsigned hash(const unsigned char *p, int n) { unsigned h = 2166136261u; while (n--) h = (h ^ *p++) * 16777619u; return h; }
#define W 32
static unsigned char fb[W * W * 4];
static void rb(const char *tag, int idx) { GLfloat v[4] = {-9,-9,-9,-9}; glGetVertexAttribfvARB(idx, GL_CURRENT_VERTEX_ATTRIB_ARB, v); printf("%s idx=%d -> %g %g %g %g\n", tag, idx, v[0], v[1], v[2], v[3]); }
static void tri(const char *tag, void (*emit)(int, float, float)) {
    glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT); glColor3f(1, 1, 1);
    glBegin(GL_TRIANGLES); emit(0, 2, 2); emit(0, 28, 4); emit(0, 10, 29); glEnd(); glFinish();
    glReadPixels(0, 0, W, W, GL_RGBA, GL_UNSIGNED_BYTE, fb); printf("%s attrib0 tri hash=%08x\n", tag, hash(fb, sizeof fb));
}
static void e2f(int i, float x, float y) { glVertexAttrib2fARB(i, x, y); }
static void e2d(int i, float x, float y) { glVertexAttrib2dARB(i, x, y); }
static void e3f(int i, float x, float y) { glVertexAttrib3fARB(i, x, y, 0); }
static void e4f(int i, float x, float y) { glVertexAttrib4fARB(i, x, y, 0, 1); }
static void e2fv(int i, float x, float y) { GLfloat v[2] = {x, y}; glVertexAttrib2fvARB(i, v); }
static void e2dv(int i, float x, float y) { GLdouble v[2] = {x, y}; glVertexAttrib2dvARB(i, v); }
static void e3fv(int i, float x, float y) { GLfloat v[3] = {x, y, 0}; glVertexAttrib3fvARB(i, v); }
static void e3dv(int i, float x, float y) { GLdouble v[3] = {x, y, 0}; glVertexAttrib3dvARB(i, v); }
static void e4fv(int i, float x, float y) { GLfloat v[4] = {x, y, 0, 1}; glVertexAttrib4fvARB(i, v); }
static void e4dv(int i, float x, float y) { GLdouble v[4] = {x, y, 0, 1}; glVertexAttrib4dvARB(i, v); }
int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx; if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pb; if (CGLCreatePBuffer(W, W, GL_TEXTURE_2D, GL_RGBA, 0, &pb)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
    glViewport(0, 0, W, W); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, W, 0, W, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glDisable(GL_DEPTH_TEST);
    for (int idx = 1; idx <= 3; idx++) {
        glVertexAttrib1fARB(idx, 1.5f + idx); rb("1f", idx);
        glVertexAttrib1dARB(idx, 2.5 + idx); rb("1d", idx);
        glVertexAttrib2fARB(idx, 3.25f, 4.25f + idx); rb("2f", idx);
        glVertexAttrib3fARB(idx, 5.5f, 6.5f, 7.5f + idx); rb("3f", idx);
        glVertexAttrib4fARB(idx, 8.5f, 9.5f, 10.5f, 11.5f + idx); rb("4f", idx);
        { GLfloat v[4] = {1.25f + idx, 2, 3, 4}; glVertexAttrib1fvARB(idx, v); rb("1fv", idx); }
        { GLdouble v[4] = {2.25 + idx, 2, 3, 4}; glVertexAttrib1dvARB(idx, v); rb("1dv", idx); }
        { GLfloat v[4] = {3.25f + idx, 4.5f, 3, 4}; glVertexAttrib2fvARB(idx, v); rb("2fv", idx); }
        { GLdouble v[4] = {4.25 + idx, 5.5, 3, 4}; glVertexAttrib2dvARB(idx, v); rb("2dv", idx); }
        { GLfloat v[4] = {5.25f + idx, 6.5f, 7.5f, 4}; glVertexAttrib3fvARB(idx, v); rb("3fv", idx); }
        { GLdouble v[4] = {6.25 + idx, 7.5, 8.5, 4}; glVertexAttrib3dvARB(idx, v); rb("3dv", idx); }
        { GLfloat v[4] = {7.25f + idx, 8.5f, 9.5f, 10.5f}; glVertexAttrib4fvARB(idx, v); rb("4fv", idx); }
        { GLdouble v[4] = {8.25 + idx, 9.5, 10.5, 11.5}; glVertexAttrib4dvARB(idx, v); rb("4dv", idx); }
    }
    tri("2f", e2f); tri("2d", e2d); tri("3f", e3f); tri("4f", e4f); tri("2fv", e2fv); tri("2dv", e2dv); tri("3fv", e3fv); tri("3dv", e3dv); tri("4fv", e4fv); tri("4dv", e4dv);
    { glClear(GL_COLOR_BUFFER_BIT); glColor3f(1,1,1); glBegin(GL_POINTS); glVertexAttrib1fARB(0, 5); glVertexAttrib1dARB(0, 7); { GLfloat v[1]={9}; glVertexAttrib1fvARB(0, v);} { GLdouble v[1]={11}; glVertexAttrib1dvARB(0, v);} glEnd(); glFinish(); glReadPixels(0,0,W,W,GL_RGBA,GL_UNSIGNED_BYTE,fb); printf("1x attrib0 points hash=%08x\n", hash(fb, sizeof fb)); }
    GLenum e = glGetError(); printf("glGetError=0x%x\n", e);
    return 0;
}
