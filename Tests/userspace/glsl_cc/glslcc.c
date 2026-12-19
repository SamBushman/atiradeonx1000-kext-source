/* glslcc.c (fork G, Dec 19): whole-stack GLSL compile comparison harness. For each corpus file (.frag/.vert) given on the command line (or listed in a file with -l):
   glCreateShaderObjectARB / glShaderSourceARB / glCompileShaderARB / glGetInfoLogARB, then glLinkProgramARB against a trivial partner shader, glGetInfoLogARB, active uniforms/attributes (name,size,type,location).
   Output = one deterministic text block per file (no addresses, no timing) so two runs (stock / rebuilt driver, or two glprog images via DYLD_LIBRARY_PATH) can be diffed.
   Uses the ARB_shader_objects entry points (present in Tiger GL 1.5 and in the GL 2.1 backport). Needs a CGL context (GUI session: run via `open -a Terminal x.command` or an ssh session that can reach WindowServer). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
static char *slurp(const char *p) { FILE *f = fopen(p, "rb"); if (!f) return 0; fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); char *b = malloc(n + 1); fread(b, 1, n, f); b[n] = 0; fclose(f); return b; }
static void log_of(GLhandleARB o, char *buf, int n) { GLsizei l = 0; buf[0] = 0; glGetInfoLogARB(o, n - 1, &l, buf); buf[l < n ? l : n - 1] = 0; }
static void emit_log(const char *tag, const char *lg) { printf("%s-log-len %d\n", tag, (int)strlen(lg)); for (const char *p = lg; *p;) { const char *e = strchr(p, '\n'); int n = e ? (int)(e - p) : (int)strlen(p); printf("%s| %.*s\n", tag, n, p); if (!e) break; p = e + 1; } }
int main(int argc, char **argv) {
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFADepthSize, 16, 0 };
    CGLPixelFormatObj pf; GLint np; CGLContextObj cx;
    if (CGLChoosePixelFormat(at, &pf, &np) || !pf) { fprintf(stderr, "no pixel format\n"); return 2; }
    if (CGLCreateContext(pf, 0, &cx) || CGLSetCurrentContext(cx)) { fprintf(stderr, "no context\n"); return 2; }
    printf("GL_VENDOR %s\nGL_RENDERER %s\nGL_VERSION %s\nGLSL_VERSION %s\n", glGetString(GL_VENDOR), glGetString(GL_RENDERER), glGetString(GL_VERSION), glGetString(0x8B8C));
    const char *vtriv = "void main(){gl_Position=ftransform();}\n", *ftriv = "void main(){gl_FragColor=vec4(1.0);}\n";
    static char lg[65536];
    for (int a = 1; a < argc; a++) {
        const char *path = argv[a]; const char *base = strrchr(path, '/'); base = base ? base + 1 : path;
        int isv = strstr(base, ".vert") != 0; char *src = slurp(path); if (!src) { printf("== %s\nunreadable\n", base); continue; }
        printf("== %s %s\n", base, isv ? "vertex" : "fragment");
        GLhandleARB s = glCreateShaderObjectARB(isv ? GL_VERTEX_SHADER_ARB : GL_FRAGMENT_SHADER_ARB);
        const char *sp = src; glShaderSourceARB(s, 1, &sp, 0); glCompileShaderARB(s);
        GLint ok = 0; glGetObjectParameterivARB(s, GL_OBJECT_COMPILE_STATUS_ARB, &ok); log_of(s, lg, sizeof lg);
        printf("compile %s\n", ok ? "OK" : "ERROR"); emit_log("c", lg);
        GLint ll = 0; glGetObjectParameterivARB(s, GL_OBJECT_INFO_LOG_LENGTH_ARB, &ll); printf("c-log-length-param %d\n", ll);
        if (ok) {
            GLhandleARB p = glCreateProgramObjectARB(), o = glCreateShaderObjectARB(isv ? GL_FRAGMENT_SHADER_ARB : GL_VERTEX_SHADER_ARB);
            const char *op = isv ? ftriv : vtriv; glShaderSourceARB(o, 1, &op, 0); glCompileShaderARB(o);
            glAttachObjectARB(p, s); glAttachObjectARB(p, o); glLinkProgramARB(p);
            GLint lk = 0; glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &lk); log_of(p, lg, sizeof lg);
            printf("link %s\n", lk ? "OK" : "ERROR"); emit_log("l", lg);
            if (lk) {
                GLint nu = 0, na = 0; glGetObjectParameterivARB(p, GL_OBJECT_ACTIVE_UNIFORMS_ARB, &nu); glGetObjectParameterivARB(p, GL_OBJECT_ACTIVE_ATTRIBUTES_ARB, &na);
                printf("active-uniforms %d active-attributes %d\n", nu, na);
                for (int i = 0; i < nu; i++) { char nm[256]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveUniformARB(p, i, sizeof nm, &l, &sz, &ty, nm); printf("uniform %s size %d type %04x loc %d\n", nm, sz, ty, glGetUniformLocationARB(p, nm)); }
                for (int i = 0; i < na; i++) { char nm[256]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveAttribARB(p, i, sizeof nm, &l, &sz, &ty, nm); printf("attrib %s size %d type %04x\n", nm, sz, ty); }
                glValidateProgramARB(p); GLint vl = 0; glGetObjectParameterivARB(p, GL_OBJECT_VALIDATE_STATUS_ARB, &vl); printf("validate %s\n", vl ? "OK" : "ERROR");
            }
            glDeleteObjectARB(p); glDeleteObjectARB(o);
        }
        printf("glerror %04x\n", glGetError()); glDeleteObjectARB(s); free(src); fflush(stdout);
    }
    return 0;
}
