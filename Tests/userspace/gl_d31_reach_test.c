/* gl_d31_reach_test.c - does a GLSL shader reach getOperandAsSourceVar's ">4 component constant" path (D31, #307) or getConstantAsSourceVar (D30, #306)?
 * Compiles candidate fragment shaders and prints compile status + the info-log lines. The #307 path logs
 *   "getOperandAsSourceVar: constant array larger than 4 components is not handled currently (Internal Error)".
 * A candidate that prints that line on the STOCK userspace has executed the stock's overrunning copy (the fix is on that path). Fork G, Dec 15.
 * Build: gcc -std=gnu99 -O1 -w -o gl_d31_reach_test gl_d31_reach_test.c -framework OpenGL     Run: gl_d31_reach_test [N]  (CGL pbuffer, no GUI; N = only candidate N) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
typedef char GLch;
static const char *C[][2] = {
 {"const-mat4-mul-fragcoord", "const mat4 E = mat4(1.0); void main(){ gl_FragColor = E * gl_FragCoord; }"},
 {"const-mat4-var", "const mat4 E = mat4(2.0); void main(){ mat4 m = E; gl_FragColor = m[0]; }"},
 {"const-mat3-mul", "const mat3 E = mat3(1.0); void main(){ gl_FragColor = vec4(E * gl_FragCoord.xyz, 1.0); }"},
 {"const-mat4-to-func", "const mat4 E = mat4(1.0); vec4 f(mat4 m, vec4 v){ return m * v; } void main(){ gl_FragColor = f(E, gl_FragCoord); }"},
 {"const-mat4-vec4-vec4", "const mat4 E = mat4(vec4(1.0), vec4(0.5), vec4(0.25), vec4(0.125)); void main(){ gl_FragColor = E * gl_FragCoord; }"},
 {"const-array-index-dyn", "const float a[6] = float[6](0.1,0.2,0.3,0.4,0.5,0.6); void main(){ gl_FragColor = vec4(a[int(gl_FragCoord.x)]); }"},
 {"const-array-ctor-120", "void main(){ const float a[3] = float[3](0.1,0.2,0.3); gl_FragColor = vec4(a[int(gl_FragCoord.x) & 1]); }"},
 {"const-vec4-array", "const vec4 a[2] = vec4[2](vec4(1.0), vec4(0.5)); void main(){ gl_FragColor = a[int(gl_FragCoord.x) & 1]; }"},
 {"const-mat4-passed-ret", "const mat4 E = mat4(1.0); mat4 g(){ return E; } void main(){ gl_FragColor = g() * gl_FragCoord; }"},
 {"const-mat2-mul", "const mat2 E = mat2(1.0); void main(){ gl_FragColor = vec4(E * gl_FragCoord.xy, 0.0, 1.0); }"},
};
int main(int argc, char **argv) {
    int only = argc > 1 ? atoi(argv[1]) : -1;   /* run only candidate N (a stock crash then costs one candidate, not the list) */
    CGLPixelFormatObj pf; GLint npix = 0; CGLContextObj ctx = NULL; CGLPBufferObj pbuf = NULL;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx)) { fprintf(stderr, "FAIL ctx\n"); return 1; }
    if (CGLCreatePBuffer(64, 64, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pbuf) || CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pbuf, 0, 0, 0)) { fprintf(stderr, "FAIL pbuffer\n"); return 1; }
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("GL_VERSION %s | GLSL %s\n", glGetString(GL_VERSION), glGetString(0x8B8C));
    int reach = 0;
    for (unsigned i = 0; i < sizeof C / sizeof *C; i++) {
        if (only >= 0 && (int)i != only) continue;
        GLuint s = glCreateShader(GL_FRAGMENT_SHADER); GLint st = 0, len = 0; char log[4096]; log[0] = 0;
        glShaderSource(s, 1, (const GLch **)&C[i][1], NULL); glCompileShader(s); glGetShaderiv(s, GL_COMPILE_STATUS, &st);
        glGetShaderInfoLog(s, sizeof log - 1, &len, log);
        int hit = strstr(log, "larger than 4 components") != NULL; reach += hit;
        { char *nl = strchr(log, '\n'); if (nl) *nl = 0; }
        printf("RESULT %s: compile=%s reach307=%s log='%.110s'\n", C[i][0], st ? "OK" : "FAILED", hit ? "YES" : "no", log);
    }
    printf("REACH307 candidates=%u hit=%d\n", (unsigned)(sizeof C / sizeof *C), reach);
    return 0;
}
