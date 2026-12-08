/* NPOT REPEAT probe (#9, Dec 8 2026): ordered NPOT 2D cases; REPEAT is the FIRST textured draw of the process.
 * Build (Tiger): gcc -o npot_probe npot_probe.c -framework OpenGL -framework GLUT */
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <GLUT/glut.h>

static void err(const char *where) { GLenum e; int n = 0; while ((e = glGetError()) != GL_NO_ERROR && n++ < 8) printf("  GL error 0x%04x after %s\n", e, where); if (!n) printf("  (no GL error after %s)\n", where); }
static const char *sel = ""; static int want(const char *name) { char tag[4] = {name[0], name[1], 0}; return !sel[0] || strstr(sel, tag) != NULL; }
static int use_fp = 0; static GLuint fp_id;
static void npot_pattern(const char *name, GLenum target, int w, int h, GLenum filt, GLenum wrap, float reps) {
    if (!want(name)) return;
    GLuint t; unsigned char *d = malloc(w * h * 4), *win = malloc(128 * 128 * 4); int x, y, bad = 0, shown = 0, n = 0;
    printf("[C] pattern %s %dx%d texcoord range 0..%g\n", name, w, h, reps);
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        unsigned char *q = d + 4 * (y * w + x); q[0] = x * 2; q[1] = y * 4; q[2] = 128; q[3] = 255; }
    glGenTextures(1, &t); glBindTexture(target, t);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri(target, GL_TEXTURE_MAG_FILTER, filt);
    glTexParameteri(target, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(target, GL_TEXTURE_WRAP_T, wrap);
    glGetError(); glTexImage2D(target, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); err("glTexImage2D");
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glViewport(0, 0, 128, 128);
    glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(target); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); glColor4f(1,1,1,1);
    if (use_fp) glEnable(GL_FRAGMENT_PROGRAM_ARB);
    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(reps,0); glVertex2f(1,-1);
    glTexCoord2f(reps,reps); glVertex2f(1,1); glTexCoord2f(0,reps); glVertex2f(-1,1);
    glEnd(); if (use_fp) glDisable(GL_FRAGMENT_PROGRAM_ARB); glDisable(target); glFinish(); glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, win);
    for (y = 4; y < 124; y += 8) for (x = 4; x < 124; x += 8) {   /* sample points away from texel edges */
        float u = (x + 0.5f) / 128.0f * reps + 0.0013f, v = (y + 0.5f) / 128.0f * reps + 0.0013f; int tx, ty; unsigned char *g = win + 4 * (y * 128 + x);
        u -= (float)(int)u; v -= (float)(int)v; tx = (int)(u * w); ty = (int)(v * h);
        if (filt == GL_NEAREST) {
            n++;
            if (g[0] != (unsigned char)(tx * 2) || g[1] != (unsigned char)(ty * 4) || g[2] != 128) {
                bad++; if (shown++ < 4) printf("    MISMATCH win(%d,%d) got %u,%u,%u expect %u,%u,128 (texel %d,%d)\n", x, y, g[0], g[1], g[2], tx*2, ty*4, tx, ty);
            }
        }
    }
    printf("  nearest-sample check: %d of %d sample points mismatch\n", bad, n);
    if (filt != GL_NEAREST) printf("  (non-nearest filter: values not checked, centre = %u,%u,%u)\n", win[4*(64*128+64)], win[4*(64*128+64)+1], win[4*(64*128+64)+2]);
    free(d); free(win);
}
static void npot_mip(const char *name, int w, int h, GLenum minf, GLenum wrap, float reps, int gen, int vp) {
    if (!want(name)) return;
    GLuint t; unsigned char *d = malloc(w * h * 4), *win = malloc(128 * 128 * 4); int x, y, bad = 0, n = 0, shown = 0;
    printf("[M] %s %dx%d texcoord range 0..%g\n", name, w, h, reps);
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) { unsigned char *q = d + 4 * (y * w + x); q[0] = x * 2; q[1] = y * 4; q[2] = 128; q[3] = 255; }
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minf); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    if (gen == 1) glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP_SGIS, GL_TRUE);
    glGetError(); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); err("glTexImage2D");
    if (gen == 2) { glGenerateMipmapEXT(GL_TEXTURE_2D); err("glGenerateMipmapEXT"); }
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glViewport(0, 0, 128, 128); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT); glViewport(0, 0, vp, vp);
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); glColor4f(1,1,1,1);
    glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(reps,0); glVertex2f(1,-1);
    glTexCoord2f(reps,reps); glVertex2f(1,1); glTexCoord2f(0,reps); glVertex2f(-1,1); glEnd();
    glDisable(GL_TEXTURE_2D); glFinish(); glReadBuffer(GL_BACK); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, win);
    for (y = 2; y < vp - 1; y += vp / 14 ? vp / 14 : 1) for (x = 2; x < vp - 1; x += vp / 14 ? vp / 14 : 1) {
        float u = (x + 0.5f) / (float)vp * reps, v = (y + 0.5f) / (float)vp * reps; int tx, ty, ex, ey; unsigned char *g = win + 4 * (y * 128 + x);
        u -= (float)(int)u; v -= (float)(int)v; tx = (int)(u * w); ty = (int)(v * h); ex = tx * 2; ey = ty * 4; n++;
        if (abs((int)g[0] - ex) > 14 + (128 / vp) * 6 || abs((int)g[1] - ey) > 20 + (128 / vp) * 8 || abs((int)g[2] - 128) > 6) { bad++; if (shown++ < 3) printf("    MISMATCH win(%d,%d) got %u,%u,%u expect ~%d,%d,128\n", x, y, g[0], g[1], g[2], ex, ey); }
    }
    printf("  tolerance check: %d of %d sample points outside tolerance (renderer: %s)\n", bad, n, glGetString(GL_RENDERER)); free(d); free(win);
}
static void runtests(void) {
    static int ran = 0; if (ran++) return;
    printf("NPOT advertised: %s\n", strstr((const char *)glGetString(GL_EXTENSIONS), "GL_ARB_texture_non_power_of_two") ? "yes" : "no");
    npot_mip("M1 POT 128x64 LINEAR_MIPMAP_LINEAR GENERATE_MIPMAP control", 128, 64, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP_TO_EDGE, 1.0f, 1, 128);
    npot_mip("M2 NPOT 100x60 LINEAR_MIPMAP_LINEAR GENERATE_MIPMAP CLAMP", 100, 60, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP_TO_EDGE, 1.0f, 1, 128);
    npot_mip("M3 NPOT 100x60 LINEAR_MIPMAP_NEAREST glGenerateMipmapEXT CLAMP", 100, 60, GL_LINEAR_MIPMAP_NEAREST, GL_CLAMP_TO_EDGE, 1.0f, 2, 128);
    npot_mip("M4 NPOT 100x60 LINEAR_MIPMAP_LINEAR GENERATE_MIPMAP REPEAT x2", 100, 60, GL_LINEAR_MIPMAP_LINEAR, GL_REPEAT, 2.0f, 1, 128);
    npot_mip("M5 POT 128x64 LINEAR_MIPMAP_LINEAR minified to 32x32", 128, 64, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP_TO_EDGE, 1.0f, 1, 32);
    npot_mip("M6 NPOT 100x60 LINEAR_MIPMAP_LINEAR CLAMP minified to 32x32", 100, 60, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP_TO_EDGE, 1.0f, 1, 32);
    npot_mip("M7 NPOT 100x60 LINEAR_MIPMAP_LINEAR REPEAT x2 minified to 64x64", 100, 60, GL_LINEAR_MIPMAP_LINEAR, GL_REPEAT, 2.0f, 1, 64);
    npot_pattern("R1 NPOT 100x60 NEAREST/REPEAT (first textured draw)", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
    npot_pattern("R2 NPOT 100x60 NEAREST/CLAMP after REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
    npot_pattern("R3 NPOT 100x60 NEAREST/REPEAT again", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
    npot_pattern("R4 NPOT 100x60 LINEAR/REPEAT (values not checked)", GL_TEXTURE_2D, 100, 60, GL_LINEAR, GL_REPEAT, 2.0f);
    npot_pattern("R5 POT 64x64 NEAREST/REPEAT control", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_REPEAT, 2.0f);
    {   const char *p = "!!ARBfp1.0\nTEMP c;\nTEX c, fragment.texcoord[0], texture[0], 2D;\nMOV result.color, c;\nEND\n";
        glGenProgramsARB(1, &fp_id); glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB, fp_id);
        glProgramStringARB(GL_FRAGMENT_PROGRAM_ARB, GL_PROGRAM_FORMAT_ASCII_ARB, (GLsizei)strlen(p), p); err("glProgramStringARB");
        use_fp = 1;
        npot_pattern("P1 ARBfp TEX NPOT 100x60 NEAREST/REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P2 ARBfp TEX NPOT 100x60 NEAREST/CLAMP after REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
        npot_pattern("P3 ARBfp TEX NPOT 100x60 NEAREST/REPEAT again", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P4 ARBfp TEX POT 64x64 NEAREST/REPEAT control", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_REPEAT, 2.0f);
    }
    exit(0);
}
static void display(void) { runtests(); }
int main(int argc, char **argv) {
    if (argc > 1) sel = argv[1]; glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(128, 128); glutCreateWindow("npot_probe");
    glutDisplayFunc(display); glutShowWindow(); glutMainLoop(); return 0;
}
