/* issue310_uniformmatrix4_list_test.c - issue #310: glUniformMatrix4fvARB recorded into a display list must replay
 * with every matrix intact (count 1..3, transpose 0/1). Stock GLEngine's _glUniformMatrix4fvARB_Comp records with a
 * 0x30 stride/allocation but writes 0x40 bytes per matrix (heap overflow, overlapping matrices); the rebuilt corpus
 * fixed it to 0x40.
 *
 * Method: a program with `uniform mat4 m[3]`; one fragment shader per (matrix i, column c) outputs m[i][c] as RGBA.
 * Every element of the data this program sends is (i*16+e+1)/64, so a quantised 8-bit readback identifies the exact
 * element (adjacent values are ~4 counts apart). For each (count, transpose) the same upload is done three ways:
 *   IMMEDIATE      control (not in a list)
 *   LIST           glNewList(GL_COMPILE) ... glEndList, then glCallList (twice)
 *   LIST_EXEC      glNewList(GL_COMPILE_AND_EXECUTE) ... glEndList, then glCallList
 * Before each list replay the uniform is overwritten with a different value (0.5), so the replay is what is read back.
 * Only matrices i < count are checked. GLSL mat4 is column-major: m[i][c][r] = data[i*16+c*4+r] (transpose 0) or
 * data[i*16+r*4+c] (transpose 1).
 * Prints one line per mismatch and "RESULT: PASS|FAIL (n mismatches of m checks)". Exit 0 on PASS. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

#define NMAT 3
static GLhandleARB progs[NMAT][4];
static GLint locs[NMAT][4];

static int build(const char *fsrc, GLhandleARB *out) {
    const char *vsrc = "#version 110\nvoid main() { gl_Position = gl_Vertex; }\n";
    GLhandleARB vs = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB); glShaderSourceARB(vs, 1, &vsrc, NULL); glCompileShaderARB(vs);
    GLhandleARB fs = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB); glShaderSourceARB(fs, 1, &fsrc, NULL); glCompileShaderARB(fs);
    GLint ok;
    glGetObjectParameterivARB(vs, GL_OBJECT_COMPILE_STATUS_ARB, &ok); if (!ok) return 0;
    glGetObjectParameterivARB(fs, GL_OBJECT_COMPILE_STATUS_ARB, &ok); if (!ok) return 0;
    GLhandleARB p = glCreateProgramObjectARB();
    glAttachObjectARB(p, vs); glAttachObjectARB(p, fs);
    glLinkProgramARB(p);
    glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &ok);
    if (!ok) return 0;
    *out = p;
    return 1;
}

static void draw_read(GLubyte *out) {
    static const float verts[] = {-1,-1, 1,-1, 1,1, -1,1};
    glVertexPointer(2, GL_FLOAT, 0, verts);
    glEnableClientState(GL_VERTEX_ARRAY);
    glClearColor(0,0,0,0); glClear(GL_COLOR_BUFFER_BIT);
    glDrawArrays(GL_QUADS, 0, 4);
    glFinish();
    static GLubyte buf[16*16*4];
    glReadPixels(0, 0, 16, 16, GL_RGBA, GL_UNSIGNED_BYTE, buf);
    memcpy(out, buf + (8*16+8)*4, 4);
}

static float data[NMAT * 16];

static int checks = 0, bad = 0;

/* upload via `how`, read back every (i<count, c), compare */
static void run_case(int count, int transpose, int how) {
    static const char *hname[] = {"IMMEDIATE", "LIST", "LIST_EXEC"};
    float junk[NMAT * 16];
    for (int k = 0; k < NMAT * 16; k++) junk[k] = 0.5f;
    for (int i = 0; i < count; i++) for (int c = 0; c < 4; c++) {
        GLhandleARB p = progs[i][c];
        glUseProgramObjectARB(p);
        GLint loc = locs[i][c];
        glUniformMatrix4fvARB(loc, NMAT, GL_FALSE, junk);   /* known-different contents first (immediate) */
        if (how == 0) {
            glUniformMatrix4fvARB(loc, count, transpose ? GL_TRUE : GL_FALSE, data);
        } else {
            GLuint l = glGenLists(1);
            glNewList(l, how == 1 ? GL_COMPILE : GL_COMPILE_AND_EXECUTE);
            glUniformMatrix4fvARB(loc, count, transpose ? GL_TRUE : GL_FALSE, data);
            glEndList();
            if (how == 1) glCallList(l);
            glCallList(l);   /* replay again: a mis-sized record shows up on the second walk too */
            glDeleteLists(l, 1);
        }
        GLubyte px[4];
        draw_read(px);
        for (int r = 0; r < 4; r++) {
            float want = transpose ? data[i*16 + r*4 + c] : data[i*16 + c*4 + r];
            int w = (int)(want * 255.0f + 0.5f);
            checks++;
            if (abs((int)px[r] - w) > 1) {
                bad++;
                printf("MISMATCH %s count=%d transpose=%d m[%d][%d][%d] got %d want %d\n", hname[how], count, transpose, i, c, r, px[r], w);
            }
        }
    }
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    CGLError err = CGLChoosePixelFormat(attrs, &pf, &npix);
    if (err || npix == 0 || !pf) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx = NULL;
    if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pbuf = NULL;
    if (CGLCreatePBuffer(16, 16, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    if (CGLSetCurrentContext(ctx)) { fprintf(stderr, "FAIL SetCurrentContext\n"); return 1; }
    if (CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL SetPBuffer\n"); return 1; }
    glViewport(0, 0, 16, 16);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glDisable(GL_DEPTH_TEST);

    for (int k = 0; k < NMAT * 16; k++) data[k] = (float)(k + 1) / 64.0f;   /* matrix i element e: (i*16+e+1)/64 */

    for (int i = 0; i < NMAT; i++) for (int c = 0; c < 4; c++) {
        char src[256];
        snprintf(src, sizeof src, "#version 110\nuniform mat4 m[3];\nvoid main() { gl_FragColor = m[%d][%d]; }\n", i, c);
        if (!build(src, &progs[i][c])) { printf("FAIL: shader build m[%d][%d]\n", i, c); return 1; }
        glUseProgramObjectARB(progs[i][c]);
        locs[i][c] = glGetUniformLocationARB(progs[i][c], "m");
        if (locs[i][c] < 0) { printf("FAIL: no uniform location m[%d][%d]\n", i, c); return 1; }
    }
    for (int count = 1; count <= NMAT; count++)
        for (int tr = 0; tr <= 1; tr++)
            for (int how = 0; how <= 2; how++)
                run_case(count, tr, how);
    GLenum ge = glGetError();
    if (ge) printf("glGetError=0x%x\n", ge);
    printf("RESULT: %s (%d mismatches of %d checks)\n", bad || ge ? "FAIL" : "PASS", bad, checks);
    return bad || ge ? 1 : 0;
}
