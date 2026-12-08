/* NPOT mipmapped upload timing (#9, Dec 8 2026). For each size, re-specifies a full RGBA8 mip chain and draws one
 * tiny quad (the driver uploads lazily at the draw), N times, and prints ms per iteration.
 * Build (Tiger): gcc -o npot_upload_bench npot_upload_bench.c -framework OpenGL -framework GLUT */
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>

static double now(void) { struct timeval tv; gettimeofday(&tv, NULL); return tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0; }

static void bench(const char *name, int w0, int h0, int iters) {
    GLuint t; unsigned char *d = malloc(w0 * h0 * 4); int i, l, w, h; double t0, t1;
    for (i = 0; i < w0 * h0 * 4; i++) d[i] = (unsigned char)(i * 7);
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glEnable(GL_TEXTURE_2D); glViewport(0, 0, 128, 128);
    for (i = -2; i < iters; i++) {                   /* two warm-up iterations */
        if (i == 0) { glFinish(); t0 = now(); }
        for (l = 0, w = w0, h = h0; ; l++) {
            glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d);
            if (w == 1 && h == 1) break; w = w > 1 ? w / 2 : 1; h = h > 1 ? h / 2 : 1;
        }
        glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(-0.99f,-1);
        glTexCoord2f(1,1); glVertex2f(-0.99f,-0.99f); glTexCoord2f(0,1); glVertex2f(-1,-0.99f); glEnd();
        glFinish();
    }
    t1 = now();
    printf("[B] %-22s %4dx%-4d %d iterations: %.2f ms per full-chain upload+draw (renderer %s)\n", name, w0, h0, iters, (t1 - t0) / iters, (const char *)glGetString(GL_RENDERER));
    glDisable(GL_TEXTURE_2D); glDeleteTextures(1, &t); free(d);
}
static void display(void) {
    bench("POT", 1024, 512, 40); bench("NPOT", 1000, 500, 40);
    bench("POT small", 256, 128, 200); bench("NPOT small", 250, 120, 200);
    fflush(stdout); exit(0);
}
int main(int argc, char **argv) {
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(128, 128); glutCreateWindow("npot_upload_bench");
    glutDisplayFunc(display); glutShowWindow(); glutMainLoop(); return 0;
}
