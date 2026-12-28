/* issue_uniformmatrix_count0_test.c - #396: glUniformMatrix{2,3,4}fvARB with count == 0 inside a display list.
 * Stock *_CompExec (GL_COMPILE_AND_EXECUTE) and *_Comp (record) copy `count` matrices in a do-while whose exit test is
 * against count-1, so count 0 copies ~2^32 matrices (reads `value`, writes the list arena) until a fault. A conformant driver
 * treats count 0 as a no-op (as the immediate-mode *_Exec does).
 * usage: issue_uniformmatrix_count0_test N MODE      N = 2|3|4 (matrix size), MODE = imm | compile | compexec
 *   imm      control: glUniformMatrix{N}fvARB(loc, 0, ...) outside a list (must return, GL error 0)
 *   compile  glNewList(GL_COMPILE) ... glEndList, then glCallList
 *   compexec glNewList(GL_COMPILE_AND_EXECUTE) ... glEndList
 * Run each case as its own process under `timeout 20`: a crash (SIGSEGV/SIGBUS) or a timeout means the runaway loop was
 * reached; "RESULT: RETURNED" means count 0 was handled. Prints one RESULT line and the GL error. Build on the G5/G4:
 *   cc -std=gnu99 -o issue_um_count0 issue_uniformmatrix_count0_test.c -framework OpenGL -framework ApplicationServices
 * Context setup (pbuffer, GLSL program with `uniform matN m[1]`) is copied from issue310_uniformmatrix4_list_test.c. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc < 3) { fprintf(stderr, "usage: %s 2|3|4 imm|compile|compexec\n", argv[0]); return 2; }
    int n = atoi(argv[1]); int mode = !strcmp(argv[2], "imm") ? 0 : !strcmp(argv[2], "compile") ? 1 : 2;
    if (n < 2 || n > 4) return 2;
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || npix == 0 || !pf) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx = NULL;
    if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pbuf = NULL;
    if (CGLCreatePBuffer(16, 16, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    if (CGLSetCurrentContext(ctx)) { fprintf(stderr, "FAIL SetCurrentContext\n"); return 1; }
    if (CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL SetPBuffer\n"); return 1; }
    char fsrc[256];
    snprintf(fsrc, sizeof fsrc, "#version 110\nuniform mat%d m[1];\nvoid main() { gl_FragColor = vec4(m[0][0][0]); }\n", n);
    const char *vsrc = "#version 110\nvoid main() { gl_Position = gl_Vertex; }\n";
    const char *fp = fsrc; GLint ok;
    GLhandleARB vs = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB); glShaderSourceARB(vs, 1, &vsrc, NULL); glCompileShaderARB(vs);
    GLhandleARB fs = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB); glShaderSourceARB(fs, 1, &fp, NULL); glCompileShaderARB(fs);
    GLhandleARB p = glCreateProgramObjectARB(); glAttachObjectARB(p, vs); glAttachObjectARB(p, fs); glLinkProgramARB(p);
    glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &ok);
    if (!ok) { printf("FAIL: program link\n"); return 1; }
    glUseProgramObjectARB(p);
    GLint loc = glGetUniformLocationARB(p, "m");
    if (loc < 0) { printf("FAIL: no uniform m\n"); return 1; }
    static GLfloat v[64]; for (int i = 0; i < 64; i++) v[i] = (float)(i + 1) / 64.0f;
    glGetError();
    printf("case N=%d mode=%s: calling glUniformMatrix%dfvARB(loc, 0, GL_FALSE, v)\n", n, argv[2], n);
    GLuint l = 0;
    if (mode) { l = glGenLists(1); glNewList(l, mode == 1 ? GL_COMPILE : GL_COMPILE_AND_EXECUTE); }
    if (n == 2) glUniformMatrix2fvARB(loc, 0, GL_FALSE, v); else if (n == 3) glUniformMatrix3fvARB(loc, 0, GL_FALSE, v); else glUniformMatrix4fvARB(loc, 0, GL_FALSE, v);
    if (mode) { glEndList(); if (mode == 1) glCallList(l); glDeleteLists(l, 1); }
    printf("RESULT: RETURNED glGetError=0x%x\n", glGetError());
    return 0;
}
