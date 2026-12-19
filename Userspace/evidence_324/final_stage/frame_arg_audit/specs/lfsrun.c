/* lfsrun.c (fork G, Dec 19, #372): end-to-end proof for GLEngine _LFSParserParseOperation: GL_ATI_text_fragment_shader programs with 1, 2 and 3 source operations
   (the sources are the part the rebuilt struct stored 4 bytes early). Per program: glProgramStringARB(GL_TEXT_FRAGMENT_SHADER_ATI) result, GL_PROGRAM_ERROR_POSITION/STRING,
   glGetError, and the rendered pixel (a full quad, constant inputs). Run on stock, head and the fixed image (swap windows) and diff the output text.
   build (G5): gcc -std=gnu99 -o lfsrun lfsrun.c -framework OpenGL -framework ApplicationServices ; run: ./lfsrun > out.txt */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
#define W 32
#define H 32
#ifndef GL_TEXT_FRAGMENT_SHADER_ATI
#define GL_TEXT_FRAGMENT_SHADER_ATI 0x8200
#endif
static const char *P[][2] = {
 {"mov1",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.1, 0.2, 0.3, 0.4};\nEndConstants;\nStartOutputPass;\nMOV r0, c0;\nEndPass;\n"},
 {"add2",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.1, 0.2, 0.3, 0.4};\nCONSTANT c1 = {0.5, 0.25, 0.125, 0.0625};\nEndConstants;\nStartOutputPass;\nADD r0, c0, c1;\nEndPass;\n"},
 {"mul2",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.5, 0.5, 0.5, 1.0};\nCONSTANT c1 = {0.9, 0.6, 0.3, 0.8};\nEndConstants;\nStartOutputPass;\nMUL r0, c0, c1;\nEndPass;\n"},
 {"mad3",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.5, 0.5, 0.5, 1.0};\nCONSTANT c1 = {0.9, 0.6, 0.3, 0.8};\nCONSTANT c2 = {0.05, 0.1, 0.15, 0.0};\nEndConstants;\nStartOutputPass;\nMAD r0, c0, c1, c2;\nEndPass;\n"},
 {"lrp3",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.25, 0.5, 0.75, 1.0};\nCONSTANT c1 = {0.9, 0.6, 0.3, 0.8};\nCONSTANT c2 = {0.05, 0.1, 0.15, 0.2};\nEndConstants;\nStartOutputPass;\nLRP r0, c0, c1, c2;\nEndPass;\n"},
 {"cnd3",   "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.25, 0.75, 0.25, 0.75};\nCONSTANT c1 = {0.9, 0.6, 0.3, 0.8};\nCONSTANT c2 = {0.05, 0.1, 0.15, 0.2};\nEndConstants;\nStartOutputPass;\nCND r0, c1, c2, c0;\nEndPass;\n"},
 {"dot3_2", "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.9, 0.6, 0.3, 0.1};\nCONSTANT c1 = {0.2, 0.4, 0.6, 0.8};\nEndConstants;\nStartOutputPass;\nDOT3 r0, c0, c1;\nEndPass;\n"},
 {"two_ops","!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.1, 0.2, 0.3, 0.4};\nCONSTANT c1 = {0.5, 0.25, 0.125, 0.0625};\nCONSTANT c2 = {0.3, 0.3, 0.3, 0.3};\nEndConstants;\nStartOutputPass;\nADD r1, c0, c1;\nMUL r0, r1, c2;\nEndPass;\n"},
 {"prelim", "!!ATIfs1.0\nStartConstants;\nCONSTANT c0 = {0.1, 0.2, 0.3, 0.4};\nCONSTANT c1 = {0.5, 0.25, 0.125, 0.0625};\nEndConstants;\nStartPrelimPass;\nMOV r1, c0;\nADD r2, r1, c1;\nEndPass;\nStartOutputPass;\nMUL r0, r2, c1;\nEndPass;\n"},
 {"badsrc", "!!ATIfs1.0\nStartOutputPass;\nADD r0, r1, ;\nEndPass;\n"},
};
int main(void) {
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFADepthSize, 16, 0 };
    CGLPixelFormatObj pf; GLint np; CGLContextObj cx;
    if (CGLChoosePixelFormat(at, &pf, &np) || !pf || CGLCreateContext(pf, 0, &cx) || CGLSetCurrentContext(cx)) { fprintf(stderr, "no context\n"); return 2; }
    printf("GL_RENDERER %s\nGL_VERSION %s\n", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    { const char *ex = (const char *)glGetString(GL_EXTENSIONS); printf("GL_ATI_text_fragment_shader %s\n", ex && strstr(ex, "GL_ATI_text_fragment_shader") ? "yes" : "no"); }
    { CGLPBufferObj pb; if (CGLCreatePBuffer(W, H, GL_TEXTURE_2D, GL_RGBA, 0, &pb) || CGLSetPBuffer(cx, pb, 0, 0, 0)) { fprintf(stderr, "no pbuffer\n"); return 3; } }
    glDrawBuffer(GL_FRONT); glReadBuffer(GL_FRONT); glViewport(0, 0, W, H); glDisable(GL_DEPTH_TEST);
    for (unsigned i = 0; i < sizeof P / sizeof *P; i++) {
        GLint pos = -2; unsigned char px[4] = {0xEE,0xEE,0xEE,0xEE};
        while (glGetError()) ;
        glClearColor(0.f, 0.f, 0.f, 0.f); glClear(GL_COLOR_BUFFER_BIT);
        glProgramStringARB(GL_TEXT_FRAGMENT_SHADER_ATI, GL_PROGRAM_FORMAT_ASCII_ARB, (GLsizei)strlen(P[i][1]), P[i][1]);
        GLenum e1 = glGetError(); glGetIntegerv(GL_PROGRAM_ERROR_POSITION_ARB, &pos);
        const char *es = (const char *)glGetString(GL_PROGRAM_ERROR_STRING_ARB);
        glEnable(GL_TEXT_FRAGMENT_SHADER_ATI);
        glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd();
        GLenum e2 = glGetError();
        glDisable(GL_TEXT_FRAGMENT_SHADER_ATI);
        glReadPixels(W/2, H/2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        printf("%-8s progerr=%04x errpos=%d errstr=\"%.60s\" drawerr=%04x px=%02x%02x%02x%02x\n", P[i][0], e1, (int)pos, es ? es : "", e2, px[0], px[1], px[2], px[3]);
        fflush(stdout);
    }
    return 0;
}
