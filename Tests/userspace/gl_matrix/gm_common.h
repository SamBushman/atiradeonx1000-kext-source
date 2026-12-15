/* gm_common.h - shared harness for the GL state matrix (Tests/userspace/gl_matrix, Dec 15 2026).
 * One tiny program per state x value. Each program: CGL pbuffer context (64x64, depth 24, stencil 8), deterministic scene,
 * then prints  GMRESULT <name> color=<fnv1a32 of glReadPixels RGBA 64x64> [depth=.. stencil=..] err=<glGetError bits> devs=<deviation ids expected to differ>
 * The program exit code is 0 when the context was created and the scene ran (a different HASH between stock and rebuilt is the signal, not rc).
 * Build: gcc -std=gnu99 -o NAME NAME.c -framework OpenGL   (no other dependency) */
#ifndef GM_COMMON_H
#define GM_COMMON_H
#define GL_GLEXT_PROTOTYPES 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#ifndef GL_SRGB8_EXT
#define GL_SRGB8_EXT 0x8C41
#endif
#ifndef GL_SRGB8_ALPHA8_EXT
#define GL_SRGB8_ALPHA8_EXT 0x8C43
#endif
#define GM_W 64
#define GM_H 64
static const char *gm_name = "?", *gm_devs = "none";
static unsigned gm_glerr = 0;
static int gm_glsl_ok = 1;
static int gm_want_depth = 0, gm_want_stencil = 0;
static void gm_die(const char *what) { printf("GMFAIL %s %s\n", gm_name, what); exit(3); }
static void gm_err(void) { GLenum e; int n = 0; while ((e = glGetError()) != GL_NO_ERROR && n++ < 16) gm_glerr |= 1u << (e & 15); }
static unsigned gm_fnv(const unsigned char *p, int n) { unsigned h = 2166136261u; int i; for (i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; } return h; }
static CGLContextObj gm_ctx;
static unsigned gm_aux = 0; static int gm_aux_used = 0;   /* gm_mix(): folds values that are not pixels (strings, error codes, limits) into the printed aux= hash */
static void gm_mix_bytes(const void *p, int n) { const unsigned char *q = (const unsigned char *)p; int i; if (!gm_aux_used) { gm_aux = 2166136261u; gm_aux_used = 1; } for (i = 0; i < n; i++) { gm_aux ^= q[i]; gm_aux *= 16777619u; } }
static void gm_mix_str(const char *s) { gm_mix_bytes(s ? s : "(null)", s ? (int)strlen(s) + 1 : 7); }
static void gm_mix_int(int v) { gm_mix_bytes(&v, sizeof v); }
static unsigned char gm_zero[64 * 64 * 4];   /* defined (zero) initial texture data: never pass NULL where the result is read back */
static void gm_init(const char *name, const char *devs) {
    CGLPixelFormatObj pf; GLint npix = 0; CGLPBufferObj pbuf = NULL; CGLError err;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, (CGLPixelFormatAttribute)32,
        kCGLPFADepthSize, (CGLPixelFormatAttribute)24, kCGLPFAStencilSize, (CGLPixelFormatAttribute)8,
#ifdef GM_WANT_ACCUM
        kCGLPFAAccumSize, (CGLPixelFormatAttribute)64,
#endif
        (CGLPixelFormatAttribute)0 };
    gm_name = name; gm_devs = devs; setvbuf(stdout, NULL, _IONBF, 0);
    err = CGLChoosePixelFormat(attrs, &pf, &npix); if (err || !npix) gm_die("ChoosePixelFormat");
    err = CGLCreateContext(pf, NULL, &gm_ctx); if (err) gm_die("CreateContext");
    CGLDestroyPixelFormat(pf);
    if (CGLCreatePBuffer(GM_W, GM_H, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf)) gm_die("CreatePBuffer");
    if (CGLSetCurrentContext(gm_ctx)) gm_die("SetCurrentContext");
    if (CGLSetPBuffer(gm_ctx, pbuf, 0, 0, 0)) gm_die("SetPBuffer");
    glViewport(0, 0, GM_W, GM_H);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND); glDisable(GL_LIGHTING); glDisable(GL_CULL_FACE);
    glClearColor(0.2f, 0.3f, 0.4f, 0.5f); glClearDepth(1.0); glClearStencil(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glGetError();
}
/* untextured quad in NDC with a z value and RGBA colour */
static void gm_quadz(float x0, float y0, float x1, float y1, float z, float r, float g, float b, float a) {
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS); glVertex3f(x0, y0, z); glVertex3f(x1, y0, z); glVertex3f(x1, y1, z); glVertex3f(x0, y1, z); glEnd();
}
static void gm_quad(float x0, float y0, float x1, float y1, float r, float g, float b, float a) { gm_quadz(x0, y0, x1, y1, 0.0f, r, g, b, a); }
/* textured quad, texcoords 0..s */
static void gm_texquad(float z, float s) {
    glColor4f(1, 1, 1, 1);
    glBegin(GL_QUADS); glTexCoord2f(0, 0); glVertex3f(-0.9f, -0.9f, z); glTexCoord2f(s, 0); glVertex3f(0.9f, -0.9f, z);
    glTexCoord2f(s, s); glVertex3f(0.9f, 0.9f, z); glTexCoord2f(0, s); glVertex3f(-0.9f, 0.9f, z); glEnd();
}
/* the standard two-overlap scene: a destination quad (left/lower) then a source quad (right/upper) overlapping it */
static void gm_dst(void) { gm_quadz(-0.9f, -0.9f, 0.3f, 0.3f, 0.0f, 0.8f, 0.4f, 0.2f, 0.6f); }
static void gm_src(float z) { gm_quadz(-0.3f, -0.3f, 0.9f, 0.9f, z, 0.3f, 0.6f, 0.9f, 0.5f); }
/* deterministic pattern texture w x h, RGBA8 source data */
static unsigned char *gm_pattern(int w, int h) {
    unsigned char *d = (unsigned char *)malloc(w * h * 4); int x, y;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) { unsigned char *q = d + 4 * (y * w + x);
        q[0] = (unsigned char)(x * 255 / (w > 1 ? w - 1 : 1)); q[1] = (unsigned char)(y * 255 / (h > 1 ? h - 1 : 1)); q[2] = (unsigned char)(((x ^ y) & 1) ? 200 : 40); q[3] = (unsigned char)(255 - (x + y) * 3 % 128); }
    return d;
}
static void gm_report(int want_depth, int want_stencil) {
    static unsigned char px[GM_W * GM_H * 4]; static float dp[GM_W * GM_H]; static unsigned char st[GM_W * GM_H];
    char extra[96]; unsigned c; extra[0] = 0;
    glFinish(); gm_err();
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    memset(px, 0x5a, sizeof px); glReadPixels(0, 0, GM_W, GM_H, GL_RGBA, GL_UNSIGNED_BYTE, px); c = gm_fnv(px, sizeof px);
    if (want_depth) { glReadPixels(0, 0, GM_W, GM_H, GL_DEPTH_COMPONENT, GL_FLOAT, dp); sprintf(extra + strlen(extra), " depth=%08x", gm_fnv((unsigned char *)dp, sizeof dp)); }
    if (want_stencil) { glReadPixels(0, 0, GM_W, GM_H, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, st); sprintf(extra + strlen(extra), " stencil=%08x", gm_fnv(st, sizeof st)); }
    if (gm_aux_used) sprintf(extra + strlen(extra), " aux=%08x", gm_aux);
    gm_err();
    printf("GMRESULT %s color=%08x%s err=%04x glsl=%d devs=%s\n", gm_name, c, extra, gm_glerr, gm_glsl_ok, gm_devs);
}
/* GLSL helper: compile+link vs/fs (either may be NULL = fixed function); on failure the result line says compile=0 / link=0 and the scene draws with the fixed pipeline */
static GLuint gm_prog(const char *vs, const char *fs) {
    GLuint p = glCreateProgram(); GLint st = 0; GLuint s; const char *src;
    gm_glsl_ok = 1;
    if (vs) { s = glCreateShader(GL_VERTEX_SHADER); src = vs; glShaderSource(s, 1, &src, NULL); glCompileShader(s); glGetShaderiv(s, GL_COMPILE_STATUS, &st); if (!st) gm_glsl_ok = 0; glAttachShader(p, s); }
    if (fs) { s = glCreateShader(GL_FRAGMENT_SHADER); src = fs; glShaderSource(s, 1, &src, NULL); glCompileShader(s); glGetShaderiv(s, GL_COMPILE_STATUS, &st); if (!st) gm_glsl_ok = 0; glAttachShader(p, s); }
    glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &st); if (!st) gm_glsl_ok = 0;
    if (gm_glsl_ok) glUseProgram(p);
    return p;
}
static void gm_glsl_fullquad(void) {
    glBegin(GL_QUADS); glColor4f(0.9f,0.3f,0.2f,1.0f); glTexCoord2f(0,0); glVertex2f(-0.9f,-0.9f); glColor4f(0.2f,0.9f,0.3f,1.0f); glTexCoord2f(1,0); glVertex2f(0.9f,-0.9f);
    glColor4f(0.2f,0.3f,0.9f,1.0f); glTexCoord2f(1,1); glVertex2f(0.9f,0.9f); glColor4f(0.9f,0.9f,0.2f,1.0f); glTexCoord2f(0,1); glVertex2f(-0.9f,0.9f); glEnd();
}
#define GM_BEGIN(name, devs) int main(void) { gm_init(name, devs);
#define GM_END(d, s) gm_report(d, s); return 0; }
#endif
