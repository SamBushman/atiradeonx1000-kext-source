/* bitmap_skip_test.c - GL_BITMAP pixel-store paths of the GLEngine (_gleFillImage, _gleEmptyImage) with every sub-byte skip.
 *
 * The rebuilt corpus read the first-byte mask of these two functions from the stock's link address 0x1111d0 (`_LowBitsMask + 8 - shift`,
 * printed by Ghidra as `*(byte *)(-shift + 0x1111d0)`); in the rebuilt image that address is unrelated memory (issue #312 criterion 3).
 * Both paths use the mask only when GL_UNPACK_SKIP_PIXELS / GL_PACK_SKIP_PIXELS is not a multiple of 8 (shift != 0 changes it from 0xff).
 *
 *   FILL   glBitmap(w,h,..) compiled in a display list with GL_UNPACK_SKIP_PIXELS = skip, GL_UNPACK_LSB_FIRST 0/1, GL_UNPACK_ALIGNMENT 1:
 *          the list stores the bitmap through _gleFillImage; the replay rasterises it; the readback of the 32x32 framebuffer is hashed.
 *   EMPTY  glReadPixels(GL_STENCIL_INDEX, GL_BITMAP) with GL_PACK_SKIP_PIXELS = skip, LSB_FIRST 0/1 (_gleEmptyImage):
 *          the stencil buffer holds a known pattern; the packed bytes are printed.
 * Prints one line per case; the output is compared between the stock and the rebuilt GLEngine (gld_redirect) - they must be identical. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>

static unsigned hash(const unsigned char *p, int n) { unsigned h = 2166136261u; while (n--) h = (h ^ *p++) * 16777619u; return h; }

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, kCGLPFAStencilSize, 8, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx; if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pb; if (CGLCreatePBuffer(32, 32, GL_TEXTURE_2D, GL_RGBA, 0, &pb)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
    glViewport(0, 0, 32, 32);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, 32, 0, 32, -1, 1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); glPixelStorei(GL_PACK_ALIGNMENT, 1);

    unsigned char src[64]; for (int i = 0; i < 64; i++) src[i] = (unsigned char)(i * 37 + 11);
    static unsigned char fb[32 * 32 * 4];
    int bad = 0;
    for (int lsb = 0; lsb <= 1; lsb++)
        for (int skip = 0; skip < 16; skip++)
            for (int w = 5; w <= 21; w += 8) {
                glPixelStorei(GL_UNPACK_LSB_FIRST, lsb); glPixelStorei(GL_UNPACK_SKIP_PIXELS, skip); glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
                glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT);
                GLuint l = glGenLists(1);
                glNewList(l, GL_COMPILE);
                glBitmap(w, 3, 0, 0, 0, 0, src);
                glEndList();
                glColor3f(1, 1, 1); glRasterPos2i(2, 2);
                glCallList(l);
                glFinish();
                glReadPixels(0, 0, 32, 32, GL_RGBA, GL_UNSIGNED_BYTE, fb);
                printf("FILL lsb=%d skip=%2d w=%2d hash=%08x\n", lsb, skip, w, hash(fb, sizeof fb));
                glDeleteLists(l, 1);
            }
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0); glPixelStorei(GL_UNPACK_LSB_FIRST, 0);

    /* EMPTY: stencil pattern, read back as GL_BITMAP */
    glEnable(GL_STENCIL_TEST); glStencilFunc(GL_ALWAYS, 1, 0xff); glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
    glClearStencil(0); glClear(GL_STENCIL_BUFFER_BIT);
    glColorMask(0, 0, 0, 0);
    glBegin(GL_QUADS); glVertex2i(1, 1); glVertex2i(30, 1); glVertex2i(30, 9); glVertex2i(1, 9); glEnd();
    glBegin(GL_QUADS); glVertex2i(4, 12); glVertex2i(21, 12); glVertex2i(21, 14); glVertex2i(4, 14); glEnd();
    glColorMask(1, 1, 1, 1); glDisable(GL_STENCIL_TEST);
    glFinish();
    for (int lsb = 0; lsb <= 1; lsb++)
        for (int skip = 0; skip < 16; skip++) {
            unsigned char out[128]; memset(out, 0xa5, sizeof out);
            glPixelStorei(GL_PACK_LSB_FIRST, lsb); glPixelStorei(GL_PACK_SKIP_PIXELS, skip); glPixelStorei(GL_PACK_ROW_LENGTH, 0);
            glReadPixels(0, 0, 21, 3, GL_STENCIL_INDEX, GL_BITMAP, out);
            GLenum e = glGetError();
            printf("EMPTY lsb=%d skip=%2d err=%x hash=%08x\n", lsb, skip, e, hash(out, sizeof out));
        }
    GLenum ge = glGetError(); if (ge) { printf("glGetError=0x%x\n", ge); bad = 1; }
    return bad;
}
