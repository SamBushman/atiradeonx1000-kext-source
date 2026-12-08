/* OpenGL 2.x backport (tiger-opengl2-backport #8): self-checking MRT tests beyond gl_FragData: fixed-function output with several draw
 * buffers (replicated to all), gl_FragColor broadcast, glClear on several buffers, blending and colour masks applying to every buffer.
 * Targets are sampled back by drawing the texture into the window (FBO glReadPixels is unreliable on this driver).
 * Build (Tiger): gcc -o mrt_probe mrt_probe.c -framework OpenGL -framework GLUT */
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>

static int bad = 0, total = 0;
static void quad(void) {
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1);
    glTexCoord2f(1,1); glVertex2f(1,1);   glTexCoord2f(0,1); glVertex2f(-1,1);
    glEnd();
}
static GLhandleARB mk(GLenum t, const char *src) {
    GLhandleARB s = glCreateShaderObjectARB(t); GLint ok = 0; char log[1024] = "";
    glShaderSourceARB(s, 1, &src, NULL); glCompileShaderARB(s);
    glGetObjectParameterivARB(s, GL_OBJECT_COMPILE_STATUS_ARB, &ok); glGetInfoLogARB(s, sizeof log, NULL, log);
    if (!ok) printf("  compile FAILED: %s\n", log);
    return s;
}
static GLuint tex[4], fbo;
static void setup(void) {
    int i;
    glGenTextures(4, tex); glGenFramebuffersEXT(1, &fbo); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
    for (i = 0; i < 4; i++) {
        glBindTexture(GL_TEXTURE_2D, tex[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT + i, GL_TEXTURE_2D, tex[i], 0);
    }
}
/* sample the centre of target i through the window */
static void sample(int i, int *r, int *g, int *b) {
    unsigned char p[4] = {9,9,9,9};
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glDrawBuffer(GL_BACK);
    glViewport(0, 0, 128, 128); glDisable(GL_BLEND); glColorMask(1,1,1,1); glClearColor(0.5f,0.5f,0.5f,1); glClear(GL_COLOR_BUFFER_BIT);
    glUseProgramObjectARB(0);
    glBindTexture(GL_TEXTURE_2D, tex[i]); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glColor4f(1,1,1,1); quad(); glDisable(GL_TEXTURE_2D); glFinish();
    glReadBuffer(GL_BACK); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(64, 64, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p);
    *r = p[0]; *g = p[1]; *b = p[2];
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
}
static void check(const char *name, int i, int er, int eg, int eb) {
    int r, g, b, ok; sample(i, &r, &g, &b);
    ok = abs(r - er) <= 2 && abs(g - eg) <= 2 && abs(b - eb) <= 2; total++; if (!ok) bad++;
    printf("  RESULT %s target %d: %d,%d,%d expect %d,%d,%d %s\n", name, i, r, g, b, er, eg, eb, ok ? "OK" : "WRONG");
}
static void bufs(int n) {
    GLenum b[4]; int i; for (i = 0; i < n; i++) b[i] = GL_COLOR_ATTACHMENT0_EXT + i;
    glDrawBuffersARB(n, b);
}
static void clearall(float r, float g, float b) { glViewport(0,0,64,64); glDisable(GL_BLEND); glColorMask(1,1,1,1); glClearColor(r,g,b,1); glClear(GL_COLOR_BUFFER_BIT); }
static void runtests(void) {
    const char *ext = (const char *)glGetString(GL_EXTENSIONS);
    printf("ARB_draw_buffers advertised: %s\n", strstr(ext, "GL_ARB_draw_buffers") ? "yes" : "no");
    setup();
    printf("FBO status 0x%04x\n", glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT));
    /* A: fixed function, two draw buffers: colour replicated */
    bufs(2); clearall(0.2f,0.2f,0.2f); glViewport(0,0,64,64); glColor4f(1,0,0,1); quad(); glFinish();
    check("fixed-function-2buf", 0, 255, 0, 0); check("fixed-function-2buf", 1, 255, 0, 0);
    /* A2: four buffers */
    bufs(4); clearall(0.2f,0.2f,0.2f); glColor4f(0,1,0,1); quad(); glFinish();
    { int i; for (i = 0; i < 4; i++) check("fixed-function-4buf", i, 0, 255, 0); }
    /* B: GLSL gl_FragColor broadcast */
    {
        GLhandleARB vs = mk(GL_VERTEX_SHADER_ARB, "void main(){gl_Position=ftransform();}");
        GLhandleARB fs = mk(GL_FRAGMENT_SHADER_ARB, "void main(){gl_FragColor=vec4(0.0,0.0,1.0,1.0);}");
        GLhandleARB pr = glCreateProgramObjectARB();
        glAttachObjectARB(pr, vs); glAttachObjectARB(pr, fs); glLinkProgramARB(pr);
        bufs(3); clearall(0.2f,0.2f,0.2f); glUseProgramObjectARB(pr); quad(); glFinish(); glUseProgramObjectARB(0);
        { int i; for (i = 0; i < 3; i++) check("glsl-FragColor-3buf", i, 0, 0, 255); }
        check("glsl-FragColor-3buf-untouched", 3, 0, 255, 0);
    }
    /* C: glClear on 2 buffers; the others keep their old content */
    glDrawBuffer(GL_COLOR_ATTACHMENT0_EXT + 0); clearall(0,0,0);
    bufs(2); glViewport(0,0,64,64); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT);
    check("clear-2buf", 0, 255, 255, 0); check("clear-2buf", 1, 255, 255, 0); check("clear-2buf-untouched", 2, 0, 0, 255);
    /* D: blending applies to every buffer (dst differs per buffer) */
    glDrawBuffer(GL_COLOR_ATTACHMENT0_EXT + 0); clearall(1,0,0);
    glDrawBuffer(GL_COLOR_ATTACHMENT0_EXT + 1); clearall(0,1,0);
    bufs(2); glViewport(0,0,64,64);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0,0,1,0.5f); quad(); glFinish(); glDisable(GL_BLEND);
    check("blend-2buf", 0, 128, 0, 128); check("blend-2buf", 1, 0, 128, 128);
    /* E: colour mask applies to every buffer */
    bufs(2); clearall(0,0,0); glColorMask(1,0,0,1); glColor4f(1,1,1,1); quad(); glFinish(); glColorMask(1,1,1,1);
    check("colormask-2buf", 0, 255, 0, 0); check("colormask-2buf", 1, 255, 0, 0);
    /* F: GL_NONE entry in the list: fixed function writes only the listed attachments */
    { GLenum b[2] = { GL_COLOR_ATTACHMENT0_EXT, GL_NONE }; glDrawBuffersARB(2, b); }
    clearall(0,0,0); { GLenum b3[3] = { GL_COLOR_ATTACHMENT0_EXT, GL_COLOR_ATTACHMENT1_EXT, GL_COLOR_ATTACHMENT2_EXT }; glDrawBuffersARB(3, b3); } clearall(0,0,0);
    { GLenum b[2] = { GL_COLOR_ATTACHMENT0_EXT, GL_NONE }; glDrawBuffersARB(2, b); }
    glColor4f(1,0.5f,0,1); quad(); glFinish();
    check("sparse-list-fixed", 0, 255, 128, 0); check("sparse-list-fixed-skipped", 1, 0, 0, 0);
    printf("RESULT: %s (%d wrong of %d checks)\n", bad ? "FAIL" : "PASS", bad, total);
    fflush(stdout); exit(bad ? 1 : 0);
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(128, 128); glutCreateWindow("mrt_probe");
    glutDisplayFunc(runtests); glutShowWindow();
    glutMainLoop();
    return 0;
}
