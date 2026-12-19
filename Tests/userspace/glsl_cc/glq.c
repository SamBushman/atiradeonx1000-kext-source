#include <stdio.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
int main(int argc, char **argv) {
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFADepthSize, 16, 0 };
    CGLPixelFormatObj pf; GLint np; CGLContextObj cx;
    if (CGLChoosePixelFormat(at, &pf, &np) || !pf) { fprintf(stderr, "no pixel format\n"); return 2; }
    if (CGLCreateContext(pf, 0, &cx) || CGLSetCurrentContext(cx)) { fprintf(stderr, "no context\n"); return 2; }
    {   /* GL_ARB_fragment_program limits as the driver reports them (fork G Dec 19, root-causing #358: IL dests 4.. zero in head) */
        static const struct { GLenum e; const char *n; } q[] = {
            {0x88A0,"INSTRUCTIONS"},{0x88A1,"NATIVE_INSTRUCTIONS"},{0x88A2,"TEMPORARIES"},{0x88A3,"NATIVE_TEMPORARIES"},
            {0x88A4,"PARAMETERS"},{0x88A5,"NATIVE_PARAMETERS"},{0x88A6,"ATTRIBS"},{0x88A7,"NATIVE_ATTRIBS"},{0x88A8,"ADDRESS_REGS"},{0x88A9,"NATIVE_ADDRESS_REGS"},
            {0x88AA,"MAX_LOCAL_PARAMS"},{0x88AB,"MAX_ENV_PARAMS"},{0x88B4,"UNDER_NATIVE_LIMITS"},{0x880A,"ALU_INSTRUCTIONS"},{0x880B,"TEX_INSTRUCTIONS"},{0x880C,"TEX_INDIRECTIONS"},
            {0x880D,"NATIVE_ALU"},{0x880E,"NATIVE_TEX"},{0x880F,"NATIVE_TEX_INDIRECTIONS"},{0x8810,"MAX_NATIVE_ALU"},{0x8811,"MAX_NATIVE_TEX"},{0x8812,"MAX_NATIVE_TEX_IND"} };
        typedef void (*pf_t)(GLenum, GLenum, GLint *);
        for (int i = 0; i < (int)(sizeof q / sizeof q[0]); i++) { GLint v = -1; glGetProgramivARB(GL_FRAGMENT_PROGRAM_ARB, q[i].e, &v); printf("FP %s %d\n", q[i].n, v); }
        GLint v = -1; glGetIntegerv(0x8872, &v); printf("MAX_TEXTURE_IMAGE_UNITS %d\n", v); glGetIntegerv(0x8871, &v); printf("MAX_TEXTURE_COORDS %d\n", v);
        glGetIntegerv(0x8B49, &v); printf("MAX_FRAGMENT_UNIFORM_COMPONENTS %d\n", v); glGetIntegerv(0x8B4B, &v); printf("MAX_VARYING_FLOATS %d\n", v);
    }
    return 0;
}
