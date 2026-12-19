/* ffmatrix.c (fork G, Dec 19): fixed-function pipeline matrix, layer 3a. Every case sets state, clears (0.1,0.2,0.3,0.4), draws, reads back the
   32x32 RGBA8 pixels (and, where relevant, depth/stencil) and prints one line: name fnv32 px(16,16) px(3,5) px(28,27). Stock vs head outputs are
   compared with diff (exact). Same pbuffer context as glslexec5. usage: ffmatrix [prefix-filter] */
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
#include <stdarg.h>
#include <time.h>
#include <sys/time.h>
#define W 32
#define H 32
static int quiet, cnt, startat, endat = 1 << 30, loopmode;
static int ffprintf(const char *fmt, ...) { if (quiet) return 0; va_list ap; va_start(ap, fmt); int r = vprintf(fmt, ap); va_end(ap); return r; }
#define printf ffprintf
static const char *filt;
static unsigned char px[W * H * 4];
static unsigned fnv(const unsigned char *b, int n) { unsigned h = 2166136261u; for (int i = 0; i < n; i++) h = (h ^ b[i]) * 16777619u; return h; }
static unsigned stable[8192]; static int lastcnt; static int mism, ncase; static unsigned long long totcases;
static void report(const char *nm) {
    glFinish(); glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, px);
    if (loopmode) { unsigned h = fnv(px, sizeof px); if (!h) h = 1; int k = cnt * 2 + (cnt == lastcnt); lastcnt = cnt; if (k < 8192) { if (stable[k] && stable[k] != h) { mism++; fprintf(stderr, "MISMATCH case %d %s %08x != %08x\n", cnt, nm, h, stable[k]); } else if (!stable[k]) stable[k] = h; } totcases++; }
    int a = (16 * W + 16) * 4, b = (5 * W + 3) * 4, c = (27 * W + 28) * 4;
    if (!strncmp(nm, "depth.", 6) || !strncmp(nm, "stencil.", 8)) { static float dd[W * H]; static unsigned char ss[W * H]; glReadPixels(0, 0, W, H, GL_DEPTH_COMPONENT, GL_FLOAT, dd); glReadPixels(0, 0, W, H, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, ss); printf("%s.ds d=%08x s=%08x\n", nm, fnv((unsigned char *)dd, sizeof dd), fnv(ss, sizeof ss)); }
    printf("%s %08x (%d,%d,%d,%d) (%d,%d,%d,%d) (%d,%d,%d,%d) err=%x\n", nm, fnv(px, sizeof px), px[a], px[a + 1], px[a + 2], px[a + 3], px[b], px[b + 1], px[b + 2], px[b + 3], px[c], px[c + 1], px[c + 2], px[c + 3], glGetError());
}
static int want(const char *nm) { if (filt && strncmp(nm, filt, strlen(filt))) return 0; if (loopmode && strstr(nm, ".DEC.")) return 0; cnt++; if (cnt < startat || cnt > endat) return 0; printf("@%d %s\n", cnt, nm); fflush(stdout); return 1; }
static void reset(void) {
    glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST); glDisable(GL_STENCIL_TEST); glDisable(GL_ALPHA_TEST); glDisable(GL_FOG); glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
    glDisable(GL_SCISSOR_TEST); glDisable(GL_CULL_FACE); for (int i = 0; i < 6; i++) glDisable(GL_CLIP_PLANE0 + i);
    glColorMask(1, 1, 1, 1); glDepthMask(1); glStencilMask(~0u); glBlendEquation(GL_FUNC_ADD); glBlendFunc(GL_ONE, GL_ZERO); glDepthFunc(GL_LESS); glAlphaFunc(GL_ALWAYS, 0);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, 1, 0, 1, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glColor4f(1, 1, 1, 1); glClearColor(0.1f, 0.2f, 0.3f, 0.4f); glClearDepth(1.0); glClearStencil(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
static void quad(float z, float s0, float s1) { glBegin(GL_QUADS); glTexCoord2f(s0, s0); glVertex3f(0, 0, z); glTexCoord2f(s1, s0); glVertex3f(1, 0, z); glTexCoord2f(s1, s1); glVertex3f(1, 1, z); glTexCoord2f(s0, s1); glVertex3f(0, 1, z); glEnd(); }
static const char *nmv(GLenum e);
/* ---------- textures ---------- */
static unsigned char texdata[8 * 8 * 4];
static void texfill(void) { for (int i = 0; i < 8 * 8; i++) { texdata[i * 4] = (i * 37 + 11) & 255; texdata[i * 4 + 1] = (i * 91 + 7) & 255; texdata[i * 4 + 2] = (i * 53 + 200) & 255; texdata[i * 4 + 3] = (i * 29 + 90) & 255; } }
static void tex_cases(void) {
    struct { const char *n; GLint ifmt; GLenum fmt; } F[] = { { "RGBA8", GL_RGBA8, GL_RGBA }, { "RGB8", GL_RGB8, GL_RGB }, { "LUM8", GL_LUMINANCE8, GL_LUMINANCE }, { "ALPHA8", GL_ALPHA8, GL_ALPHA }, { "LUMA8", GL_LUMINANCE8_ALPHA8, GL_LUMINANCE_ALPHA }, { "INT8", GL_INTENSITY8, GL_LUMINANCE }, { "RGBA4", GL_RGBA4, GL_RGBA }, { "RGB5A1", GL_RGB5_A1, GL_RGBA }, { "RGB565", GL_RGB5, GL_RGB }, { "RGBA16", GL_RGBA16, GL_RGBA } };
    struct { const char *n; GLint v; } FL[] = { { "N", GL_NEAREST }, { "L", GL_LINEAR }, { "NMN", GL_NEAREST_MIPMAP_NEAREST }, { "LMN", GL_LINEAR_MIPMAP_NEAREST }, { "NML", GL_NEAREST_MIPMAP_LINEAR }, { "LML", GL_LINEAR_MIPMAP_LINEAR } };
    struct { const char *n; GLint v; } WR[] = { { "REP", GL_REPEAT }, { "CLP", GL_CLAMP }, { "CTE", GL_CLAMP_TO_EDGE }, { "MIR", 0x8370 }, { "CTB", 0x812D } };
    float sc[2][2] = { { -0.5f, 1.5f }, { -2.0f, 6.0f } };
    for (int f = 0; f < 10; f++) for (int fl = 0; fl < 6; fl++) for (int w = 0; w < 5; w++) for (int s = 0; s < 2; s++) {
        char nm[96]; snprintf(nm, sizeof nm, "tex.%s.%s.%s.s%d", F[f].n, FL[fl].n, WR[w].n, s); if (!want(nm)) continue;
        reset(); GLuint id; glGenTextures(1, &id); glBindTexture(GL_TEXTURE_2D, id);
        glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, GL_TRUE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, F[f].ifmt, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, texdata); (void)F[f].fmt;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, FL[fl].v); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, FL[fl].v > GL_LINEAR ? GL_LINEAR : FL[fl].v);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, WR[w].v); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, WR[w].v);
        { float bc[4] = { 0.9f, 0.1f, 0.5f, 0.7f }; glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, bc); }
        glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); quad(0, sc[s][0], sc[s][1]); report(nm); glDeleteTextures(1, &id);
    }
    { GLenum CFm[3] = { 0x83F1, 0x83F2, 0x83F3 }; int bs[3] = { 8, 16, 16 }; const char *cn[3] = { "DXT1", "DXT3", "DXT5" };
      for (int c = 0; c < 3; c++) for (int fl = 0; fl < 6; fl++) for (int w = 0; w < 2; w++) {
        char nm[96]; snprintf(nm, sizeof nm, "ctex.%s.%s.%s", cn[c], FL[fl].n, WR[w * 2].n); if (!want(nm)) continue;
        reset(); unsigned char blk[64]; for (int i = 0; i < 64; i++) blk[i] = (i * 73 + c * 31 + 19) & 255; GLuint id; glGenTextures(1, &id); glBindTexture(GL_TEXTURE_2D, id); glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, GL_FALSE);
        glCompressedTexImage2D(GL_TEXTURE_2D, 0, CFm[c], 8, 8, 0, bs[c] * 4, blk); glCompressedTexImage2D(GL_TEXTURE_2D, 1, CFm[c], 4, 4, 0, bs[c], blk + 8); glCompressedTexImage2D(GL_TEXTURE_2D, 2, CFm[c], 2, 2, 0, bs[c], blk + 16); glCompressedTexImage2D(GL_TEXTURE_2D, 3, CFm[c], 1, 1, 0, bs[c], blk + 24);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, FL[fl].v); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, FL[fl].v > GL_LINEAR ? GL_LINEAR : FL[fl].v);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, WR[w * 2].v); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, WR[w * 2].v); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); quad(0, -0.5f, 1.5f); report(nm); glDeleteTextures(1, &id); } }
    GLenum EV[] = { GL_MODULATE, GL_REPLACE, GL_DECAL, GL_BLEND, GL_ADD }; const char *EN[] = { "MOD", "REP", "DEC", "BLD", "ADD" };
    for (int f = 0; f < 10; f++) for (int e = 0; e < 5; e++) for (int ca = 0; ca < 2; ca++) {
        char nm[96]; snprintf(nm, sizeof nm, "texenv.%s.%s.c%d", F[f].n, EN[e], ca); if (!want(nm)) continue;
        reset(); GLuint id; glGenTextures(1, &id); glBindTexture(GL_TEXTURE_2D, id); glTexImage2D(GL_TEXTURE_2D, 0, F[f].ifmt, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, texdata);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        { float ec[4] = { 0.8f, 0.3f, 0.6f, 0.5f }; glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, ec); }
        glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, EV[e]); if (ca) glColor4f(0.7f, 0.5f, 0.9f, 0.6f); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        quad(0, 0, 1); report(nm); glDeleteTextures(1, &id);
    }
}
/* ---------- blend / depth / stencil / alpha / mask / scissor ---------- */
static void state_cases(void) {
    GLenum BF[] = { GL_ZERO, GL_ONE, GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR, GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DST_ALPHA, GL_ONE_MINUS_DST_ALPHA, GL_SRC_ALPHA_SATURATE, GL_CONSTANT_COLOR, GL_ONE_MINUS_CONSTANT_COLOR, GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA };
    for (int s = 0; s < 15; s++) for (int d = 0; d < 15; d++) { char nm[64]; snprintf(nm, sizeof nm, "blend.%d.%d", s, d); if (!want(nm)) continue;
        reset(); glEnable(GL_BLEND); glBlendColor(0.3f, 0.6f, 0.9f, 0.2f); glBlendFunc(BF[s], BF[d]); glColor4f(0.8f, 0.5f, 0.2f, 0.6f); quad(0, 0, 1); report(nm); }
    GLenum EQ[] = { GL_FUNC_ADD, GL_FUNC_SUBTRACT, GL_FUNC_REVERSE_SUBTRACT, GL_MIN, GL_MAX };
    for (int e = 0; e < 5; e++) for (int f = 0; f < 3; f++) { char nm[64]; snprintf(nm, sizeof nm, "blendeq.%d.%d", e, f); if (!want(nm)) continue;
        reset(); glEnable(GL_BLEND); glBlendEquation(EQ[e]); GLenum sf[3] = { GL_ONE, GL_SRC_ALPHA, GL_ONE }; GLenum df[3] = { GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO }; glBlendFunc(sf[f], df[f]); glColor4f(0.8f, 0.5f, 0.2f, 0.6f); quad(0, 0, 1); report(nm); }
    GLenum CF[] = { GL_NEVER, GL_LESS, GL_EQUAL, GL_LEQUAL, GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS };
    for (int f = 0; f < 8; f++) for (int m = 0; m < 2; m++) for (int z = 0; z < 3; z++) { char nm[64]; snprintf(nm, sizeof nm, "depth.%d.m%d.z%d", f, m, z); if (!want(nm)) continue;
        reset(); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_ALWAYS); glColor4f(1, 0, 0, 1); quad(0.0f, 0, 1);
        glDepthFunc(CF[f]); glDepthMask(m); float zz[3] = { -0.5f, 0.0f, 0.5f }; glColor4f(0, 1, 0, 1); quad(zz[z], 0, 1);
        glDepthFunc(GL_ALWAYS); glDepthMask(0); glColor4f(0, 0, 1, 0.5f); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glBegin(GL_TRIANGLES); glVertex3f(0, 0, 0); glVertex3f(1, 0, 0); glVertex3f(0, 1, 0); glEnd(); report(nm); }
    GLenum SO[] = { GL_KEEP, GL_ZERO, GL_REPLACE, GL_INCR, GL_DECR, GL_INVERT, GL_INCR_WRAP, GL_DECR_WRAP };
    for (int f = 0; f < 8; f++) for (int o = 0; o < 8; o++) for (int w = 0; w < 3; w++) { char nm[64]; snprintf(nm, sizeof nm, "stencil.%d.%d.w%d", f, o, w); if (!want(nm)) continue;
        reset(); glClearStencil(2); glClear(GL_STENCIL_BUFFER_BIT); glEnable(GL_STENCIL_TEST); glStencilFunc(CF[f], 2, w == 0 ? 0xff : (w == 1 ? 0x3 : 0xfe)); glStencilOp(w == 2 ? SO[o] : GL_KEEP, w == 2 ? GL_KEEP : SO[o], SO[o]);
        glEnable(GL_DEPTH_TEST); glColor4f(1, 0, 0, 1); quad(0.2f, 0, 1); glDisable(GL_DEPTH_TEST); glStencilFunc(GL_EQUAL, 3, 0xff); glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP); glColor4f(0, 1, 0, 1); quad(0, 0, 1);
        glStencilFunc(GL_EQUAL, 1, 0xff); glColor4f(0, 0, 1, 1); glBegin(GL_TRIANGLES); glVertex2f(0, 0); glVertex2f(1, 0); glVertex2f(0, 1); glEnd(); report(nm); }
    for (int f = 0; f < 8; f++) for (int r = 0; r < 3; r++) { char nm[64]; snprintf(nm, sizeof nm, "alpha.%d.r%d", f, r); if (!want(nm)) continue;
        reset(); glEnable(GL_ALPHA_TEST); float rf[3] = { 0.25f, 0.5f, 0.501f }; glAlphaFunc(CF[f], rf[r]); glBegin(GL_QUADS); for (int i = 0; i < 4; i++) { glColor4f(1, 1, 1, i * 0.34f); glVertex2f(i & 1, i >> 1); } glEnd(); report(nm); }
    for (int m = 0; m < 16; m++) { char nm[64]; snprintf(nm, sizeof nm, "cmask.%d", m); if (!want(nm)) continue; reset(); glColorMask(m & 1, m & 2, m & 4, m & 8); glColor4f(0.9f, 0.8f, 0.7f, 0.6f); quad(0, 0, 1); report(nm); }
    for (int s = 0; s < 4; s++) { char nm[64]; snprintf(nm, sizeof nm, "scissor.%d", s); if (!want(nm)) continue; reset(); glEnable(GL_SCISSOR_TEST); int sx[4] = { 4, 0, 10, 31 }, sw[4] = { 20, 32, 1, 1 }; glScissor(sx[s], sx[s] / 2, sw[s], sw[s] / 2 + 3); glColor4f(0.9f, 0.8f, 0.7f, 0.6f); quad(0, 0, 1); report(nm); glClear(GL_COLOR_BUFFER_BIT); report(nm); }
}
/* ---------- fog / clip planes / lighting ---------- */
static void fog_cases(void) {
    GLenum FM[] = { GL_LINEAR, GL_EXP, GL_EXP2 }; const char *FN[] = { "lin", "exp", "exp2" };
    for (int m = 0; m < 3; m++) for (int p = 0; p < 4; p++) for (int c = 0; c < 2; c++) { char nm[64]; snprintf(nm, sizeof nm, "fog.%s.p%d.c%d", FN[m], p, c); if (!want(nm)) continue;
        reset(); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glFrustum(-0.1, 0.1, -0.1, 0.1, 0.1, 10); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(0, 0, -1.0f);
        float fc[4] = { 0.9f, 0.4f, 0.1f, 0.5f }; glFogfv(GL_FOG_COLOR, fc); glFogi(GL_FOG_MODE, FM[m]); float dn[4] = { 0.2f, 0.5f, 1.0f, 0.05f }; glFogf(GL_FOG_DENSITY, dn[p]); glFogf(GL_FOG_START, p * 0.5f); glFogf(GL_FOG_END, 2.0f + p * 2.0f);
        glEnable(GL_FOG); glColor4f(0.2f, 0.7f, 0.9f, 1); if (c) glFogi(GL_FOG_COORD_SRC, GL_FOG_COORDINATE);
        glBegin(GL_QUADS); for (int i = 0; i < 4; i++) { if (c) glFogCoordf(0.3f + i * 0.6f); glVertex3f(-0.5f + (i & 1), -0.5f + (i >> 1) , -(i * 0.7f)); } glEnd(); report(nm); if (c) glFogi(GL_FOG_COORD_SRC, GL_FRAGMENT_DEPTH); }
    for (int k = 0; k < 16; k++) { char nm[64]; snprintf(nm, sizeof nm, "clip.%d", k); if (!want(nm)) continue; reset();
        double p0[4] = { 1, 0, 0, -0.3 }, p1[4] = { 0, -1, 0, 0.8 }, p2[4] = { 1, 1, 0, -0.6 }, p3[4] = { -1, 1, 0, 0.2 };
        if (k & 1) { glClipPlane(GL_CLIP_PLANE0, p0); glEnable(GL_CLIP_PLANE0); } if (k & 2) { glClipPlane(GL_CLIP_PLANE1, p1); glEnable(GL_CLIP_PLANE1); }
        if (k & 4) { glClipPlane(GL_CLIP_PLANE2, p2); glEnable(GL_CLIP_PLANE2); } if (k & 8) { glClipPlane(GL_CLIP_PLANE3, p3); glEnable(GL_CLIP_PLANE3); }
        glColor4f(0.9f, 0.6f, 0.3f, 1); quad(0, 0, 1); report(nm); }
    for (int k = 0; k < 12; k++) { char nm[64]; snprintf(nm, sizeof nm, "light.%d", k); if (!want(nm)) continue; reset();
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glFrustum(-0.5, 0.5, -0.5, 0.5, 1, 10); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(-0.5f, -0.5f, -2);
        glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glEnable(GL_NORMALIZE); float amb[4] = { 0.2f, 0.1f, 0.3f, 1 }, dif[4] = { 0.8f, 0.7f, 0.2f, 1 }, spc[4] = { 0.9f, 0.9f, 0.9f, 1 }, pos[4] = { 0.3f, 0.6f, 1.0f, (k & 1) ? 1.0f : 0.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, amb); glLightfv(GL_LIGHT0, GL_DIFFUSE, dif); glLightfv(GL_LIGHT0, GL_SPECULAR, spc); glLightfv(GL_LIGHT0, GL_POSITION, pos);
        if (k & 2) { float sd[3] = { 0.1f, 0.2f, -1 }; glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, sd); glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 40); glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 4); }
        if (k & 4) { glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f); glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.3f); glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.1f); }
        glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, (k & 8) ? 1 : 0); float ma[4] = { 0.3f, 0.2f, 0.4f, 1 }; glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ma);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb); glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, dif); glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spc); glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 20 + k);
        glShadeModel(GL_SMOOTH); glBegin(GL_QUADS); for (int i = 0; i < 4; i++) { glNormal3f((i & 1) * 0.3f, (i >> 1) * 0.4f, 1); glVertex3f(i & 1, i >> 1, 0); } glEnd(); report(nm); }
}
/* ---------- geometry submission: immediate, lists, arrays, VBO ---------- */
static float va[] = { 0.1f, 0.1f, 1, 0, 0, 1, 0.9f, 0.1f, 0, 1, 0, 1, 0.9f, 0.9f, 0, 0, 1, 1, 0.1f, 0.9f, 1, 1, 0, 1, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 1, 0.5f, 0.05f, 1, 1, 1, 1 };
static unsigned short idx[] = { 0, 1, 2, 0, 2, 3, 4, 1, 5, 4, 5, 0 };
static void geom_cases(void) {
    GLenum PM[] = { GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, GL_QUADS, GL_QUAD_STRIP, GL_POLYGON }; const char *PN[] = { "pts", "lines", "lstrip", "lloop", "tris", "tstrip", "tfan", "quads", "qstrip", "poly" };
    int cnt[] = { 6, 6, 6, 6, 6, 6, 6, 4, 6, 6 };
    for (int m = 0; m < 10; m++) for (int how = 0; how < 8; how++) { char nm[64]; snprintf(nm, sizeof nm, "geom.%s.h%d", PN[m], how); if (!want(nm)) continue;
        reset(); glPointSize(3); glLineWidth(2); glShadeModel(GL_SMOOTH); GLuint bo[2] = { 0, 0 }, dl = 0; int n = cnt[m];
        if (how == 0) { glBegin(PM[m]); for (int i = 0; i < n; i++) { glColor4fv(va + i * 6 + 2); glVertex2fv(va + i * 6); } glEnd(); }
        if (how == 1) { dl = glGenLists(1); glNewList(dl, GL_COMPILE); glBegin(PM[m]); for (int i = 0; i < n; i++) { glColor4fv(va + i * 6 + 2); glVertex2fv(va + i * 6); } glEnd(); glEndList(); glCallList(dl); glCallList(dl); }
        if (how == 2) { dl = glGenLists(2); glNewList(dl + 1, GL_COMPILE); glDrawArrays(PM[m], 0, n); glEndList(); glNewList(dl, GL_COMPILE_AND_EXECUTE); glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glVertexPointer(2, GL_FLOAT, 24, va); glColorPointer(4, GL_FLOAT, 24, va + 2); glCallList(dl + 1); glEndList(); }
        if (how >= 3 && how <= 5) { glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glVertexPointer(2, GL_FLOAT, 24, va); glColorPointer(4, GL_FLOAT, 24, va + 2);
            if (how == 3) glDrawArrays(PM[m], 0, n); if (how == 4) glDrawElements(PM[m], n, GL_UNSIGNED_SHORT, idx); if (how == 5) { glDrawArrays(PM[m], 0, n > 2 ? n - 2 : n); glDrawArrays(PM[m], 2, n > 2 ? n - 2 : n); } }
        if (how >= 6) { glGenBuffers(2, bo); glBindBuffer(GL_ARRAY_BUFFER, bo[0]); glBufferData(GL_ARRAY_BUFFER, sizeof va, how == 6 ? va : 0, GL_STATIC_DRAW); if (how == 7) glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof va, va);
            glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glVertexPointer(2, GL_FLOAT, 24, (void *)0); glColorPointer(4, GL_FLOAT, 24, (void *)8);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bo[1]); glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof idx, idx, GL_STATIC_DRAW); if (how == 6) glDrawArrays(PM[m], 0, n); else glDrawElements(PM[m], n, GL_UNSIGNED_SHORT, (void *)0); glBindBuffer(GL_ARRAY_BUFFER, 0); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }
        report(nm); glDisableClientState(GL_VERTEX_ARRAY); glDisableClientState(GL_COLOR_ARRAY); if (dl) glDeleteLists(dl, how == 2 ? 2 : 1); if (bo[0]) glDeleteBuffers(2, bo); }
    /* nested lists with state, lists with matrix/colour changes, list base */
    { const char *nm = "dlist.nested"; if (want(nm)) { reset(); GLuint l = glGenLists(3); glNewList(l, GL_COMPILE); glColor4f(0.2f, 0.9f, 0.4f, 1); glBegin(GL_TRIANGLES); glVertex2f(0, 0); glVertex2f(0.5f, 0); glVertex2f(0, 0.5f); glEnd(); glEndList();
        glNewList(l + 1, GL_COMPILE); glPushMatrix(); glTranslatef(0.5f, 0.5f, 0); glCallList(l); glPopMatrix(); glEndList(); glNewList(l + 2, GL_COMPILE); glCallList(l); glCallList(l + 1); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE); glColor4f(1, 1, 1, 0.5f); glEndList();
        glCallList(l + 2); quad(0, 0, 1); report(nm); glDeleteLists(l, 3); } }
    { const char *nm = "dlist.callists"; if (want(nm)) { reset(); GLuint l = glGenLists(4); for (int i = 0; i < 4; i++) { glNewList(l + i, GL_COMPILE); glColor4f(i * 0.3f, 1 - i * 0.2f, 0.5f, 1); glBegin(GL_QUADS); float x = i * 0.25f; glVertex2f(x, 0); glVertex2f(x + 0.2f, 0); glVertex2f(x + 0.2f, 1); glVertex2f(x, 1); glEnd(); glEndList(); }
        unsigned char ids[4] = { 0, 2, 1, 3 }; glListBase(l); glCallLists(4, GL_UNSIGNED_BYTE, ids); glListBase(0); report(nm); glDeleteLists(l, 4); } }
}
/* ---------- readback formats ---------- */
static void read_cases(void) {
    struct { const char *n; GLenum f, t; int bpp; } R[] = { { "RGBA_ub", GL_RGBA, GL_UNSIGNED_BYTE, 4 }, { "RGB_ub", GL_RGB, GL_UNSIGNED_BYTE, 3 }, { "BGRA_ub", GL_BGRA, GL_UNSIGNED_BYTE, 4 }, { "BGRA_8888r", GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, 4 }, { "ARGB_8888", GL_RGBA, GL_UNSIGNED_INT_8_8_8_8, 4 },
        { "RGB_565", GL_RGB, GL_UNSIGNED_SHORT_5_6_5, 2 }, { "RGBA_4444", GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, 2 }, { "RGBA_5551", GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, 2 }, { "LUM_ub", GL_LUMINANCE, GL_UNSIGNED_BYTE, 1 }, { "A_ub", GL_ALPHA, GL_UNSIGNED_BYTE, 1 }, { "R_ub", GL_RED, GL_UNSIGNED_BYTE, 1 }, { "G_ub", GL_GREEN, GL_UNSIGNED_BYTE, 1 }, { "B_ub", GL_BLUE, GL_UNSIGNED_BYTE, 1 },
        { "RGBA_us", GL_RGBA, GL_UNSIGNED_SHORT, 8 }, { "RGBA_f", GL_RGBA, GL_FLOAT, 16 }, { "RGB_f", GL_RGB, GL_FLOAT, 12 }, { "LUMA_ub", GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, 2 }, { "RGB_b", GL_RGB, GL_BYTE, 3 } };
    static unsigned char buf[W * H * 16 + 64];
    for (int i = 0; i < 18; i++) for (int sub = 0; sub < 3; sub++) { char nm[64]; snprintf(nm, sizeof nm, "read.%s.sub%d", R[i].n, sub); if (!want(nm)) continue;
        reset(); glBegin(GL_QUADS); for (int c = 0; c < 4; c++) { glColor4f((c & 1) * 0.9f + 0.05f, (c >> 1) * 0.8f + 0.1f, 0.3f + 0.2f * c, 0.25f + 0.2f * c); glVertex2f(c & 1, c >> 1); } glEnd();
        memset(buf, 0xA5, sizeof buf); int x0 = sub ? 3 : 0, y0 = sub ? 5 : 0, w = sub ? 17 : W, h = sub ? 9 : H; glPixelStorei(GL_PACK_ALIGNMENT, sub == 2 ? 4 : 1); if (sub == 2) glPixelStorei(GL_PACK_ROW_LENGTH, 23); glReadPixels(x0, y0, w, h, R[i].f, R[i].t, buf); glPixelStorei(GL_PACK_ROW_LENGTH, 0); glPixelStorei(GL_PACK_ALIGNMENT, 1);
        printf("%s %08x err=%x\n", nm, fnv(buf, sizeof buf), glGetError()); }
    { const char *nm = "read.depth"; if (want(nm)) { reset(); glEnable(GL_DEPTH_TEST); glBegin(GL_QUADS); for (int c = 0; c < 4; c++) { glColor3f(1, 1, 1); glVertex3f(c & 1, c >> 1, (c * 0.3f) - 0.4f); } glEnd(); static float d[W * H]; glReadPixels(0, 0, W, H, GL_DEPTH_COMPONENT, GL_FLOAT, d); printf("%s %08x err=%x\n", nm, fnv((unsigned char *)d, sizeof d), glGetError()); static unsigned short du[W * H]; glReadPixels(0, 0, W, H, GL_DEPTH_COMPONENT, GL_UNSIGNED_SHORT, du); printf("%s.us %08x\n", nm, fnv((unsigned char *)du, sizeof du)); } }
    { const char *nm = "read.stencil"; if (want(nm)) { reset(); glEnable(GL_STENCIL_TEST); glStencilFunc(GL_ALWAYS, 5, 0xff); glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE); glBegin(GL_TRIANGLES); glVertex2f(0, 0); glVertex2f(1, 0); glVertex2f(0, 1); glEnd(); static unsigned char s[W * H]; glReadPixels(0, 0, W, H, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, s); printf("%s %08x err=%x\n", nm, fnv(s, sizeof s), glGetError()); } }
    for (int m = 0; m < 4; m++) { char nm[64]; snprintf(nm, sizeof nm, "copypix.%d", m); if (!want(nm)) continue; reset(); glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(0, 0); glColor3f(0, 1, 0); glVertex2f(0.5f, 0); glColor3f(0, 0, 1); glVertex2f(0, 0.5f); glEnd();
        glPixelZoom(m == 1 ? 1.5f : 1, m == 2 ? -1 : 1); glWindowPos2i(10, m == 2 ? 30 : 8); glCopyPixels(0, 0, 16, 16, GL_COLOR); glPixelZoom(1, 1);
        if (m == 3) { glPixelTransferf(GL_RED_SCALE, 0.5f); glPixelTransferf(GL_GREEN_BIAS, 0.2f); glWindowPos2i(0, 16); glCopyPixels(0, 0, 16, 16, GL_COLOR); glPixelTransferf(GL_RED_SCALE, 1); glPixelTransferf(GL_GREEN_BIAS, 0); } report(nm); }
    for (int m = 0; m < 3; m++) { char nm[64]; snprintf(nm, sizeof nm, "drawpix.%d", m); if (!want(nm)) continue; reset(); static unsigned char t[8 * 8 * 4]; for (int i = 0; i < 256; i++) t[i] = i * 7 + m; glWindowPos2i(4, 4); glPixelZoom(m + 1.0f, m + 1.0f); glDrawPixels(8, 8, GL_RGBA, GL_UNSIGNED_BYTE, t); glPixelZoom(1, 1); report(nm); }
    for (int m = 0; m < 3; m++) { char nm[64]; snprintf(nm, sizeof nm, "texsub.%d", m); if (!want(nm)) continue; reset(); GLuint id; glGenTextures(1, &id); glBindTexture(GL_TEXTURE_2D, id); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, texdata);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        if (m == 0) { glTexSubImage2D(GL_TEXTURE_2D, 0, 2, 3, 4, 2, GL_RGBA, GL_UNSIGNED_BYTE, texdata + 40); } if (m == 1) { glBegin(GL_TRIANGLES); glColor3f(1, 0, 0); glVertex2f(0, 0); glVertex2f(1, 0); glVertex2f(0, 1); glEnd(); glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 1, 1, 0, 0, 6, 6); reset(); }
        if (m == 2) { glBegin(GL_TRIANGLES); glColor3f(0, 1, 0); glVertex2f(0, 0); glVertex2f(1, 0); glVertex2f(0, 1); glEnd(); glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 0, 0, 16, 16, 0); reset(); }
        glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); quad(0, 0, 1); report(nm); glDeleteTextures(1, &id); }
}
static long rss_kb(void) { char c[64]; snprintf(c, sizeof c, "ps -o rss= -p %d", (int)getpid()); FILE *f = popen(c, "r"); long v = 0; if (f) { if (fscanf(f, "%ld", &v) != 1) v = -1; pclose(f); } return v; }
static int open_ctx(CGLContextObj *cx, CGLPBufferObj *pb, CGLPixelFormatObj *pf, int pbs) {
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFAAlphaSize, 8, kCGLPFADepthSize, 16, kCGLPFAStencilSize, 8, 0 }; GLint np;
    if (CGLChoosePixelFormat(at, pf, &np) || !*pf || CGLCreateContext(*pf, 0, cx) || CGLSetCurrentContext(*cx)) return 1;
    if (CGLCreatePBuffer(pbs, pbs, GL_TEXTURE_2D, GL_RGBA, 0, pb) || CGLSetPBuffer(*cx, *pb, 0, 0, 0)) return 2; glViewport(0, 0, W, H); return 0; }
static void close_ctx(CGLContextObj cx, CGLPBufferObj pb, CGLPixelFormatObj pf) { glFinish(); CGLSetCurrentContext(0); CGLDestroyPBuffer(pb); CGLDestroyContext(cx); CGLDestroyPixelFormat(pf); }
int main(int argc, char **argv) {
    filt = argc > 1 && argv[1][0] ? argv[1] : 0; startat = getenv("FF_START") ? atoi(getenv("FF_START")) : 0; texfill(); setvbuf(stdout, 0, _IOLBF, 0);
    CGLPixelFormatObj pf; CGLContextObj cx; CGLPBufferObj pb; int rc;
    if (getenv("FF_LOOP_SEC")) { /* stability loop: churn contexts+pbuffers, rotate through slices of the matrix, check results stay identical */
        loopmode = 1; int secs = atoi(getenv("FF_LOOP_SEC")); int slice = getenv("FF_SLICE") ? atoi(getenv("FF_SLICE")) : 120; time_t t0 = time(0), tl = t0; int off = 0, it = 0, total = 0; int pbsz[3] = { 32, 64, 128 }; quiet = 1;
        fprintf(stderr, "stab start pid %d secs %d slice %d rss %ld\n", (int)getpid(), secs, slice, rss_kb());
        while (time(0) - t0 < secs) {
            if ((rc = open_ctx(&cx, &pb, &pf, pbsz[it % 3]))) { fprintf(stderr, "CTXFAIL %d it %d\n", rc, it); return 4; }
            cnt = 0; lastcnt = 0; startat = off + 1; endat = off + slice; tex_cases(); state_cases(); fog_cases(); geom_cases(); read_cases();
            if (cnt < off + 1) { total = cnt; off = 0; } else if (cnt <= off + slice) { total = cnt; off = 0; } else off += slice;
            close_ctx(cx, pb, pf); it++;
            if (time(0) - tl >= 30) { tl = time(0); fprintf(stderr, "stab %lds it %d cases %llu mism %d total %d rss_kb %ld\n", (long)(tl - t0), it, totcases, mism, total, rss_kb()); }
        }
        fprintf(stderr, "stab END it %d cases %llu mism %d rss_kb %ld\n", it, totcases, mism, rss_kb()); return mism ? 5 : 0; }
    if ((rc = open_ctx(&cx, &pb, &pf, 32))) { fprintf(stderr, "no context %d\n", rc); return 2 + rc; }
    glViewport(0, 0, W, H); printf("renderer %s | %s\n", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION));
    tex_cases(); state_cases(); fog_cases(); geom_cases(); read_cases(); printf("FFDONE\n"); return 0;
}
