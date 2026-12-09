/* glsl_px FILE... : for each file, compile its text as a #version-less fragment shader (vertex shader = pass-through), draw a full-window quad, print the centre pixel as r,g,b.
 * Used for tiger-opengl2-backport/#318 bisection of constant-folding shapes.  Build on the G5: gcc -o glsl_px glsl_px.c -framework OpenGL -framework GLUT. Run from a GUI session. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GLUT/glut.h>
static const char *VS = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; }\n";
int main(int argc, char **argv) {
    int i; glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH); glutInitWindowSize(64, 64); glutCreateWindow("glsl_px");
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] == 'o') { if (argv[i][2]) setenv("GLD_COMP_OFF", argv[i] + 2, 1); else unsetenv("GLD_COMP_OFF"); printf("[GLD_COMP_OFF=%s]\n", argv[i] + 2); continue; }
        FILE *f = fopen(argv[i], "rb"); char *src; long n; GLuint v, fs, p; GLint ok = 0; unsigned char px[4] = {7,7,7,7}; const char *s;
        if (!f) { printf("%s: cannot open\n", argv[i]); continue; }
        fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET); src = malloc(n + 1); fread(src, 1, n, f); src[n] = 0; fclose(f);
        v = glCreateShader(GL_VERTEX_SHADER); s = VS; glShaderSource(v, 1, &s, 0); glCompileShader(v);
        fs = glCreateShader(GL_FRAGMENT_SHADER); s = src; glShaderSource(fs, 1, &s, 0); glCompileShader(fs);
        p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, fs); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &ok);
        if (!ok) { printf("%s: link failed\n", argv[i]); free(src); continue; }
        glUseProgram(p); glViewport(0, 0, 64, 64); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glColor4f(1, 1, 1, 1);
        glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd();
        glFinish(); glUseProgram(0); glReadBuffer(GL_BACK); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        printf("%-28s %3u,%3u,%3u,%3u\n", argv[i], px[0], px[1], px[2], px[3]); fflush(stdout);
        glDeleteProgram(p); free(src);
    }
    return 0;
}
