/* OpenGL 2.x backport probe (Dec 7 2026). Read-only GL client: reports what the STOCK
 * Tiger driver does for (A) MRT via FBO + glDrawBuffersARB + gl_FragData, (B) NPOT 2D
 * textures (non-mipmapped, clamp) and NPOT rectangle textures. No driver/install changes.
 * Build (Tiger): gcc -o ogl2_probe ogl2_probe.c -framework OpenGL -framework GLUT */
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>

static void quad(void);
static void err(const char *where) {
    GLenum e; int n = 0;
    while ((e = glGetError()) != GL_NO_ERROR && n++ < 8) printf("  GL error 0x%04x after %s\n", e, where);
    if (!n) printf("  (no GL error after %s)\n", where);
}
static void px(const char *tag, int x, int y) {
    unsigned char p[4] = {9,9,9,9}; unsigned int q[1] = {0x09090909u}; GLenum e1, e2;
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glGetError();
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p); e1 = glGetError();
    printf("  %s px(%d,%d) = %u,%u,%u,%u (glReadPixels err 0x%04x)\n", tag, x, y, p[0], p[1], p[2], p[3], e1);
    glReadPixels(x, y, 1, 1, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, q); e2 = glGetError();
    printf("    BGRA/8888_REV read = 0x%08x (err 0x%04x)\n", q[0], e2);
}
static void texpx(const char *tag, GLuint t, int w, int h) {
    unsigned char *b = malloc(w * h * 4); unsigned char *p; memset(b, 9, w * h * 4);
    glBindTexture(GL_TEXTURE_2D, t); glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, b);
    p = b + ((h / 2) * w + w / 2) * 4;
    printf("  %s glGetTexImage texel(%d,%d) = %u,%u,%u,%u\n", tag, w / 2, h / 2, p[0], p[1], p[2], p[3]);
    free(b);
}
static void show(const char *tag, GLuint t) {
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);
    glViewport(0, 0, 128, 128); glClearColor(0.5f, 0.5f, 0.5f, 1); glClear(GL_COLOR_BUFFER_BIT);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glColor4f(1,1,1,1); quad(); glDisable(GL_TEXTURE_2D); glFinish();
    glReadBuffer(GL_BACK); px(tag, 64, 64);
}
static GLhandleARB mk(GLenum t, const char *src) {
    GLhandleARB s = glCreateShaderObjectARB(t); GLint ok = 0; char log[2048] = "";
    glShaderSourceARB(s, 1, &src, NULL); glCompileShaderARB(s);
    glGetObjectParameterivARB(s, GL_OBJECT_COMPILE_STATUS_ARB, &ok);
    glGetInfoLogARB(s, sizeof log, NULL, log);
    printf("  compile %s: %s %s\n", t == GL_VERTEX_SHADER_ARB ? "vs" : "fs", ok ? "ok" : "FAILED", log);
    return s;
}
static void quad(void) {
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1);
    glTexCoord2f(1,1); glVertex2f(1,1);   glTexCoord2f(0,1); glVertex2f(-1,1);
    glEnd();
}
static void part_mrt(void) {
    GLuint tex[2], fbo; GLenum st; GLint maxdb = -1, db0 = -1, db1 = -1; int i;
    GLenum bufs[2] = { GL_COLOR_ATTACHMENT0_EXT, GL_COLOR_ATTACHMENT1_EXT };
    printf("[A] MRT\n");
    glGetIntegerv(GL_MAX_DRAW_BUFFERS_ARB, &maxdb); err("get MAX_DRAW_BUFFERS");
    printf("  GL_MAX_DRAW_BUFFERS = %d\n", maxdb);
    glGenTextures(2, tex); glGenFramebuffersEXT(1, &fbo);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
    for (i = 0; i < 2; i++) {
        glBindTexture(GL_TEXTURE_2D, tex[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT + i, GL_TEXTURE_2D, tex[i], 0);
    }
    err("fbo setup");
    st = glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT);
    printf("  FBO status (2 colour attachments) = 0x%04x (complete=0x8cd5)\n", st);
    glDrawBuffersARB(2, bufs); err("glDrawBuffersARB(2)");
    glGetIntegerv(GL_DRAW_BUFFER0_ARB, &db0); glGetIntegerv(GL_DRAW_BUFFER1_ARB, &db1);
    printf("  DRAW_BUFFER0=0x%04x DRAW_BUFFER1=0x%04x\n", db0, db1);
    {
        GLhandleARB vs = mk(GL_VERTEX_SHADER_ARB, "void main(){gl_Position=ftransform();}");
        GLhandleARB fs = mk(GL_FRAGMENT_SHADER_ARB,
            "void main(){gl_FragData[0]=vec4(1.0,0.0,0.0,1.0);gl_FragData[1]=vec4(0.0,1.0,0.0,1.0);}");
        GLhandleARB pr = glCreateProgramObjectARB(); GLint ok = 0; char log[2048] = "";
        glAttachObjectARB(pr, vs); glAttachObjectARB(pr, fs); glLinkProgramARB(pr);
        glGetObjectParameterivARB(pr, GL_OBJECT_LINK_STATUS_ARB, &ok);
        glGetInfoLogARB(pr, sizeof log, NULL, log);
        printf("  link: %s %s\n", ok ? "ok" : "FAILED", log);
        glViewport(0, 0, 64, 64); glClearColor(0,0,1,1);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgramObjectARB(pr); quad(); glUseProgramObjectARB(0); err("draw MRT");
    }
    glReadBuffer(GL_COLOR_ATTACHMENT0_EXT); px("attachment0 (expect 255,0,0,255)", 32, 32);
    glReadBuffer(GL_COLOR_ATTACHMENT1_EXT); px("attachment1 (expect 0,255,0,255)", 32, 32);
    err("readback");
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);
    show("attachment0 sampled to window (expect 255,0,0,255)", tex[0]);
    show("attachment1 sampled to window (expect 0,255,0,255)", tex[1]);
    err("glGetTexImage");
}
static void npot_case(const char *name, GLenum target, int w, int h, GLenum minf, GLenum wrap, int mips) {
    GLuint t, fbo, rt; unsigned char *d = malloc(w * h * 4); int i;
    printf("[B] %s %dx%d\n", name, w, h);
    for (i = 0; i < w * h; i++) { d[4*i]=0; d[4*i+1]=0; d[4*i+2]=255; d[4*i+3]=255; }
    glGenTextures(1, &t); glBindTexture(target, t);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, minf);
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(target, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(target, GL_TEXTURE_WRAP_T, wrap);
    if (mips) glTexParameteri(target, GL_GENERATE_MIPMAP_SGIS, GL_TRUE);
    glTexImage2D(target, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); err("glTexImage2D");
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);
    glViewport(0, 0, 128, 128); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(target); glBindTexture(target, t);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glColor4f(1,1,1,1);
    glBegin(GL_QUADS);
    { float sx = (target == GL_TEXTURE_RECTANGLE_EXT) ? (float)w : 1.0f, sy = (target == GL_TEXTURE_RECTANGLE_EXT) ? (float)h : 1.0f;
      glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(sx,0); glVertex2f(1,-1);
      glTexCoord2f(sx,sy); glVertex2f(1,1); glTexCoord2f(0,sy); glVertex2f(-1,1); }
    glEnd(); glDisable(target); glFinish(); err("draw");
    glReadBuffer(GL_BACK);
    px("window centre (0,0,255,255 = sampled; 255,255,0,255 = clear colour, texture ignored)", 64, 64);
    free(d);
}
static void npot_pattern(const char *name, GLenum target, int w, int h, GLenum filt, GLenum wrap, float reps) {
    GLuint t; unsigned char *d = malloc(w * h * 4), *win = malloc(128 * 128 * 4); int x, y, bad = 0, shown = 0, n = 0;
    printf("[C] pattern %s %dx%d texcoord range 0..%g\n", name, w, h, reps);
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        unsigned char *q = d + 4 * (y * w + x); q[0] = x * 2; q[1] = y * 4; q[2] = 128; q[3] = 255; }
    glGenTextures(1, &t); glBindTexture(target, t);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri(target, GL_TEXTURE_MAG_FILTER, filt);
    glTexParameteri(target, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(target, GL_TEXTURE_WRAP_T, wrap);
    glGetError(); glTexImage2D(target, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); err("glTexImage2D");
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glViewport(0, 0, 128, 128);
    glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(target); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); glColor4f(1,1,1,1);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(reps,0); glVertex2f(1,-1);
    glTexCoord2f(reps,reps); glVertex2f(1,1); glTexCoord2f(0,reps); glVertex2f(-1,1);
    glEnd(); glDisable(target); glFinish(); glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, win);
    for (y = 4; y < 124; y += 8) for (x = 4; x < 124; x += 8) {   /* sample points away from texel edges */
        float u = (x + 0.5f) / 128.0f * reps, v = (y + 0.5f) / 128.0f * reps; int tx, ty; unsigned char *g = win + 4 * (y * 128 + x);
        u -= (float)(int)u; v -= (float)(int)v; tx = (int)(u * w); ty = (int)(v * h);
        if (filt == GL_NEAREST) {
            n++;
            if (g[0] != (unsigned char)(tx * 2) || g[1] != (unsigned char)(ty * 4) || g[2] != 128) {
                bad++; if (shown++ < 4) printf("    MISMATCH win(%d,%d) got %u,%u,%u expect %u,%u,128 (texel %d,%d)\n", x, y, g[0], g[1], g[2], tx*2, ty*4, tx, ty);
            }
        }
    }
    printf("  nearest-sample check: %d of %d sample points mismatch\n", bad, n);
    if (filt != GL_NEAREST) printf("  (non-nearest filter: values not checked, centre = %u,%u,%u)\n", win[4*(64*128+64)], win[4*(64*128+64)+1], win[4*(64*128+64)+2]);
    free(d); free(win);
}
static void size_scan(void) {
    static const int ws[] = {3, 5, 33, 63, 65, 99, 100, 101, 102, 127, 129, 300};
    static const int hs[] = {3, 5, 60, 61, 100, 129};
    int i, j; GLuint t; unsigned char *d = calloc(300 * 300, 4);
    printf("[D] glTexImage2D size scan, NEAREST/CLAMP_TO_EDGE (A = accepted, . = GL error)\n      h:");
    for (j = 0; j < 6; j++) printf(" %4d", hs[j]);
    printf("\n");
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    for (i = 0; i < 12; i++) {
        printf("  w=%4d:", ws[i]);
        for (j = 0; j < 6; j++) {
            glGetError(); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, ws[i], hs[j], 0, GL_RGBA, GL_UNSIGNED_BYTE, d);
            printf("    %c", glGetError() == GL_NO_ERROR ? 'A' : '.');
        }
        printf("\n");
    }
    free(d);
}
static void mrt4(void) {
    GLuint tex[4], fbo; int i; GLenum st;
    GLenum b4[4] = { GL_COLOR_ATTACHMENT0_EXT, GL_COLOR_ATTACHMENT1_EXT, GL_COLOR_ATTACHMENT2_EXT, GL_COLOR_ATTACHMENT3_EXT };
    GLenum bsparse[4] = { GL_COLOR_ATTACHMENT0_EXT, GL_NONE, GL_COLOR_ATTACHMENT2_EXT, GL_NONE };
    static const unsigned char want[4][3] = { {255,0,0}, {0,255,0}, {0,0,255}, {255,255,0} };
    printf("[F] 4 render targets, gl_FragData[0..3]\n");
    glGenTextures(4, tex); glGenFramebuffersEXT(1, &fbo); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
    for (i = 0; i < 4; i++) {
        glBindTexture(GL_TEXTURE_2D, tex[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT + i, GL_TEXTURE_2D, tex[i], 0);
    }
    st = glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT);
    printf("  FBO status (4 colour attachments) = 0x%04x\n", st);
    {
        GLhandleARB vs = mk(GL_VERTEX_SHADER_ARB, "void main(){gl_Position=ftransform();}");
        GLhandleARB fs = mk(GL_FRAGMENT_SHADER_ARB,
          "void main(){gl_FragData[0]=vec4(1.0,0.0,0.0,1.0);gl_FragData[1]=vec4(0.0,1.0,0.0,1.0);"
          "gl_FragData[2]=vec4(0.0,0.0,1.0,1.0);gl_FragData[3]=vec4(1.0,1.0,0.0,1.0);}");
        GLhandleARB pr = glCreateProgramObjectARB(); GLint ok = 0;
        glAttachObjectARB(pr, vs); glAttachObjectARB(pr, fs); glLinkProgramARB(pr);
        glGetObjectParameterivARB(pr, GL_OBJECT_LINK_STATUS_ARB, &ok); printf("  link: %s\n", ok ? "ok" : "FAILED");
        glDrawBuffersARB(4, b4); err("glDrawBuffersARB(4)");
        glViewport(0, 0, 64, 64); glClearColor(0.2f,0.2f,0.2f,1); glClear(GL_COLOR_BUFFER_BIT);
        glUseProgramObjectARB(pr); quad(); glFinish(); err("draw 4 targets");
        for (i = 0; i < 4; i++) { char tag[96]; sprintf(tag, "target %d (expect %d,%d,%d)", i, want[i][0], want[i][1], want[i][2]); show(tag, tex[i]); }
        /* sparse list: only 0 and 2 written; 1 and 3 must keep their previous content */
        glDrawBuffersARB(4, bsparse); err("glDrawBuffersARB(sparse with GL_NONE)");
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
        glViewport(0, 0, 64, 64);
        glUseProgramObjectARB(pr);
        glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd(); glFinish();
        glUseProgramObjectARB(0); err("sparse draw");
        show("sparse: target 1 still (0,255,0)", tex[1]);
        show("sparse: target 0 (255,0,0)", tex[0]);
    }
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);
    printf("[G] glDrawBuffersARB on the default framebuffer\n");
    { GLint db = -1; GLenum one = GL_BACK, none = GL_NONE;
      glDrawBuffersARB(1, &one); err("glDrawBuffersARB(1,{GL_BACK})"); glGetIntegerv(GL_DRAW_BUFFER0_ARB, &db); printf("  DRAW_BUFFER0 = 0x%04x (GL_BACK = 0x0405)\n", db);
      glClearColor(0.25f,0.5f,0.75f,1); glClear(GL_COLOR_BUFFER_BIT); glFinish(); glReadBuffer(GL_BACK); px("GL_BACK clear (expect 64,127/128,191,255)", 64, 64);
      glDrawBuffersARB(1, &none); err("glDrawBuffersARB(1,{GL_NONE})");
      glClearColor(1,0,0,1); glClear(GL_COLOR_BUFFER_BIT); glFinish(); px("after clear with GL_NONE (expect still 64,127/128,191,255)", 64, 64);
      glDrawBuffersARB(1, &one); }
    { GLenum two[2] = { GL_BACK, GL_FRONT }; glGetError(); glDrawBuffersARB(2, two); printf("  glDrawBuffersARB(2,{BACK,FRONT}) on default fb: error 0x%04x (GL_INVALID_OPERATION=0x0502 per ARB_draw_buffers)\n", glGetError()); }
}
static void runtests(void) {
    const char *ext; static int ran = 0;
    if (ran++) return;
    printf("GL_VENDOR   %s\nGL_RENDERER %s\nGL_VERSION  %s\nGLSL        %s\n",
        glGetString(GL_VENDOR), glGetString(GL_RENDERER), glGetString(GL_VERSION),
        glGetString(0x8B8C));
    ext = (const char *)glGetString(GL_EXTENSIONS);
    printf("ARB_draw_buffers advertised: %s\nARB_texture_non_power_of_two advertised: %s\nEXT_framebuffer_object advertised: %s\n",
        strstr(ext, "GL_ARB_draw_buffers") ? "yes" : "no",
        strstr(ext, "GL_ARB_texture_non_power_of_two") ? "yes" : "no",
        strstr(ext, "GL_EXT_framebuffer_object") ? "yes" : "no");
    glGetError();
    printf("[00] sanity: default framebuffer clear + glReadPixels\n");
    glClearColor(0.25f,0.5f,0.75f,1); glClear(GL_COLOR_BUFFER_BIT); glFinish();
    glReadBuffer(GL_BACK); px("back buffer (expect 64,127/128,191,255)",32,32);
    glReadBuffer(GL_FRONT); px("front buffer (expect same)",32,32); err("window sanity");
    printf("[0] sanity: FBO clear then sample to window\n");
    { GLuint t0, f0; glGenTextures(1,&t0); glBindTexture(GL_TEXTURE_2D,t0);
      glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,64,64,0,GL_RGBA,GL_UNSIGNED_BYTE,NULL);
      glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
      glGenFramebuffersEXT(1,&f0); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,f0);
      glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT,GL_COLOR_ATTACHMENT0_EXT,GL_TEXTURE_2D,t0,0);
      glViewport(0,0,64,64); glClearColor(1,0.5f,0,1); glClear(GL_COLOR_BUFFER_BIT); glFinish();
      show("FBO clear colour sampled to window (expect 255,127/128,0,255)", t0); err("sanity"); }
    part_mrt();
    npot_case("POT control 2D NEAREST/CLAMP", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_CLAMP_TO_EDGE, 0);
    npot_case("NPOT 2D NEAREST/CLAMP_TO_EDGE", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 0);
    npot_case("NPOT 2D LINEAR/CLAMP_TO_EDGE", GL_TEXTURE_2D, 100, 60, GL_LINEAR, GL_CLAMP_TO_EDGE, 0);
    npot_case("NPOT 2D NEAREST/REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 0);
    npot_case("NPOT 2D mipmapped LINEAR_MIPMAP_LINEAR/CLAMP_TO_EDGE", GL_TEXTURE_2D, 100, 60, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP_TO_EDGE, 1);
    npot_case("NPOT RECTANGLE NEAREST/CLAMP_TO_EDGE", GL_TEXTURE_RECTANGLE_EXT, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 0);
    npot_pattern("POT control 64x64 NEAREST/CLAMP", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("NPOT 100x60 NEAREST/CLAMP_TO_EDGE", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("NPOT 100x60 NEAREST/REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
    npot_pattern("NPOT 101x61 NEAREST/CLAMP_TO_EDGE (odd sizes)", GL_TEXTURE_2D, 101, 61, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("NPOT 100x60 LINEAR/CLAMP_TO_EDGE", GL_TEXTURE_2D, 100, 60, GL_LINEAR, GL_CLAMP_TO_EDGE, 1.0f);
    size_scan();
    mrt4();
    printf("[E] order check for the 101x61 pattern case\n");
    npot_pattern("E1 NPOT 101x61 NEAREST/CLAMP (first)", GL_TEXTURE_2D, 101, 61, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("E2 NPOT 100x60 NEAREST/REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
    npot_pattern("E3 NPOT 101x61 NEAREST/CLAMP (after a REPEAT texture)", GL_TEXTURE_2D, 101, 61, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("E4 NPOT 100x60 NEAREST/CLAMP (after a REPEAT texture)", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    printf("DONE\n"); fflush(stdout);
    exit(0);
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(128, 128); glutCreateWindow("ogl2_probe");
    glutDisplayFunc(runtests); glutShowWindow();
    glutMainLoop();
    return 0;
}
