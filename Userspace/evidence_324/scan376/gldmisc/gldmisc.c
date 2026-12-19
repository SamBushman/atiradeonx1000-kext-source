/* gldmisc.c (fork G, Dec 19): GL-API cases that reach GLDriver candidate methods no GLSL row reaches (glBitmap_impl, gld_beginQuerySlot,
   gld_signalFence / gld_emitStampFencePacket, dxtCompressImage). Context as glslexec (pbuffer on a CGL context, over plain ssh). GLMISC_STKFILL=hex fills 64 KB of stack
   before EVERY GL entry the cases make, so a read-before-write in the driver shows as a result that differs between fills. Prints deterministic checksums only.
   usage: gldmisc [case]   case = bitmap | query | fence | dxt | all (default) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
#define W 64
#define H 64
static unsigned FILLV; static int DOFILL;
static void __attribute__((noinline)) stkfill(unsigned p){ volatile unsigned a[16384]; int i; for(i=0;i<16384;i++) a[i]=p; }
#define F() do { if (DOFILL) stkfill(FILLV); } while (0)
static unsigned cks(const unsigned char *b, int n) { unsigned h = 2166136261u; for (int i = 0; i < n; i++) h = (h ^ b[i]) * 16777619u; return h; }
static void rd(const char *tag) { unsigned char px[W * H * 4]; F(); glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, px); printf("%s px=%08x err=%04x\n", tag, cks(px, sizeof px), glGetError());
    if (getenv("GLMISC_DUMP")) { int n = 0; for (int i = 0; i < W * H; i++) if (px[i*4] | px[i*4+1] | px[i*4+2] | px[i*4+3]) { if (n++ < 400) printf("  px %d,%d %02x%02x%02x%02x\n", i % W, i / W, px[i*4], px[i*4+1], px[i*4+2], px[i*4+3]); } printf("  lit=%d\n", n); } }
static void clr(void) { F(); glClearColor(0.f, 0.f, 0.f, 0.f); F(); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }
static void ortho(void) { glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, W, 0, H, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glViewport(0, 0, W, H); }
static void bitmaps(void) {
    static unsigned char bm[64 * 8]; for (int i = 0; i < (int)sizeof bm; i++) bm[i] = (unsigned char)(i * 37 + 11);
    static const int ws[] = { 1, 7, 8, 9, 16, 17, 33, 64, 0 }, hs[] = { 1, 5, 8, 3, 0 }; int al[] = { 1, 2, 4, 8 };
    ortho(); glDisable(GL_DEPTH_TEST);
    for (int a = 0; a < 4; a++) for (int wi = 0; wi < 9; wi++) for (int hi = 0; hi < 5; hi++) {
        char t[64]; clr(); glPixelStorei(GL_UNPACK_ALIGNMENT, al[a]); glColor4f(1.f, 0.5f, 0.25f, 1.f);
        F(); glRasterPos2i(3 + wi, 2 + hi); F(); glBitmap(ws[wi], hs[hi], 1.5f, 0.5f, 2.f, 1.f, bm);
        glFlush(); sprintf(t, "bitmap a=%d w=%d h=%d", al[a], ws[wi], hs[hi]); rd(t);
    }
    /* skip pixels / row length, blend + texture + fog on, then plain move */
    clr(); glPixelStorei(GL_UNPACK_ALIGNMENT, 1); glPixelStorei(GL_UNPACK_SKIP_PIXELS, 3); glPixelStorei(GL_UNPACK_SKIP_ROWS, 1); glPixelStorei(GL_UNPACK_ROW_LENGTH, 40);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glColor4f(0.2f, 0.9f, 0.4f, 0.5f);
    F(); glRasterPos2i(10, 10); F(); glBitmap(20, 6, 0, 0, 0, 0, bm); glFlush(); rd("bitmap skip/rowlen/blend");
    glDisable(GL_BLEND); glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0); glPixelStorei(GL_UNPACK_SKIP_ROWS, 0); glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    clr(); glEnable(GL_FOG); glFogi(GL_FOG_MODE, GL_LINEAR); glFogf(GL_FOG_START, 0.f); glFogf(GL_FOG_END, 1.f); glFogfv(GL_FOG_COLOR, (float[]){ 1.f, 0.f, 0.f, 1.f });
    F(); glRasterPos3f(5, 5, 0.5f); F(); glBitmap(16, 8, 0, 0, 0, 0, bm); glFlush(); rd("bitmap fog"); glDisable(GL_FOG);
    clr(); glColor4f(1, 1, 1, 1); F(); glRasterPos2i(70, 70); F(); glBitmap(8, 8, 0, 0, 0, 0, bm); glFlush(); rd("bitmap invalid-raster");
}
static void queries(void) {
    GLuint q[4]; ortho(); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS);
    F(); glGenQueriesARB(4, q);
    for (int pass = 0; pass < 6; pass++) {
        char t[64]; clr(); glColor4f(1, 1, 1, 1);
        glBegin(GL_QUADS); glVertex3f(0, 0, 0.5f); glVertex3f(W, 0, 0.5f); glVertex3f(W, H, 0.5f); glVertex3f(0, H, 0.5f); glEnd();
        F(); glBeginQueryARB(GL_SAMPLES_PASSED_ARB, q[pass & 3]);
        float z = pass & 1 ? 0.9f : 0.1f, s = (pass + 1) * 8.f;
        F(); glBegin(GL_QUADS); glVertex3f(0, 0, z); glVertex3f(s, 0, z); glVertex3f(s, s, z); glVertex3f(0, s, z); glEnd();
        F(); glEndQueryARB(GL_SAMPLES_PASSED_ARB); glFinish();
        GLuint av = 0, res = 0; F(); glGetQueryObjectuivARB(q[pass & 3], GL_QUERY_RESULT_AVAILABLE_ARB, &av); F(); glGetQueryObjectuivARB(q[pass & 3], GL_QUERY_RESULT_ARB, &res);
        GLint cnt = -1; glGetQueryivARB(GL_SAMPLES_PASSED_ARB, GL_QUERY_COUNTER_BITS_ARB, &cnt);
        sprintf(t, "query pass=%d", pass); printf("%s avail=%u result=%u bits=%d err=%04x\n", t, av, res, cnt, glGetError());
    }
    F(); glDeleteQueriesARB(4, q); glDisable(GL_DEPTH_TEST);
}
static void fences(void) {
    GLuint f[3]; ortho();
    F(); glGenFencesAPPLE(3, f);
    for (int i = 0; i < 6; i++) {
        char t[64]; clr(); glColor4f(0.f, 1.f, 0.f, 1.f);
        glBegin(GL_QUADS); glVertex2f(0, 0); glVertex2f(10.f * (i + 1), 0); glVertex2f(10.f * (i + 1), H); glVertex2f(0, H); glEnd();
        F(); glSetFenceAPPLE(f[i % 3]); F(); GLboolean tst = glTestFenceAPPLE(f[i % 3]); F(); glFinishFenceAPPLE(f[i % 3]); F(); GLboolean tst2 = glTestFenceAPPLE(f[i % 3]);
        F(); GLboolean isf = glIsFenceAPPLE(f[i % 3]);
        sprintf(t, "fence i=%d test=%d test2=%d is=%d", i, tst, tst2, isf); rd(t);
    }
    F(); glFlush(); F(); glFinish(); F(); glDeleteFencesAPPLE(3, f);
}
static void dxt(void) {
    static const GLenum fm[] = { 0x83F0, 0x83F1, 0x83F2, 0x83F3, 0x84EE /*COMPRESSED_RGBA_ARB*/, 0x84ED /*COMPRESSED_RGB_ARB*/ };
    static const int dims[][2] = { { 4, 4 }, { 8, 8 }, { 16, 16 }, { 7, 5 }, { 1, 1 }, { 32, 4 }, { 13, 17 } };
    static unsigned char src[32 * 32 * 4];
    for (int v = 0; v < 3; v++) {
        for (int i = 0; i < (int)sizeof src; i++) src[i] = (unsigned char)(v == 0 ? i * 7 + (i >> 5) : v == 1 ? ((i >> 2) & 1 ? 255 : 0) : 128 + (i & 7));
        for (int fi = 0; fi < 6; fi++) for (int di = 0; di < 7; di++) {
            GLuint tx; glGenTextures(1, &tx); glBindTexture(GL_TEXTURE_2D, tx); char t[96];
            F(); glTexImage2D(GL_TEXTURE_2D, 0, fm[fi], dims[di][0], dims[di][1], 0, GL_RGBA, GL_UNSIGNED_BYTE, src);
            GLint comp = 0, sz = 0, ifm = 0; glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_COMPRESSED_ARB, &comp);
            glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_COMPRESSED_IMAGE_SIZE_ARB, &sz); glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &ifm);
            unsigned h = 0; if (comp && sz > 0 && sz < 65536) { unsigned char *b = malloc(sz); memset(b, 0, sz); F(); glGetCompressedTexImageARB(GL_TEXTURE_2D, 0, b); h = cks(b, sz); free(b); }
            sprintf(t, "dxt v=%d fmt=%04x %dx%d", v, fm[fi], dims[di][0], dims[di][1]); printf("%s comp=%d size=%d ifmt=%04x data=%08x err=%04x\n", t, comp, sz, ifm, h, glGetError());
            glDeleteTextures(1, &tx);
        }
    }
    /* mipmap generation + subimage into a compressed level */
    GLuint tx; glGenTextures(1, &tx); glBindTexture(GL_TEXTURE_2D, tx); glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP_SGIS, GL_TRUE);
    F(); glTexImage2D(GL_TEXTURE_2D, 0, 0x83F3, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, src);
    for (int l = 0; l < 6; l++) { GLint sz = 0; glGetTexLevelParameteriv(GL_TEXTURE_2D, l, GL_TEXTURE_COMPRESSED_IMAGE_SIZE_ARB, &sz); unsigned char *b = calloc(1, sz > 0 ? sz : 1); if (sz > 0) { F(); glGetCompressedTexImageARB(GL_TEXTURE_2D, l, b); } printf("dxt mip l=%d size=%d data=%08x\n", l, sz, cks(b, sz > 0 ? sz : 0)); free(b); }
    F(); glTexSubImage2D(GL_TEXTURE_2D, 0, 4, 4, 8, 8, GL_RGBA, GL_UNSIGNED_BYTE, src); printf("dxt subimage err=%04x\n", glGetError());
}
int main(int argc, char **argv) {
    const char *c = argc > 1 ? argv[1] : "all"; if (getenv("GLMISC_STKFILL")) { DOFILL = 1; FILLV = (unsigned)strtoul(getenv("GLMISC_STKFILL"), 0, 16); }
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFADepthSize, 16, 0 };
    CGLPixelFormatObj pf; GLint np; CGLContextObj cx;
    if (CGLChoosePixelFormat(at, &pf, &np) || !pf || CGLCreateContext(pf, 0, &cx) || CGLSetCurrentContext(cx)) { fprintf(stderr, "no context\n"); return 2; }
    { CGLPBufferObj pb; if (CGLCreatePBuffer(W, H, GL_TEXTURE_2D, GL_RGBA, 0, &pb) || CGLSetPBuffer(cx, pb, 0, 0, 0)) { fprintf(stderr, "no pbuffer\n"); return 3; } }
    printf("renderer %s\n", (const char *)glGetString(GL_RENDERER));
    if (!strcmp(c, "bitmap") || !strcmp(c, "all")) bitmaps();
    if (!strcmp(c, "query") || !strcmp(c, "all")) queries();
    if (!strcmp(c, "fence") || !strcmp(c, "all")) fences();
    if (!strcmp(c, "dxt") || !strcmp(c, "all")) dxt();
    printf("done\n"); return 0;
}
