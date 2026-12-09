/* gl_feature_conv_types_test.c - atiradeonx1000-kext-source #236 criterion 5: live check of the GLEngine float/integer conversion sites that the decompile rendered as bit-casts.
 * Self-checking (prints MISMATCH / RESULT: PASS|FAIL); run against the stock stack and the rebuilt GLEngine and compare.
 *  1. glCallLists with every element type (GL_BYTE .. GL_4_BYTES, GL_INT, GL_UNSIGNED_INT, GL_FLOAT): list 100+k sets GL_CURRENT_COLOR.r = k/100, so the current colour after the call names the LAST list
 *     that ran (a wrong integer<->float conversion of the element picks another list).  Includes negative GL_INT / GL_SHORT / GL_BYTE elements (base 100, element -1 -> list 99) and a GL_UNSIGNED_INT element
 *     above 2^31.
 *  2. glPixelMapfv / glPixelMapuiv / glPixelMapusv round trip through glGetPixelMapfv / glGetPixelMapuiv / glGetPixelMapusv (unsigned -> float scaling by 1/(2^n-1) and back).
 *  3. glHistogram + glDrawPixels + glGetHistogram with GL_UNSIGNED_INT / GL_INT / GL_FLOAT result types (skipped when the imaging subset is not exposed). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

static void die(const char *what, CGLError e) { fprintf(stderr, "FAIL %s: %s\n", what, CGLErrorString(e)); }
static int bad;
#define CHECK(cond, ...) do { if (cond) printf("  OK  " __VA_ARGS__), printf("\n"); else { printf("  MISMATCH  " __VA_ARGS__); printf("\n"); bad++; } } while (0)

static void make_lists(void) {
    int k;
    for (k = 0; k < 200; k++) { glNewList(1 + k, GL_COMPILE); glColor4f(k / 200.0f, 0, 0, 1); glEndList(); }   /* list 1+k  <->  current red = k/200 */
}
/* run glCallLists with base 0 so list id == element; returns the id of the last list that ran (decoded from the current red), -1 when nothing ran */
static int last_list(GLsizei n, GLenum type, const void *data) {
    GLfloat c[4]; glColor4f(1, 1, 1, 1);
    glListBase(0); glCallLists(n, type, data); glGetFloatv(GL_CURRENT_COLOR, c);
    if (c[0] > 0.999f) return -1;
    return (int)(c[0] * 200.0f + 0.5f) + 1;
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    CGLError err = CGLChoosePixelFormat(attrs, &pf, &npix);
    if (err || npix == 0 || !pf) { die("ChoosePixelFormat", err); return 1; }
    CGLContextObj ctx = NULL;
    err = CGLCreateContext(pf, NULL, &ctx); if (err) { die("CreateContext", err); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pbuf = NULL;
    err = CGLCreatePBuffer(32, 32, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf); if (err) { die("CreatePBuffer", err); return 1; }
    err = CGLSetCurrentContext(ctx); if (err) { die("SetCurrentContext", err); return 1; }
    long vscreen = 0; err = CGLSetPBuffer(ctx, pbuf, 0, 0, vscreen); if (err) { die("SetPBuffer", err); return 1; }
    printf("GL_VERSION %s\n", (const char *)glGetString(GL_VERSION));

    printf("1. glCallLists element types\n");
    make_lists();
    {   /* list ids are element values (base 0): elements 3 and 7 -> list 7, i.e. k = 6 */
        signed char sb[2] = { 3, 7 };               int r = last_list(2, GL_BYTE, sb);              CHECK(r == 7, "GL_BYTE {3,7} -> list %d (want 7)", r);
        unsigned char ub[2] = { 200, 9 };           r = last_list(2, GL_UNSIGNED_BYTE, ub);         CHECK(r == 9, "GL_UNSIGNED_BYTE {200,9} -> list %d (want 9)", r);
        short sh[2] = { 12, 21 };                   r = last_list(2, GL_SHORT, sh);                 CHECK(r == 21, "GL_SHORT {12,21} -> list %d (want 21)", r);
        unsigned short us[2] = { 65000, 33 };       r = last_list(2, GL_UNSIGNED_SHORT, us);        CHECK(r == 33, "GL_UNSIGNED_SHORT {65000,33} -> list %d (want 33)", r);
        int in[3] = { 5, 150, 44 };                 r = last_list(3, GL_INT, in);                   CHECK(r == 44, "GL_INT {5,150,44} -> list %d (want 44)", r);
        unsigned int ui[3] = { 70, 0x80000001u, 120 }; r = last_list(3, GL_UNSIGNED_INT, ui);       CHECK(r == 120, "GL_UNSIGNED_INT {70,0x80000001,120} -> list %d (want 120)", r);
        float fl[3] = { 4.0f, 90.0f, 17.0f };       r = last_list(3, GL_FLOAT, fl);                 CHECK(r == 17, "GL_FLOAT {4,90,17} -> list %d (want 17)", r);
        unsigned char b2[4] = { 0, 10, 0, 55 };     r = last_list(2, GL_2_BYTES, b2);               CHECK(r == 55, "GL_2_BYTES {0x000a,0x0037} -> list %d (want 55)", r);
        unsigned char b3[6] = { 0, 0, 66, 0, 0, 77 }; r = last_list(2, GL_3_BYTES, b3);             CHECK(r == 77, "GL_3_BYTES -> list %d (want 77)", r);
        unsigned char b4[8] = { 0, 0, 0, 88, 0, 0, 0, 99 }; r = last_list(2, GL_4_BYTES, b4);       CHECK(r == 99, "GL_4_BYTES -> list %d (want 99)", r);
        /* negative elements with a list base: base 100, element -1 -> list 99 (k = 98) */
        glListBase(100); { GLfloat c[4]; int neg_i[1] = { -1 }; glColor4f(1,1,1,1); glCallLists(1, GL_INT, neg_i); glGetFloatv(GL_CURRENT_COLOR, c);
            r = c[0] > 0.999f ? -1 : (int)(c[0] * 200.0f + 0.5f) + 1;                                CHECK(r == 99, "GL_INT {-1} base 100 -> list %d (want 99)", r);
            short neg_s[1] = { -5 }; glColor4f(1,1,1,1); glCallLists(1, GL_SHORT, neg_s); glGetFloatv(GL_CURRENT_COLOR, c);
            r = c[0] > 0.999f ? -1 : (int)(c[0] * 200.0f + 0.5f) + 1;                                CHECK(r == 95, "GL_SHORT {-5} base 100 -> list %d (want 95)", r);
            signed char neg_b[1] = { -2 }; glColor4f(1,1,1,1); glCallLists(1, GL_BYTE, neg_b); glGetFloatv(GL_CURRENT_COLOR, c);
            r = c[0] > 0.999f ? -1 : (int)(c[0] * 200.0f + 0.5f) + 1;                                CHECK(r == 98, "GL_BYTE {-2} base 100 -> list %d (want 98)", r); }
        glListBase(0);
    }

    printf("2. pixel maps\n");
    {
        GLfloat f[4] = { 0.0f, 0.25f, 0.5f, 1.0f }, fo[4] = { 9, 9, 9, 9 }; int i;
        glPixelMapfv(GL_PIXEL_MAP_I_TO_R, 4, f); glGetPixelMapfv(GL_PIXEL_MAP_I_TO_R, fo);
        for (i = 0; i < 4; i++) CHECK(fabsf(fo[i] - f[i]) < 1e-6f, "glPixelMapfv/glGetPixelMapfv [%d] = %g (want %g)", i, fo[i], f[i]);
        GLuint u[4] = { 0, 0x40000000u, 0x80000000u, 0xffffffffu }; GLfloat fu[4] = { 9, 9, 9, 9 };
        glPixelMapuiv(GL_PIXEL_MAP_I_TO_G, 4, u); glGetPixelMapfv(GL_PIXEL_MAP_I_TO_G, fu);
        for (i = 0; i < 4; i++) { float want = (float)((double)u[i] / 4294967295.0); CHECK(fabsf(fu[i] - want) < 1e-6f, "glPixelMapuiv -> glGetPixelMapfv [%d] = %g (want %g)", i, fu[i], want); }
        GLuint uo[4] = { 7, 7, 7, 7 }; glGetPixelMapuiv(GL_PIXEL_MAP_I_TO_G, uo);
        for (i = 0; i < 4; i++) { unsigned long long want = (unsigned long long)((double)fu[i] * 4294967295.0 + 0.5); CHECK(llabs((long long)uo[i] - (long long)want) <= 256, "glGetPixelMapuiv [%d] = %u (want ~%llu)", i, uo[i], want); }
        GLushort s[4] = { 0, 0x4000, 0x8000, 0xffff }, so[4] = { 7, 7, 7, 7 }; GLfloat fs[4] = { 9, 9, 9, 9 };
        glPixelMapusv(GL_PIXEL_MAP_I_TO_B, 4, s); glGetPixelMapfv(GL_PIXEL_MAP_I_TO_B, fs); glGetPixelMapusv(GL_PIXEL_MAP_I_TO_B, so);
        for (i = 0; i < 4; i++) { float want = (float)s[i] / 65535.0f; CHECK(fabsf(fs[i] - want) < 1e-5f, "glPixelMapusv -> glGetPixelMapfv [%d] = %g (want %g)", i, fs[i], want);
                                  CHECK(abs((int)so[i] - (int)s[i]) <= 1, "glGetPixelMapusv [%d] = %u (want %u)", i, so[i], s[i]); }
    }

    printf("3. histogram\n");
    {
        while (glGetError() != GL_NO_ERROR) {}
        glHistogram(GL_HISTOGRAM, 4, GL_RGBA, GL_FALSE);
        GLenum e = glGetError();
        if (e != GL_NO_ERROR) printf("  SKIP  glHistogram not available (error 0x%04x)\n", e);
        else {
            glEnable(GL_HISTOGRAM); glResetHistogram(GL_HISTOGRAM);
            unsigned char px[4 * 4]; int i; for (i = 0; i < 4; i++) { px[4*i] = 255; px[4*i+1] = 0; px[4*i+2] = 255; px[4*i+3] = 255; }   /* 4 pixels: R,A in the top bin, G in bin 0, B in the top bin */
            glViewport(0, 0, 32, 32); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glRasterPos2f(-1, -1);
            glDrawPixels(2, 2, GL_RGBA, GL_UNSIGNED_BYTE, px); glFinish();
            glDisable(GL_HISTOGRAM);
            GLuint hu[16]; GLint hi[16]; GLfloat hf[16]; memset(hu, 0xee, sizeof hu); memset(hi, 0xee, sizeof hi);
            glGetHistogram(GL_HISTOGRAM, GL_FALSE, GL_RGBA, GL_UNSIGNED_INT, hu);
            glGetHistogram(GL_HISTOGRAM, GL_FALSE, GL_RGBA, GL_INT, hi);
            glGetHistogram(GL_HISTOGRAM, GL_FALSE, GL_RGBA, GL_FLOAT, hf);
            e = glGetError();
            if (e != GL_NO_ERROR) { printf("  MISMATCH  glGetHistogram error 0x%04x\n", e); bad++; }
            else {
                /* bin layout RGBA interleaved: bin b -> hu[4*b + c] */
                CHECK(hu[4*3+0] == 4 && hu[4*0+0] == 0, "GL_UNSIGNED_INT red bin3=%u bin0=%u (want 4, 0)", hu[12], hu[0]);
                CHECK(hu[4*0+1] == 4 && hu[4*3+1] == 0, "GL_UNSIGNED_INT green bin0=%u bin3=%u (want 4, 0)", hu[1], hu[13]);
                CHECK(hi[4*3+2] == 4 && hi[4*0+2] == 0, "GL_INT blue bin3=%d bin0=%d (want 4, 0)", hi[14], hi[2]);
                CHECK(fabsf(hf[4*3+3] - 4.0f) < 1e-3f && fabsf(hf[4*0+3]) < 1e-3f, "GL_FLOAT alpha bin3=%g bin0=%g (want 4, 0)", hf[15], hf[3]);
            }
        }
    }
    printf("RESULT: %s (%d mismatches)\n", bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
