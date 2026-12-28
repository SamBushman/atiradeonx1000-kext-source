/* count==0 reachability test for glUniformMatrix{2,3,4}fvARB in a display list (fork G, Dec 28). NOT RUN yet (G5 runs go through H).
 * The stock/rebuilt *_CompExec (GL_COMPILE_AND_EXECUTE) call *_Comp first; *_Comp copies in a do-while whose exit is count-1, so count==0
 * copies 2^32 matrices (reads from `value`, writes into the display-list arena) until a fault. Expect: process crashes (SIGBUS/SIGSEGV) or hangs
 * on the glUniformMatrix3fvARB call below; a conformant driver returns (count 0 is a no-op outside lists). Build: cc -o t issue_uniformmatrix_count0_test.c -framework OpenGL -framework ApplicationServices
 * Needs a GL context with GLSL (pbuffer or window) as in issue310_uniformmatrix4_list_test.c; context setup is copied from there. */
#include <OpenGL/gl.h>
#include <stdio.h>
extern void glUniformMatrix3fvARB(GLint loc, GLsizei count, GLboolean transpose, const GLfloat *v);
int main(void) {
    static GLfloat m[9 * 4] = {1};
    /* ... create/make current a context exactly as issue310_uniformmatrix4_list_test.c does (omitted: share its setup) ... */
    GLuint l = glGenLists(1);
    glNewList(l, GL_COMPILE_AND_EXECUTE);
    printf("calling glUniformMatrix3fvARB(0, 0, GL_FALSE, m)\n"); fflush(stdout);
    glUniformMatrix3fvARB(0, 0, GL_FALSE, m);
    printf("returned\n");
    glEndList();
    return 0;
}
