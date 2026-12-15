/* tool_decode_mrt.c - decodes the pixel values per colour attachment for the two MRT matrix programs (gm_glsl_mrt_fragdata scene, gm_misc_fbo_mrt_four scene)
 * and compares them with what the SPEC says. Prints one line per attachment and sample point and  RESULT: PASS|FAIL. Not part of the hashed matrix (gm_decode_*).
 *  scene A (fragdata): clear all 4 attachments grey 0.5, draw a 0.9-scaled quad with a shader writing gl_FragData[0..3] = red, green, blue, yellow
 *       expected: centre of attachment i = red/green/blue/yellow; edge texel (outside the quad) = grey 128,128,128
 *  scene B (clear):    glClear on 4 attachments with clear colour (0.3,0.6,0.9): expected: every pixel of every attachment = 77,153,230,255
 * sampling: attachment i is bound as a texture and drawn into the window; pixel (32,32) = attachment centre, (4,4) = attachment edge texel. */
#include "gm_common.h"
static GLuint fb, tex[4];
static const GLenum bufs[4] = {GL_COLOR_ATTACHMENT0_EXT, GL_COLOR_ATTACHMENT1_EXT, GL_COLOR_ATTACHMENT2_EXT, GL_COLOR_ATTACHMENT3_EXT};
static int bad = 0, total = 0;
static void setup(void) {
    int i; glGenFramebuffersEXT(1, &fb); glGenTextures(4, tex); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fb);
    for (i = 0; i < 4; i++) { glBindTexture(GL_TEXTURE_2D, tex[i]); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 16, 16, 0, GL_RGBA, GL_UNSIGNED_BYTE, gm_zero); glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, bufs[i], GL_TEXTURE_2D, tex[i], 0); }
    printf("  framebuffer status 0x%x\n", (unsigned)glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT));
    glDrawBuffers(4, bufs); glViewport(0, 0, 16, 16);
}
static void sample(const char *scene, int ex[4][3][4]) {
    int i, k; static const int px[2][2] = {{32, 32}, {4, 4}}; static const char *pn[2] = {"centre", "edge"};
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glViewport(0, 0, 64, 64); glDisable(GL_SCISSOR_TEST); glUseProgram(0);
    for (i = 0; i < 4; i++) {
        glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex[i]); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); gm_texquad(0.0f, 1.0f); glFinish();
        for (k = 0; k < 2; k++) { unsigned char p[4]; int ok; glReadPixels(px[k][0], px[k][1], 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p);
            ok = abs(p[0]-ex[i][k][0]) <= 2 && abs(p[1]-ex[i][k][1]) <= 2 && abs(p[2]-ex[i][k][2]) <= 2 && abs(p[3]-ex[i][k][3]) <= 2; total++; if (!ok) bad++;
            printf("  %s attachment %d %-6s got %3u,%3u,%3u,%3u expect %3d,%3d,%3d,%3d %s\n", scene, i, pn[k], p[0], p[1], p[2], p[3], ex[i][k][0], ex[i][k][1], ex[i][k][2], ex[i][k][3], ok ? "OK" : "WRONG"); }
    }
}
int main(void) {
    gm_init("tool_decode_mrt", "#8 MRT");
    printf("GL_VERSION %s\n", (const char *)glGetString(GL_VERSION));
    /* scene A */
    { int ex[4][3][4] = {{{255,0,0,255},{128,128,128,255}}, {{0,255,0,255},{128,128,128,255}}, {{0,0,255,255},{128,128,128,255}}, {{255,255,0,255},{128,128,128,255}}};
      const char *vs = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }";
      const char *fs = "#extension GL_ARB_draw_buffers : enable\nvoid main(){ gl_FragData[0]=vec4(1,0,0,1); gl_FragData[1]=vec4(0,1,0,1); gl_FragData[2]=vec4(0,0,1,1); gl_FragData[3]=vec4(1,1,0,1); }";
      setup(); glClearColor(0.5f, 0.5f, 0.5f, 1); glClear(GL_COLOR_BUFFER_BIT);
      if (getenv("GM_FINISH")) glFinish(); if (getenv("GM_CLEAR2")) { glClear(GL_COLOR_BUFFER_BIT); } if (getenv("GM_REDRAWBUF")) { glDrawBuffers(4, bufs); glClear(GL_COLOR_BUFFER_BIT); }
      if (getenv("GM_NOSHADER")) { glClearColor(0.25f,0.25f,0.25f,1); glClear(GL_COLOR_BUFFER_BIT); glFinish(); sample("noshader", ex); return 0; }
      gm_prog(vs, fs); printf("scene A shader ok=%d\n", gm_glsl_ok); gm_glsl_fullquad(); glUseProgram(0);
      sample("fragdata", ex); }
    /* scene B in fresh attachments */
    { int ex[4][3][4]; int i; for (i = 0; i < 4; i++) { ex[i][0][0] = 77; ex[i][0][1] = 153; ex[i][0][2] = 230; ex[i][0][3] = 255; ex[i][1][0] = 77; ex[i][1][1] = 153; ex[i][1][2] = 230; ex[i][1][3] = 255; }
      glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fb); glDrawBuffers(4, bufs); glViewport(0, 0, 16, 16); glClearColor(0.3f, 0.6f, 0.9f, 1); glClear(GL_COLOR_BUFFER_BIT);
      sample("clear4", ex); }
    printf("RESULT: %s (%d wrong of %d)\n", bad ? "FAIL" : "PASS", bad, total);
    return bad ? 1 : 0;
}
