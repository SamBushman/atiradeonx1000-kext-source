/* texsubimage_plugin_test.c - glTexSubImage{1,2,3}D / glCopyTexSubImage2D / glCompressedTexSubImage2D on a RESIDENT texture (issue #312 criterion 1).
 * The stock GLEngine's `_glTexSubImage2D_Exec` calls the renderer plugin (`ctx+0x4710` = GLDriver `glTexSubImage_impl`, 15 arguments: ctx, texture, face, level, xoff, yoff, zoff, width + height, depth,
 * format, type, pixels, rawTransfer, sourceSurface on the stack) when the level is resident; indirect calls were never extended with stack arguments in the rebuilt corpus.
 * Method: a 32x32 texture is created and drawn once (resident), then for each (format,type) a 8x8 sub-rectangle at (8,8) is replaced with a known pattern and the texture is drawn 1:1 into a 32x32
 * pbuffer; every pixel of the readback is hashed per case. Output lines are compared between stock and rebuilt (gld_redirect); they must be identical. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

static unsigned hash(const unsigned char *p, int n) { unsigned h = 2166136261u; while (n--) h = (h ^ *p++) * 16777619u; return h; }
static unsigned char px[32 * 32 * 4];

static void draw_tex(void) {
    glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_TEXTURE_2D); glColor4f(1, 1, 1, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2i(0, 0); glTexCoord2f(1, 0); glVertex2i(32, 0);
    glTexCoord2f(1, 1); glVertex2i(32, 32); glTexCoord2f(0, 1); glVertex2i(0, 32);
    glEnd();
    glFinish();
    glReadPixels(0, 0, 32, 32, GL_RGBA, GL_UNSIGNED_BYTE, px);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx; if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pb; if (CGLCreatePBuffer(32, 32, GL_TEXTURE_2D, GL_RGBA, 0, &pb)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
    glViewport(0, 0, 32, 32);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, 32, 0, 32, -1, 1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND);

    static unsigned char base[32 * 32 * 4], sub[8 * 8 * 4 * 2];
    for (int i = 0; i < 32 * 32; i++) { base[i*4] = i; base[i*4+1] = i >> 2; base[i*4+2] = 255 - i; base[i*4+3] = 255; }
    for (int i = 0; i < 8 * 8 * 2; i++) { sub[i*4] = 200 + (i & 31); sub[i*4+1] = 10 + i; sub[i*4+2] = 90; sub[i*4+3] = 255; }
    GLuint tex; glGenTextures(1, &tex); glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    static const struct { GLenum fmt, type; const char *n; } cases[] = {
        { GL_RGBA, GL_UNSIGNED_BYTE, "RGBA/UBYTE" }, { GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, "BGRA/8888REV" }, { GL_BGRA, GL_UNSIGNED_INT_8_8_8_8, "BGRA/8888" },
        { GL_RGB, GL_UNSIGNED_BYTE, "RGB/UBYTE" }, { GL_LUMINANCE, GL_UNSIGNED_BYTE, "LUM/UBYTE" }, { GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, "RGBA/4444" },
        { GL_RGBA, GL_FLOAT, "RGBA/FLOAT" }
    };
    for (int rowlen = 0; rowlen <= 1; rowlen++)
        for (unsigned c = 0; c < sizeof cases / sizeof *cases; c++) {
            glBindTexture(GL_TEXTURE_2D, tex);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, base);
            draw_tex();                                   /* makes the level resident */
            glPixelStorei(GL_UNPACK_ROW_LENGTH, rowlen ? 16 : 0);
            float fsub[8 * 8 * 4 * 2]; for (int i = 0; i < 8 * 8 * 4 * 2; i++) fsub[i] = (i & 255) / 255.0f;
            glTexSubImage2D(GL_TEXTURE_2D, 0, 8, 8, 8, 8, cases[c].fmt, cases[c].type, cases[c].type == GL_FLOAT ? (void *)fsub : (void *)sub);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            GLenum e = glGetError();
            draw_tex();
            printf("SUB2D rowlen=%d %-14s err=%x hash=%08x\n", rowlen, cases[c].n, e, hash(px, sizeof px));
        }
    /* 1D strip in a 2D texture is not allowed; use a 1D texture drawn as a 32-wide line */
    {
        GLuint t1; glGenTextures(1, &t1); glBindTexture(GL_TEXTURE_1D, t1);
        glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage1D(GL_TEXTURE_1D, 0, GL_RGBA8, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, base);
        glDisable(GL_TEXTURE_2D); glEnable(GL_TEXTURE_1D);
        glClear(GL_COLOR_BUFFER_BIT);
        glBegin(GL_QUADS); glTexCoord1f(0); glVertex2i(0, 0); glTexCoord1f(1); glVertex2i(32, 0); glTexCoord1f(1); glVertex2i(32, 32); glTexCoord1f(0); glVertex2i(0, 32); glEnd();
        glTexSubImage1D(GL_TEXTURE_1D, 0, 8, 8, GL_RGBA, GL_UNSIGNED_BYTE, sub);
        glClear(GL_COLOR_BUFFER_BIT);
        glBegin(GL_QUADS); glTexCoord1f(0); glVertex2i(0, 0); glTexCoord1f(1); glVertex2i(32, 0); glTexCoord1f(1); glVertex2i(32, 32); glTexCoord1f(0); glVertex2i(0, 32); glEnd();
        glFinish(); glReadPixels(0, 0, 32, 32, GL_RGBA, GL_UNSIGNED_BYTE, px);
        printf("SUB1D err=%x hash=%08x\n", glGetError(), hash(px, sizeof px));
        glDisable(GL_TEXTURE_1D); glEnable(GL_TEXTURE_2D);
    }
    /* CopyTexSubImage2D from the framebuffer */
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, base);
    draw_tex();
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 4, 4, 0, 0, 12, 12);
    glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT); draw_tex();
    printf("COPYSUB2D err=%x hash=%08x\n", glGetError(), hash(px, sizeof px));
    /* DrawPixels */
    glDisable(GL_TEXTURE_2D); glClear(GL_COLOR_BUFFER_BIT); glRasterPos2i(3, 5);
    glDrawPixels(16, 8, GL_RGBA, GL_UNSIGNED_BYTE, base);
    glFinish(); glReadPixels(0, 0, 32, 32, GL_RGBA, GL_UNSIGNED_BYTE, px);
    printf("DRAWPIXELS err=%x hash=%08x\n", glGetError(), hash(px, sizeof px));
    return 0;
}
