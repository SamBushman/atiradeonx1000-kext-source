/* gl_d27_ctxstate_test.c - D27 (gldCreateContext zero-initialises the context block; stock malloc'd it and never initialised it).
 * Dumps the glGet state of a FRESH context (every enum 0x0B00..0x0FFF and 0x8000..0x8FFF for which glGetFloatv gives no error, 4 floats each) as text.
 * Use: run on the stock userspace set with MallocPreScribble=1 (fresh malloc blocks filled with 0xaa) and without it, and on the head set; `cmp` the dumps.
 * Stock(no scribble) == stock(scribble) shows no queryable fresh-context state reads uninitialised block bytes; head == stock shows the zeroing changes no queryable state.
 * Limit: only state reachable through glGet; a field only the driver reads is not covered (D27 stays PARTIAL). Fork G, Dec 15.
 * Build: gcc -std=gnu99 -O1 -w -o gl_d27_ctxstate_test gl_d27_ctxstate_test.c -framework OpenGL */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
int main(void) {
    CGLPixelFormatObj pf; GLint npix = 0; CGLContextObj ctx = NULL; CGLPBufferObj pbuf = NULL;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL ctx\n"); return 1; }
    if (CGLCreatePBuffer(64, 64, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf) || CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL pbuffer\n"); return 1; }
    int n = 0;
    for (int pass = 0; pass < 2; pass++) {
        unsigned lo = pass ? 0x8000 : 0x0B00, hi = pass ? 0x9000 : 0x1000;
        for (unsigned e = lo; e < hi; e++) {
            GLfloat f[4] = { -777, -777, -777, -777 }; while (glGetError()) ;
            glGetFloatv(e, f);
            if (glGetError()) continue;
            if (e == 0x1F02 || e == 0x1F00) continue;
            printf("%04x %g %g %g %g\n", e, f[0], f[1], f[2], f[3]); n++;
        }
    }
    printf("STATE ENUMS %d\n", n);
    return 0;
}
