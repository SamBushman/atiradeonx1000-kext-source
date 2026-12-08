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
        if (wrap == GL_MIRRORED_REPEAT) { int ku = (int)u, kv = (int)v; u -= ku; v -= kv; if (ku & 1) u = 1.0f - u; if (kv & 1) v = 1.0f - v; }
        else if (wrap == GL_CLAMP_TO_EDGE) { if (u > 0.9999f) u = 0.9999f; if (v > 0.9999f) v = 0.9999f; }
        else { u -= (float)(int)u; v -= (float)(int)v; }
        tx = (int)(u * w); ty = (int)(v * h); if (tx > w - 1) tx = w - 1; if (ty > h - 1) ty = h - 1;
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
        if (wrap == GL_MIRRORED_REPEAT) { int ku = (int)u, kv = (int)v; u -= ku; v -= kv; if (ku & 1) u = 1.0f - u; if (kv & 1) v = 1.0f - v; }
        else if (wrap == GL_CLAMP_TO_EDGE) { if (u > 0.9999f) u = 0.9999f; if (v > 0.9999f) v = 0.9999f; }
        else { u -= (float)(int)u; v -= (float)(int)v; }
        tx = (int)(u * w); ty = (int)(v * h); if (tx > w - 1) tx = w - 1; if (ty > h - 1) ty = h - 1; ex = tx * 2; ey = ty * 4; n++;
        if (abs((int)g[0] - ex) > 14 + (128 / vp) * 6 || abs((int)g[1] - ey) > 20 + (128 / vp) * 8 || abs((int)g[2] - 128) > 6) { bad++; if (shown++ < 3) printf("    MISMATCH win(%d,%d) got %u,%u,%u expect ~%d,%d,128\n", x, y, g[0], g[1], g[2], ex, ey); }
    }
    printf("  tolerance check: %d of %d sample points outside tolerance (renderer: %s)\n", bad, n, glGetString(GL_RENDERER)); free(d); free(win);
}
static void npot_levels(const char *name, int w, int h) {
    GLuint t; int k, nl = 0, ww = w, hh = h, bad = 0; unsigned char *d, px[4];
    if (!want(name)) return;
    printf("[L] %s %dx%d explicit levels, solid colour per level, NEAREST_MIPMAP_NEAREST\n", name, w, h);
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    for (k = 0; ; k++) {
        int i; d = malloc(ww * hh * 4);
        for (i = 0; i < ww * hh; i++) { d[4*i] = 40 * k + 20; d[4*i+1] = 255 - 40 * k; d[4*i+2] = 100; d[4*i+3] = 255; }
        glTexImage2D(GL_TEXTURE_2D, k, GL_RGBA8, ww, hh, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); free(d); nl++;
        if (ww == 1 && hh == 1) break; if (ww > 1) ww /= 2; if (hh > 1) hh /= 2;
    }
    err("glTexImage2D levels");
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    for (k = 0; k < nl; k++) {
        int vw = w >> k, vh = h >> k; if (vw < 1) vw = 1; if (vh < 1) vh = 1;
        glViewport(0, 0, 128, 128); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT); glViewport(0, 0, vw, vh);
        glColor4f(1,1,1,1); glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1);
        glTexCoord2f(1,1); glVertex2f(1,1); glTexCoord2f(0,1); glVertex2f(-1,1); glEnd(); glFinish();
        glReadBuffer(GL_BACK); glReadPixels(vw / 2, vh / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        printf("  level %d (draw %dx%d): got %u,%u,%u expect %d,%d,100 %s\n", k, vw, vh, px[0], px[1], px[2], 40*k+20, 255-40*k,
               (abs(px[0] - (40*k+20)) < 3 && abs(px[1] - (255-40*k)) < 3) ? "OK" : "MISMATCH");
        if (!(abs(px[0] - (40*k+20)) < 3 && abs(px[1] - (255-40*k)) < 3)) bad++;
    }
    glDisable(GL_TEXTURE_2D); printf("  levels wrong: %d of %d (renderer: %s)\n", bad, nl, glGetString(GL_RENDERER));
}
static void npot_decode(const char *name, int w, int h, int lvl) {
    GLuint t; int k, ww = w, hh = h, x, y, vw, vh; unsigned char *d, px[4];
    if (!want(name)) return;
    printf("[D] %s %dx%d decode memory offset read for level %d (needs NPOT_FILL=1)\n", name, w, h, lvl);
    glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    for (k = 0; ; k++) {
        d = calloc(ww * hh * 4, 1); glTexImage2D(GL_TEXTURE_2D, k, GL_RGBA8, ww, hh, 0, GL_RGBA, GL_UNSIGNED_BYTE, d); free(d);
        if (ww == 1 && hh == 1) break; if (ww > 1) ww /= 2; if (hh > 1) hh /= 2;
    }
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_LOD, (float)lvl); glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_LOD, (float)lvl);
    glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    vw = w >> lvl; vh = h >> lvl; if (vw < 1) vw = 1; if (vh < 1) vh = 1;
    glViewport(0, 0, 128, 128); glClearColor(1,1,0,1); glClear(GL_COLOR_BUFFER_BIT); glViewport(0, 0, vw, vh);
    glColor4f(1,1,1,1); glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1);
    glTexCoord2f(1,1); glVertex2f(1,1); glTexCoord2f(0,1); glVertex2f(-1,1); glEnd(); glFinish(); glReadBuffer(GL_BACK);
    { int pts[8][2]; int pi; pts[0][0]=0; pts[0][1]=0; pts[1][0]=1; pts[1][1]=0; pts[2][0]=0; pts[2][1]=1; pts[3][0]=vw-1; pts[3][1]=0;
      pts[4][0]=0; pts[4][1]=vh-1; pts[5][0]=vw-1; pts[5][1]=vh-1; pts[6][0]=vw/2; pts[6][1]=vh/2; pts[7][0]=vw/2+1; pts[7][1]=vh/2;
      for (pi = 0; pi < 8; pi++) { x = pts[pi][0]; y = pts[pi][1];
        glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        printf("  level %d texel(%d,%d): rgba %u,%u,%u,%u -> byte offset %u\n", lvl, x, y, px[0], px[1], px[2], px[3], (px[0] + 256 * px[1]) * 32 + px[2] * 4); } }
    glDisable(GL_TEXTURE_2D);
}
static void runtests(void) {
    static int ran = 0; if (ran++) return;
    printf("NPOT advertised: %s\n", strstr((const char *)glGetString(GL_EXTENSIONS), "GL_ARB_texture_non_power_of_two") ? "yes" : "no");
    npot_decode("D3 NPOT 128x48 level1", 128, 48, 1);
    npot_decode("D4 NPOT 128x48 level2", 128, 48, 2);
    npot_decode("D0 NPOT 100x60 level0", 100, 60, 0);
    npot_decode("D1 NPOT 100x60 level1", 100, 60, 1);
    npot_decode("D2 NPOT 100x60 level2", 100, 60, 2);
    npot_levels("L1 POT 128x64", 128, 64);
    npot_levels("L2 NPOT 100x60", 100, 60);
    npot_levels("L3 NPOT 101x61", 101, 61);
    npot_levels("L4 NPOT 96x64 (width only)", 96, 64);
    npot_levels("L5 NPOT 128x48 (height only)", 128, 48);
    npot_levels("L6 NPOT 64x96 (height only, tall)", 64, 96);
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
    npot_pattern("R6 NPOT 100x60 NEAREST/MIRRORED_REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_MIRRORED_REPEAT, 2.0f);
    npot_pattern("R7 NPOT 100x60 NEAREST/REPEAT after MIRRORED", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
    npot_pattern("R8 NPOT 100x60 NEAREST/MIRRORED_REPEAT x3", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_MIRRORED_REPEAT, 3.0f);
    npot_pattern("R9 POT 64x64 NEAREST/MIRRORED_REPEAT control", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_MIRRORED_REPEAT, 2.0f);
    npot_pattern("Ra NPOT 100x60 NEAREST/CLAMP x2 (must clamp, not wrap)", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 2.0f);
    {   const char *p = "!!ARBfp1.0\nTEMP c;\nTEX c, fragment.texcoord[0], texture[0], 2D;\nMOV result.color, c;\nEND\n";
        glGenProgramsARB(1, &fp_id); glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB, fp_id);
        glProgramStringARB(GL_FRAGMENT_PROGRAM_ARB, GL_PROGRAM_FORMAT_ASCII_ARB, (GLsizei)strlen(p), p); err("glProgramStringARB");
        use_fp = 1;
        npot_pattern("P1 ARBfp TEX NPOT 100x60 NEAREST/REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P2 ARBfp TEX NPOT 100x60 NEAREST/CLAMP after REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
        npot_pattern("P3 ARBfp TEX NPOT 100x60 NEAREST/REPEAT again", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P4 ARBfp TEX POT 64x64 NEAREST/REPEAT control", GL_TEXTURE_2D, 64, 64, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P5 ARBfp TEX NPOT 100x60 NEAREST/MIRRORED_REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_MIRRORED_REPEAT, 2.0f);
        npot_pattern("P6 ARBfp TEX NPOT 100x60 NEAREST/CLAMP after MIRRORED", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 1.0f);
        npot_pattern("P7 ARBfp TEX NPOT 100x60 NEAREST/CLAMP x2 (must clamp, not wrap)", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 2.0f);
        npot_pattern("P8 ARBfp TEX NPOT 100x60 NEAREST/REPEAT after CLAMP x2", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_REPEAT, 2.0f);
        npot_pattern("P9 ARBfp TEX NPOT 100x60 NEAREST/MIRRORED after REPEAT", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_MIRRORED_REPEAT, 2.0f);
        npot_pattern("Pa ARBfp TEX NPOT 100x60 NEAREST/CLAMP x2 after MIRRORED", GL_TEXTURE_2D, 100, 60, GL_NEAREST, GL_CLAMP_TO_EDGE, 2.0f);
    }
    exit(0);
}
static void display(void) { runtests(); }
int main(int argc, char **argv) {
    if (argc > 1) sel = argv[1]; glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(128, 128); glutCreateWindow("npot_probe");
    glutDisplayFunc(display); glutShowWindow(); glutMainLoop(); return 0;
}
