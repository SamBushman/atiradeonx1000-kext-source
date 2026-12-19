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

static void state(void) {
    /* float-argument entry points reached only through the dispatch table: set, read back, render; each twice (immediate and in a display list) */
    GLfloat v[16]; GLint iv[4]; char t[96]; ortho();
    for (int pass = 0; pass < 2; pass++) {
        const char *w = pass ? "list" : "imm"; GLuint L = 0; if (pass) { L = glGenLists(1); glNewList(L, GL_COMPILE); }
        static const GLfloat modes[] = { GL_MODULATE, GL_ADD, GL_REPLACE, GL_DECAL, GL_BLEND };
        for (int i = 0; i < 5; i++) { F(); glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, modes[i]); if (!pass) { glGetTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, iv); printf("state %s texenv mode %d -> %04x err=%04x\n", w, i, iv[0], glGetError()); } }
        F(); glTexEnvf(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, 0.625f); if (!pass) { glGetTexEnvfv(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, v); printf("state %s lodbias %.4f err=%04x\n", w, v[0], glGetError()); }
        F(); glTexEnvf(GL_TEXTURE_ENV, GL_RGB_SCALE, 2.f); if (!pass) { glGetTexEnvfv(GL_TEXTURE_ENV, GL_RGB_SCALE, v); printf("state %s rgbscale %.4f err=%04x\n", w, v[0], glGetError()); }
        F(); glTexEnvf(GL_POINT_SPRITE, GL_COORD_REPLACE, 1.f); if (!pass) { glGetTexEnviv(GL_POINT_SPRITE, GL_COORD_REPLACE, iv); printf("state %s coordreplace %d err=%04x\n", w, iv[0], glGetError()); }
        static const GLenum lp[] = { GL_SPOT_EXPONENT, GL_SPOT_CUTOFF, GL_CONSTANT_ATTENUATION, GL_LINEAR_ATTENUATION, GL_QUADRATIC_ATTENUATION };
        static const GLfloat lv[] = { 12.5f, 45.f, 0.75f, 0.125f, 0.03125f };
        for (int i = 0; i < 5; i++) { F(); glLightf(GL_LIGHT0, lp[i], lv[i]); if (!pass) { glGetLightfv(GL_LIGHT0, lp[i], v); printf("state %s light %04x %.5f err=%04x\n", w, lp[i], v[0], glGetError()); } }
        F(); glLightf(GL_LIGHT3, GL_SPOT_CUTOFF, 180.f); F(); glLightf(GL_LIGHT3, GL_SPOT_EXPONENT, 200.f); if (!pass) printf("state %s light bad exponent err=%04x\n", w, glGetError());
        static const GLfloat pm[8] = { 0.f, 0.25f, 0.5f, 1.f, 0.9f, -0.5f, 1.5f, 0.125f };
        F(); glPixelMapfv(GL_PIXEL_MAP_I_TO_I, 8, pm); if (!pass) { GLint sz = 0; glGetIntegerv(GL_PIXEL_MAP_I_TO_I_SIZE, &sz); GLfloat o[8] = { 0 }; glGetPixelMapfv(GL_PIXEL_MAP_I_TO_I, o); printf("state %s pixelmap size=%d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f err=%04x\n", w, sz, o[0], o[1], o[2], o[3], o[4], o[5], o[6], o[7], glGetError()); }
        F(); glPixelMapfv(GL_PIXEL_MAP_R_TO_R, 8, pm); if (!pass) { GLfloat o[8] = { 0 }; glGetPixelMapfv(GL_PIXEL_MAP_R_TO_R, o); printf("state %s pixelmap R %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f err=%04x\n", w, o[0], o[1], o[2], o[3], o[4], o[5], o[6], o[7], glGetError()); }
        F(); glAlphaFunc(GL_GREATER, 0.4375f); if (!pass) { glGetFloatv(GL_ALPHA_TEST_REF, v); printf("state %s alpharef %.5f err=%04x\n", w, v[0], glGetError()); }
        F(); glPointParameterf(GL_POINT_SIZE_MIN, 2.5f); F(); glPointSize(3.5f); F(); glLineWidth(2.25f); if (!pass) { glGetFloatv(GL_POINT_SIZE, v); glGetFloatv(GL_LINE_WIDTH, v + 1); glGetFloatv(GL_POINT_SIZE_MIN, v + 2); printf("state %s pointsize %.4f linewidth %.4f psmin %.4f err=%04x\n", w, v[0], v[1], v[2], glGetError()); }
        F(); glFogf(GL_FOG_DENSITY, 0.375f); F(); glFogf(GL_FOG_START, 0.125f); if (!pass) { glGetFloatv(GL_FOG_DENSITY, v); glGetFloatv(GL_FOG_START, v + 1); printf("state %s fog %.4f %.4f err=%04x\n", w, v[0], v[1], glGetError()); }
        F(); glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 33.5f); if (!pass) { glGetMaterialfv(GL_FRONT, GL_SHININESS, v); printf("state %s shininess %.4f err=%04x\n", w, v[0], glGetError()); }
        F(); glPolygonOffset(1.5f, 2.5f); F(); glSampleCoverage(0.375f, GL_FALSE); if (!pass) { glGetFloatv(GL_POLYGON_OFFSET_FACTOR, v); glGetFloatv(GL_POLYGON_OFFSET_UNITS, v + 1); glGetFloatv(GL_SAMPLE_COVERAGE_VALUE, v + 2); printf("state %s polyoff %.4f %.4f cov %.4f err=%04x\n", w, v[0], v[1], v[2], glGetError()); }
        F(); glClearDepth(0.3125); F(); glDepthRange(0.125, 0.875); F(); glClearColor(0.1f, 0.2f, 0.3f, 0.4f); if (!pass) { glGetFloatv(GL_DEPTH_CLEAR_VALUE, v); glGetFloatv(GL_DEPTH_RANGE, v + 1); glGetFloatv(GL_COLOR_CLEAR_VALUE, v + 3); printf("state %s depth %.4f range %.4f %.4f clr %.4f %.4f %.4f %.4f err=%04x\n", w, v[0], v[1], v[2], v[3], v[4], v[5], v[6], glGetError()); }
        if (pass) { glEndList(); glCallList(L); printf("state list replay err=%04x\n", glGetError());
            glGetTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, iv); glGetLightfv(GL_LIGHT0, GL_SPOT_EXPONENT, v); glGetFloatv(GL_ALPHA_TEST_REF, v + 1); GLfloat o[8]; glGetPixelMapfv(GL_PIXEL_MAP_I_TO_I, o);
            printf("state list-after mode=%04x spotexp=%.4f alpharef=%.5f pm %.4f %.4f %.4f\n", iv[0], v[0], v[1], o[0], o[3], o[6]); glDeleteLists(L, 1); }
    }
}

static void texenv(void) {
    /* regression for #381/#382: every texture-environment entry point (f, fv, i, iv; immediate, GL_COMPILE list, GL_COMPILE_AND_EXECUTE list) with every
       GL_TEXTURE_ENV_MODE enum (incl. GL_DECAL 0x2101 and invalid values), RGB_SCALE, ALPHA_SCALE, COMBINE enums, LOD bias, COORD_REPLACE; plus the 1D compressed
       image entry points in a GL_COMPILE_AND_EXECUTE list (the _CompExec wrappers) */
    static const GLint modes[] = { GL_MODULATE, GL_ADD, GL_REPLACE, GL_DECAL, GL_BLEND, GL_COMBINE, 0x2102, 0x20ff, 0x0105, 0x8571 };
    static const GLint comb[] = { GL_REPLACE, GL_MODULATE, GL_ADD, GL_ADD_SIGNED, GL_INTERPOLATE, GL_SUBTRACT, GL_DOT3_RGB, GL_DOT3_RGBA, 0x2101, 0x8575 };
    GLint iv[4]; GLfloat fv[4];
    for (int form = 0; form < 4; form++) for (int how = 0; how < 3; how++) {
        GLuint L = 0; if (how) { L = glGenLists(1); glNewList(L, how == 1 ? GL_COMPILE : GL_COMPILE_AND_EXECUTE); }
        for (int m = 0; m < 10; m++) {
            GLfloat f = (GLfloat)modes[m]; GLint i = modes[m];
            F(); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
            if (!how) glGetError();
            F(); switch (form) { case 0: glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, f); break; case 1: glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, &f); break;
                                  case 2: glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, i); break; default: glTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, &i); }
            if (!how) { GLenum e = glGetError(); glGetTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, iv); printf("texenv form%d imm mode %04x -> %04x err=%04x\n", form, modes[m], iv[0], e); }
        }
        for (int m = 0; m < 10; m++) {
            GLfloat f = (GLfloat)comb[m]; GLint i = comb[m];
            F(); switch (form) { case 0: glTexEnvf(GL_TEXTURE_ENV, GL_COMBINE_RGB, f); glTexEnvf(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, f); break;
                                 case 1: glTexEnvfv(GL_TEXTURE_ENV, GL_COMBINE_RGB, &f); glTexEnvfv(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, &f); break;
                                 case 2: glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, i); glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, i); break;
                                 default: glTexEnviv(GL_TEXTURE_ENV, GL_COMBINE_RGB, &i); glTexEnviv(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, &i); }
            if (!how) { GLenum e = glGetError(); glGetTexEnviv(GL_TEXTURE_ENV, GL_COMBINE_RGB, iv); glGetTexEnviv(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, iv + 1); printf("texenv form%d imm combine %04x -> %04x %04x err=%04x\n", form, comb[m], iv[0], iv[1], e); }
        }
        static const GLenum sp[] = { GL_RGB_SCALE, GL_ALPHA_SCALE, GL_SRC0_RGB, GL_SRC1_ALPHA, GL_OPERAND0_RGB, GL_OPERAND2_ALPHA };
        static const GLint sv[] = { 2, 4, GL_TEXTURE, GL_PREVIOUS, GL_ONE_MINUS_SRC_COLOR, GL_SRC_ALPHA };
        for (int p = 0; p < 6; p++) {
            GLfloat f = (GLfloat)sv[p]; GLint i = sv[p];
            F(); switch (form) { case 0: glTexEnvf(GL_TEXTURE_ENV, sp[p], f); break; case 1: glTexEnvfv(GL_TEXTURE_ENV, sp[p], &f); break; case 2: glTexEnvi(GL_TEXTURE_ENV, sp[p], i); break; default: glTexEnviv(GL_TEXTURE_ENV, sp[p], &i); }
            if (!how) { GLenum e = glGetError(); glGetTexEnvfv(GL_TEXTURE_ENV, sp[p], fv); printf("texenv form%d imm %04x = %.4f err=%04x\n", form, sp[p], fv[0], e); }
        }
        { GLfloat f = 0.75f; GLint i = 1; F();
          switch (form) { case 0: glTexEnvf(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, f); glTexEnvf(GL_POINT_SPRITE, GL_COORD_REPLACE, 1.f); break;
                          case 1: glTexEnvfv(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, &f); glTexEnvfv(GL_POINT_SPRITE, GL_COORD_REPLACE, &f); break;
                          case 2: glTexEnvi(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, i); glTexEnvi(GL_POINT_SPRITE, GL_COORD_REPLACE, 1); break;
                          default: glTexEnviv(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, &i); glTexEnviv(GL_POINT_SPRITE, GL_COORD_REPLACE, &i); }
          if (!how) { GLenum e = glGetError(); glGetTexEnvfv(GL_TEXTURE_FILTER_CONTROL, GL_TEXTURE_LOD_BIAS, fv); glGetTexEnviv(GL_POINT_SPRITE, GL_COORD_REPLACE, iv); printf("texenv form%d imm lodbias %.4f coordreplace %d err=%04x\n", form, fv[0], iv[0], e); } }
        if (how) { glEndList(); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE); glGetError(); glCallList(L);
                   GLenum e = glGetError(); glGetTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, iv); glGetTexEnviv(GL_TEXTURE_ENV, GL_COMBINE_RGB, iv + 1); glGetTexEnvfv(GL_TEXTURE_ENV, GL_RGB_SCALE, fv);
                   printf("texenv form%d list%d replay mode=%04x combrgb=%04x rgbscale=%.4f err=%04x\n", form, how, iv[0], iv[1], fv[0], e); glDeleteLists(L, 1); }
    }
    /* 1D compressed image entry points in a COMPILE_AND_EXECUTE list and immediately; read back the stored level */
    static const GLenum cf[] = { 0x83F0, 0x83F1, 0x83F2, 0x83F3 };
    for (int how = 0; how < 3; how++) for (int k = 0; k < 4; k++) {
        GLuint tx; glGenTextures(1, &tx); glBindTexture(GL_TEXTURE_1D, tx); glGetError();
        int w = 8 + 4 * k, bs = (cf[k] <= 0x83F1) ? 8 : 16, sz = ((w + 3) / 4) * bs; unsigned char *d = malloc(sz * 2); for (int q = 0; q < sz * 2; q++) d[q] = (unsigned char)(q * 37 + k);
        GLuint L = 0; if (how) { L = glGenLists(1); glNewList(L, how == 1 ? GL_COMPILE : GL_COMPILE_AND_EXECUTE); }
        F(); glCompressedTexImage1DARB(GL_TEXTURE_1D, 0, cf[k], w, 0, sz, d);
        F(); glCompressedTexSubImage1DARB(GL_TEXTURE_1D, 0, 4, 4, cf[k], bs, d + sz);
        if (how) { glEndList(); glCallList(L); glDeleteLists(L, 1); }
        GLint lw = -1, fm = -1, cs = -1, comp = -1; glGetTexLevelParameteriv(GL_TEXTURE_1D, 0, GL_TEXTURE_WIDTH, &lw); glGetTexLevelParameteriv(GL_TEXTURE_1D, 0, GL_TEXTURE_INTERNAL_FORMAT, &fm);
        glGetTexLevelParameteriv(GL_TEXTURE_1D, 0, GL_TEXTURE_COMPRESSED_IMAGE_SIZE_ARB, &cs); glGetTexLevelParameteriv(GL_TEXTURE_1D, 0, GL_TEXTURE_COMPRESSED_ARB, &comp);
        unsigned long h = 5381; if (cs > 0 && cs < 4096) { unsigned char *o = calloc(1, cs); glGetCompressedTexImageARB(GL_TEXTURE_1D, 0, o); for (int q = 0; q < cs; q++) h = h * 33 + o[q]; free(o); }
        printf("texenv comp1d how%d fmt %04x w=%d -> width=%d fmt=%04x csize=%d comp=%d hash=%08lx err=%04x\n", how, cf[k], w, lw, fm, cs, comp, h & 0xffffffff, glGetError());
        free(d); glDeleteTextures(1, &tx);
    }
}

static unsigned long hh(const unsigned char *b, int n) { unsigned long h = 5381; for (int i = 0; i < n; i++) h = h * 33 + b[i]; return h & 0xffffffff; }
static void pixels(void) {
    /* pixel-type x pixel-format matrix through DrawPixels / ReadPixels / TexImage2D+GetTexImage / TexSubImage2D / ColorTable+GetColorTable: error codes and result hashes
       (covers the corpus' type/format compare chains: _gleCheckTexImageArgs, _glePixelBytes, _CheckTypeFormat, _glColorTable_*, _glReadPixels_Exec ...) */
    static const GLenum types[] = { 0x1400, 0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0x1406, 0x1A00, 0x8032, 0x8033, 0x8034, 0x8035, 0x8036, 0x8362, 0x8363, 0x8364, 0x8365, 0x8366, 0x8367, 0x8368, 0x85BA, 0x85BB, 0x8031, 0x8037, 0x0 };
    static const GLenum fmts[] = { 0x1900, 0x1901, 0x1902, 0x1903, 0x1904, 0x1905, 0x1906, 0x1907, 0x1908, 0x1909, 0x190A, 0x80E0, 0x80E1, 0x8000, 0x85B9, 0x80E2, 0x8227, 0x1 };
    unsigned char src[512], dst[512]; for (int i = 0; i < 512; i++) src[i] = (unsigned char)(i * 29 + 7);
    ortho(); glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND); glPixelStorei(GL_UNPACK_ALIGNMENT, 1); glPixelStorei(GL_PACK_ALIGNMENT, 1);
    GLuint tx; glGenTextures(1, &tx); glBindTexture(GL_TEXTURE_2D, tx);
    for (unsigned ti = 0; ti < sizeof types / sizeof *types; ti++) for (unsigned fi = 0; fi < sizeof fmts / sizeof *fmts; fi++) {
        GLenum t = types[ti], f = fmts[fi]; char o[200]; int n = 0; GLenum e;
        if (getenv("GLMISC_PT")) { unsigned pt, pf; sscanf(getenv("GLMISC_PT"), "%x:%x", &pt, &pf); if (t != pt || f != pf) continue; }
        clr(); glRasterPos2i(2, 2); glGetError();
        F(); glDrawPixels(3, 2, f, t, src); e = glGetError(); n += sprintf(o + n, " dp=%04x", e);
        { unsigned char fb[64 * 4 * 6]; glReadPixels(0, 0, 8, 6, GL_RGBA, GL_UNSIGNED_BYTE, fb); n += sprintf(o + n, "/%08lx[%02x%02x%02x%02x]", hh(fb, 8 * 6 * 4), fb[0], fb[1], fb[2], fb[3]); glGetError(); if (getenv("GLMISC_PXV") && !e) { printf("pxv t=%04x f=%04x:", t, f); for (int q = 0; q < 8 * 6; q++) if (fb[q*4] | fb[q*4+1] | fb[q*4+2] | fb[q*4+3]) printf(" %d,%d=%02x%02x%02x%02x", q % 8, q / 8, fb[q*4], fb[q*4+1], fb[q*4+2], fb[q*4+3]); printf("\n"); } }
        memset(dst, 0xaa, sizeof dst); F(); glReadPixels(0, 0, 3, 2, f, t, dst); e = glGetError(); n += sprintf(o + n, " rp=%04x/%08lx", e, hh(dst, 64));
        F(); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 4, 2, 0, f, t, src); e = glGetError(); n += sprintf(o + n, " ti=%04x", e);
        if (!e) { memset(dst, 0xaa, sizeof dst); glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, dst); n += sprintf(o + n, "/%08lx", hh(dst, 32)); glGetError();
                  F(); glTexSubImage2D(GL_TEXTURE_2D, 0, 1, 0, 2, 2, f, t, src); e = glGetError(); n += sprintf(o + n, " ts=%04x", e); if (!e) { glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, dst); n += sprintf(o + n, "/%08lx", hh(dst, 32)); if (getenv("GLMISC_PXV")) { printf("pxt t=%04x f=%04x:", t, f); for (int q = 0; q < 32; q++) printf("%s%02x", (q & 3) ? "" : " ", dst[q]); printf("\n"); } } glGetError(); }
        F(); glColorTable(GL_COLOR_TABLE, GL_RGBA, 4, f, t, src); e = glGetError(); n += sprintf(o + n, " ct=%04x", e);
        if (!e) { memset(dst, 0xaa, sizeof dst); glGetColorTable(GL_COLOR_TABLE, GL_RGBA, GL_UNSIGNED_BYTE, dst); n += sprintf(o + n, "/%08lx", hh(dst, 16)); glGetError();
                  F(); glColorSubTable(GL_COLOR_TABLE, 1, 2, f, t, src); e = glGetError(); n += sprintf(o + n, " cs=%04x", e); glGetError(); }
        printf("pixels t=%04x f=%04x%s\n", t, f, o); fflush(stdout);
    }
}
static void lists(void) {
    /* display-list compile + replay of float-argument and evaluator entry points; pixel checksum of the replay */
    ortho(); glDisable(GL_DEPTH_TEST); glEnable(GL_MAP2_VERTEX_3); glEnable(GL_AUTO_NORMAL);
    static const GLdouble cp[3 * 3 * 3] = { 0,0,0, 16,4,0, 32,0,0,  0,16,0, 16,20,0, 32,16,0,  0,32,0, 16,36,0, 32,32,0 };
    static const GLfloat cpf[3 * 3 * 3] = { 0,0,0, 16,4,0, 32,0,0,  0,16,0, 16,20,0, 32,16,0,  0,32,0, 16,36,0, 32,32,0 };
    for (int v = 0; v < 6; v++) {
        char t[64]; GLuint L = glGenLists(1); clr(); glColor4f(1.f, 0.7f, 0.2f, 1.f);
        glNewList(L, GL_COMPILE);
        switch (v) {
        case 0: glMap2d(GL_MAP2_VERTEX_3, 0, 1, 3, 3, 0, 1, 9, 3, cp); glMapGrid2d(8, 0, 1, 8, 0, 1); glEvalMesh2(GL_LINE, 0, 8, 0, 8); break;
        case 1: glMap2f(GL_MAP2_VERTEX_3, 0, 1, 3, 3, 0, 1, 9, 3, cpf); glMapGrid2f(6, 0, 1, 6, 0, 1); glEvalMesh2(GL_POINT, 0, 6, 0, 6); break;
        case 2: glMap2f(GL_MAP2_VERTEX_3, 0, 1, 3, 3, 0, 1, 9, 3, cpf); glBegin(GL_POINTS); for (int i = 0; i < 8; i++) glEvalCoord2f(i / 7.f, (7 - i) / 7.f); glEnd(); break;
        case 3: glMap2d(GL_MAP2_VERTEX_3, 0, 1, 3, 3, 0, 1, 9, 3, cp); glBegin(GL_POINTS); for (int i = 0; i < 8; i++) glEvalCoord2d(i / 7.0, (7 - i) / 7.0); glEnd(); break;
        case 4: glBegin(GL_LINE_STRIP); glVertex4f(2, 2, 0, 1); glVertex4f(30, 6, 0, 1); glVertex4f(5, 40, 0, 1); glVertex4f(50, 50, 0, 1); glEnd(); glBitmap(8, 8, 1.5f, 0.5f, 3.f, 2.f, (const GLubyte *)cp); break;
        case 5: glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_ADD); glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 7.f); glAlphaFunc(GL_LESS, 0.9f); glBegin(GL_TRIANGLES); glVertex4f(1, 1, 0, 1); glVertex4f(40, 3, 0, 1); glVertex4f(10, 50, 0, 1); glEnd(); break;
        }
        glEndList(); printf("list %d compile err=%04x\n", v, glGetError());
        F(); glCallList(L); glFlush(); sprintf(t, "list %d replay", v); rd(t); F(); glCallLists(1, GL_UNSIGNED_INT, &L); glFlush(); sprintf(t, "list %d replay2", v); rd(t); glDeleteLists(L, 1);
    }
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
    if (!strcmp(c, "state") || !strcmp(c, "all")) state();
    if (!strcmp(c, "lists") || !strcmp(c, "all")) lists();
    if (!strcmp(c, "texenv") || !strcmp(c, "all")) texenv();
    if (!strcmp(c, "pixels") || !strcmp(c, "all")) pixels();
    printf("done\n"); return 0;
}
