/* tool_decode_fbo1.c - characterises "glClear / fixed-function draw into a freshly attached FBO colour texture": single attachment, 32x32.
 * For each of 4 modes, renders into the attachment then samples it onto the window and prints pixels at the attachment centre and edge.
 *  mode 0: glClear(0.1,0.8,0.3)   mode 1: full FF quad (-1.5..1.5) colour (0.1,0.8,0.3)   mode 2: glClear then FF quad inner (+-0.5, red)   mode 3: shader full quad
 * Expectation by spec: mode 0/1 every pixel 26,204,77; mode 2 edge 26,204,77 centre red; mode 3 every pixel shader colour (51,102,204).
 * Texture storage is first uploaded with defined zero data. Run twice in a row: the second run shows whether the first run's data (stale) leaks into the first.  Usage: tool_decode_fbo1 [mode...] */
#include "gm_common.h"
int main(int argc, char **argv) {
    int m, a, bad = 0, total = 0; static const char *vs = "void main(){ gl_Position = ftransform(); }", *fs = "void main(){ gl_FragColor=vec4(0.2,0.4,0.8,1.0); }";
    gm_init("tool_decode_fbo1", "none");
    for (a = 1; a < argc || a == 1; a++) {
        GLuint fb, t; unsigned char p[2][4]; int ex[2][3]; m = argc > 1 ? atoi(argv[a]) : 0;
        glGenFramebuffersEXT(1, &fb); glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, gm_zero);
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fb); glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_TEXTURE_2D, t, 0); glViewport(0, 0, 32, 32);
        glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST); glDisable(GL_SCISSOR_TEST); glUseProgram(0);
        if (m == 0) { glClearColor(0.1f, 0.8f, 0.3f, 1); glClear(GL_COLOR_BUFFER_BIT); ex[0][0]=26; ex[0][1]=204; ex[0][2]=77; ex[1][0]=26; ex[1][1]=204; ex[1][2]=77; }
        if (m == 1) { gm_quadz(-1.5f,-1.5f,1.5f,1.5f,0.0f,0.1f,0.8f,0.3f,1.0f); ex[0][0]=26; ex[0][1]=204; ex[0][2]=77; ex[1][0]=26; ex[1][1]=204; ex[1][2]=77; }
        if (m == 2) { glClearColor(0.1f, 0.8f, 0.3f, 1); glClear(GL_COLOR_BUFFER_BIT); gm_quadz(-0.5f,-0.5f,0.5f,0.5f,0.0f,1,0,0,1); ex[0][0]=255; ex[0][1]=0; ex[0][2]=0; ex[1][0]=26; ex[1][1]=204; ex[1][2]=77; }
        if (m == 3) { gm_prog(vs, fs); gm_quadz(-1.5f,-1.5f,1.5f,1.5f,0.0f,1,1,1,1); glUseProgram(0); ex[0][0]=51; ex[0][1]=102; ex[0][2]=204; ex[1][0]=51; ex[1][1]=102; ex[1][2]=204; }
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glViewport(0, 0, 64, 64); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT);
        glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); gm_texquad(0.0f, 1.0f); glFinish();
        glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p[0]); glReadPixels(4, 4, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p[1]);
        { int k, ok; for (k = 0; k < 2; k++) { ok = abs(p[k][0]-ex[k][0])<=2 && abs(p[k][1]-ex[k][1])<=2 && abs(p[k][2]-ex[k][2])<=2; total++; if (!ok) bad++;
            printf("  mode %d %-6s got %3u,%3u,%3u,%3u expect %3d,%3d,%3d %s\n", m, k ? "edge" : "centre", p[k][0], p[k][1], p[k][2], p[k][3], ex[k][0], ex[k][1], ex[k][2], ok ? "OK" : "WRONG"); } }
        glDeleteFramebuffersEXT(1, &fb); glDeleteTextures(1, &t); if (argc <= 1) break;
    }
    printf("RESULT: %s (%d wrong of %d)\n", bad ? "FAIL" : "PASS", bad, total);
    return bad ? 1 : 0;
}
