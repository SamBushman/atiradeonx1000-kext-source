/* clipvarray_hash_test.c - dynamic equivalence probe for GLEngine _gleExecuteClippedVertexArray (and the clipping
 * path of vertex-array draws): every primitive type is drawn from client vertex arrays with geometry that crosses
 * the view volume, with several clip/state variants, three submission methods, and the full 64x64 framebuffer is
 * hashed (FNV-1a). Run the SAME binary against the stock and the rebuilt GLEngine; the output lines must be identical.
 * Line format: "<prim> <variant> <method> hash=<8 hex> lit=<non-background pixels>"; the first line is the strict
 * summary. The program only reports, it does not judge: compare the two outputs with diff. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

#ifndef kCGLRendererGenericID
#define kCGLRendererGenericID 0x00020200   /* Tiger headers lack it: Apple Software Renderer */
#endif
#define W 64
#define H 64

typedef struct { const char *name; GLenum mode; int n; float v[16][2]; int isLine; int isPoly; } Shape;
static const Shape shapes[] = {
 {"TRIANGLES", GL_TRIANGLES, 6, {{-1.5f,-0.5f},{0.5f,-1.5f},{0.6f,0.7f},{-0.2f,0.2f},{1.8f,0.4f},{0.3f,1.9f}}, 0, 1},
 {"TRI_STRIP", GL_TRIANGLE_STRIP, 6, {{-1.4f,-0.9f},{-1.2f,0.8f},{-0.2f,-1.3f},{0.1f,1.4f},{0.9f,-0.8f},{1.6f,0.9f}}, 0, 1},
 {"TRI_FAN", GL_TRIANGLE_FAN, 7, {{0.0f,0.0f},{1.6f,0.0f},{0.9f,1.5f},{-1.3f,1.2f},{-1.6f,-0.4f},{0.2f,-1.7f},{1.5f,-1.1f}}, 0, 1},
 {"QUADS", GL_QUADS, 8, {{-1.5f,-1.2f},{0.4f,-1.2f},{0.4f,0.3f},{-1.5f,0.3f},{-0.3f,-0.2f},{1.7f,-0.2f},{1.7f,1.6f},{-0.3f,1.6f}}, 0, 1},
 {"QUAD_STRIP", GL_QUAD_STRIP, 6, {{-1.3f,-1.4f},{-1.1f,0.2f},{0.0f,-1.2f},{0.3f,1.5f},{1.4f,-0.9f},{1.7f,0.6f}}, 0, 1},
 {"POLYGON", GL_POLYGON, 5, {{0.0f,1.6f},{1.5f,0.4f},{0.9f,-1.4f},{-0.9f,-1.4f},{-1.5f,0.4f}}, 0, 1},
 {"LINES", GL_LINES, 6, {{-1.6f,-0.7f},{1.4f,0.9f},{-0.4f,-1.8f},{0.5f,1.7f},{-1.3f,0.6f},{1.9f,-0.3f}}, 1, 0},
 {"LINE_STRIP", GL_LINE_STRIP, 5, {{-1.5f,-1.2f},{-0.3f,1.5f},{0.6f,-1.4f},{1.2f,0.9f},{1.7f,-0.8f}}, 1, 0},
 {"LINE_LOOP", GL_LINE_LOOP, 5, {{-1.4f,0.0f},{0.0f,1.5f},{1.4f,0.1f},{0.7f,-1.6f},{-0.8f,-1.2f}}, 1, 0},
};
#define NSHAPE ((int)(sizeof shapes / sizeof shapes[0]))
enum { V_PLAIN, V_PLANE0, V_PLANE01, V_LIT, V_ZCLIP, V_FLAT, V_LINEMODE, NVAR };
static const char *vname[NVAR] = {"plain", "plane0", "plane01", "lit", "zclip", "flat", "linemode"};
enum { M_ARRAYS, M_ELEMENTS, M_LOCKED, NMETH };
enum { R_RENDER, R_FEEDBACK, R_SELECT, NRMODE };   /* GL_FEEDBACK / GL_SELECT clear GLEngine's TCL flag (ctx+0x7580), so vertex-array draws take the software path (_gleExecuteVertexArray -> _gleExecuteClippedVertexArray) */
static const char *rname[NRMODE] = {"render", "feedback", "select"};
static GLfloat fbuf[16384]; static GLuint sbuf[4096];
static const char *mname[NMETH] = {"DrawArrays", "DrawElements", "LockedArrays"};

static unsigned fnv(const unsigned char *p, int n) { unsigned h = 2166136261u; while (n--) { h ^= *p++; h *= 16777619u; } return h; }

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    /* `sw` argument: run on the generic (software) renderer. The hardware path sets ctx+0x7580 (TCL flag, renderer-info byte +0x79) to 1 in render mode, so vertex-array draws go
     * through _gleExecuteTCLVertexArray; a renderer without hardware TCL leaves it 0 and _gleExecuteVertexArray -> _gleExecuteClippedVertexArray runs in GL_RENDER mode too. */
    int sw = argc > 1 && !strcmp(argv[1], "sw");
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, kCGLPFADepthSize, 16, (CGLPixelFormatAttribute)0 };
    CGLPixelFormatAttribute attrsSw[] = { kCGLPFAOffScreen, kCGLPFARendererID, (CGLPixelFormatAttribute)kCGLRendererGenericID, kCGLPFAColorSize, 32, kCGLPFADepthSize, 16, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(sw ? attrsSw : attrs, &pf, &npix) || !npix) { fprintf(stderr, "FAIL ChoosePixelFormat\n"); return 1; }
    CGLContextObj ctx = NULL;
    if (CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL CreateContext\n"); return 1; }
    CGLDestroyPixelFormat(pf);
    CGLPBufferObj pbuf = NULL; static unsigned char offscreen[W*H*4];
    if (sw) {   /* the generic renderer has no pbuffers: render to an offscreen drawable */
        if (CGLSetCurrentContext(ctx)) { fprintf(stderr, "FAIL SetCurrentContext\n"); return 1; }
        if (CGLSetOffScreen(ctx, W, H, W*4, offscreen)) { fprintf(stderr, "FAIL SetOffScreen\n"); return 1; }
    } else {
    if (CGLCreatePBuffer(W, H, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf)) { fprintf(stderr, "FAIL CreatePBuffer\n"); return 1; }
    if (CGLSetCurrentContext(ctx)) { fprintf(stderr, "FAIL SetCurrentContext\n"); return 1; }
    if (CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL SetPBuffer\n"); return 1; }
    }

    static unsigned char px[W*H*4];
    int total = 0;
    unsigned all = 2166136261u;
    for (int s = 0; s < NSHAPE; s++) for (int var = 0; var < NVAR; var++) {
        if (var == V_LINEMODE && !shapes[s].isPoly) continue;
        for (int rm = 0; rm < NRMODE; rm++) for (int m = 0; m < NMETH; m++) {
            const Shape *sh = &shapes[s];
            float vert[16][3]; unsigned char col[16][4]; float nrm[16][3]; unsigned short idx[16];
            for (int i = 0; i < sh->n; i++) {
                vert[i][0] = sh->v[i][0]; vert[i][1] = sh->v[i][1];
                vert[i][2] = (var == V_ZCLIP) ? (float)((i % 3) - 1) * 0.9f + 0.35f : 0.0f;
                col[i][0] = (unsigned char)((i * 53 + 40) & 255); col[i][1] = (unsigned char)((i * 97 + 90) & 255);
                col[i][2] = (unsigned char)((i * 151 + 140) & 255); col[i][3] = 255;
                nrm[i][0] = 0.3f * (float)((i % 3) - 1); nrm[i][1] = 0.4f; nrm[i][2] = 0.866f;
                idx[i] = (unsigned short)i;
            }
            glViewport(0, 0, W, H);
            glMatrixMode(GL_PROJECTION); glLoadIdentity();
            glMatrixMode(GL_MODELVIEW); glLoadIdentity();
            glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glDisable(GL_LIGHTING); glDisable(GL_LIGHT0); glDisable(GL_CLIP_PLANE0); glDisable(GL_CLIP_PLANE1);
            glShadeModel(GL_SMOOTH); glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); glLineWidth(1.0f);
            glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            if (var == V_PLANE0 || var == V_PLANE01) { GLdouble p[4] = {1.0, 0.3, 0.0, 0.45}; glClipPlane(GL_CLIP_PLANE0, p); glEnable(GL_CLIP_PLANE0); }
            if (var == V_PLANE01) { GLdouble p[4] = {-0.2, 1.0, 0.0, 0.55}; glClipPlane(GL_CLIP_PLANE1, p); glEnable(GL_CLIP_PLANE1); }
            if (var == V_LIT) { GLfloat pos[4] = {0.3f, 0.5f, 1.0f, 0.0f}; glLightfv(GL_LIGHT0, GL_POSITION, pos); glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glEnable(GL_COLOR_MATERIAL); }
            if (var == V_FLAT) glShadeModel(GL_FLAT);
            if (var == V_LINEMODE) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, vert);
            glEnableClientState(GL_COLOR_ARRAY); glColorPointer(4, GL_UNSIGNED_BYTE, 0, col);
            if (var == V_LIT) { glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT, 0, nrm); } else glDisableClientState(GL_NORMAL_ARRAY);
            if (rm == R_FEEDBACK) { memset(fbuf, 0, sizeof fbuf); glFeedbackBuffer(16384, GL_4D_COLOR_TEXTURE, fbuf); glRenderMode(GL_FEEDBACK); }
            if (rm == R_SELECT) { memset(sbuf, 0, sizeof sbuf); glSelectBuffer(4096, sbuf); glRenderMode(GL_SELECT); glInitNames(); glPushName(7); }
            if (m == M_LOCKED) glLockArraysEXT(0, sh->n);
            if (m == M_ELEMENTS) glDrawElements(sh->mode, sh->n, GL_UNSIGNED_SHORT, idx);
            else glDrawArrays(sh->mode, 0, sh->n);
            if (m == M_LOCKED) glUnlockArraysEXT();
            int lit = 0; unsigned h;
            if (rm == R_RENDER) {
                glFinish();
                glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, px);
                for (int i = 0; i < W*H; i++) if (px[i*4] | px[i*4+1] | px[i*4+2]) lit++;
                h = fnv(px, W*H*4);
            } else if (rm == R_FEEDBACK) {
                int nw = glRenderMode(GL_RENDER); lit = nw; if (nw < 0) nw = 0; if (nw > 16384) nw = 16384;
                h = fnv((const unsigned char *)fbuf, nw * 4) ^ (unsigned)lit;
                if (getenv("CLIPDUMP") && !strcmp(sh->name, getenv("CLIPDUMP")) && var == V_PLANE0 && m == M_ARRAYS) {   /* optional: dump the feedback buffer of one scenario */
                    printf("DUMP %s plane0 words=%d\n", sh->name, nw);
                    for (int i = 0; i < nw; i++) printf("%s%g%s", (i % 13 == 0) ? "  " : "", fbuf[i], (i % 13 == 12) ? "\n" : " ");
                    printf("\n");
                }
            } else {
                int hits = glRenderMode(GL_RENDER); lit = hits; int nw = hits > 0 ? hits * 4 : 0; if (nw > 4096) nw = 4096;
                h = fnv((const unsigned char *)sbuf, nw * 4) ^ (unsigned)hits;
            }
            all ^= h; all *= 16777619u;
            printf("%s %s %s %s hash=%08x lit=%d\n", sh->name, vname[var], mname[m], rname[rm], h, lit);
            total++;
        }
    }
    GLenum ge = glGetError();
    printf("SUMMARY scenarios=%d combined=%08x glGetError=0x%x\n", total, all, ge);
    return 0;
}
