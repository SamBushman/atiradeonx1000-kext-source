/* glslexec.c (fork G, Dec 19): whole-stack GLSL EXECUTION harness. For each corpus file that compiles and links against a generated partner shader, renders a fixed quad (32x32 RGBA8 FBO, no window)
   with fixed inputs and writes the raw pixels to <outdir>/<file>.rgba plus one deterministic text block per file. Fixed inputs: geometry (quad in clip space; colour, texcoord 0-3, normal per vertex), every active uniform
   set from a hash of its name (floats 0.2..0.99, ints/bools small, matrices filled from the hash, samplers get consecutive units), 8 texture units bound with deterministic 1D/2D/3D/cube textures (NEAREST, clamp), active
   generic attributes set to hashed constants, clear colour fixed. The partner shader writes every `varying` the shader under test declares/reads (from the quad's texcoords) or reads every varying it writes.
   usage: glslexec OUTDIR file...   (runs over plain ssh: FBO on a CGL context without a drawable) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <ApplicationServices/ApplicationServices.h>
#include <dlfcn.h>
typedef void (*umat_t)(GLint, GLsizei, GLboolean, const GLfloat *);
static void set_nsq(unsigned ty, GLint loc, const float *v) { static const char *nm[6] = { "glUniformMatrix2x3fv", "glUniformMatrix2x4fv", "glUniformMatrix3x2fv", "glUniformMatrix3x4fv", "glUniformMatrix4x2fv", "glUniformMatrix4x3fv" }; umat_t f = (umat_t)dlsym(RTLD_DEFAULT, nm[ty - 0x8B65]); if (f) f(loc, 1, 0, v); else printf("no-entry %s\n", nm[ty - 0x8B65]); }
#define W 32
#define H 32
static char *slurp(const char *p) { FILE *f = fopen(p, "rb"); if (!f) return 0; fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); char *b = malloc(n + 1); fread(b, 1, n, f); b[n] = 0; fclose(f); return b; }
static unsigned hsh(const char *s, int k) { unsigned h = 2166136261u ^ (unsigned)k * 16777619u; for (; *s; s++) h = (h ^ (unsigned char)*s) * 16777619u; h ^= h >> 15; h *= 2246822519u; h ^= h >> 13; return h; }
static float fv(const char *n, int k) { return 0.2f + (hsh(n, k) % 80) / 100.0f; }
static int iv(const char *n, int k) { return 1 + hsh(n, k) % 2; }
/* GLSLEXEC_UNI="name=v1,v2,...;name2=..." overrides the hashed value of the named uniform (arrays: elements consecutively; matrices column-major) */
static int ovr(const char *base, float *out, int max) { const char *e = getenv("GLSLEXEC_UNI"); if (!e) return 0; size_t bl = strlen(base);
    while (*e) { const char *sc = strchr(e, ';'); size_t len = sc ? (size_t)(sc - e) : strlen(e);
        if (len > bl && !strncmp(e, base, bl) && e[bl] == '=') { int n = 0; const char *p = e + bl + 1; while (p < e + len && n < max) { out[n++] = (float)atof(p); const char *c = memchr(p, ',', e + len - p); if (!c) break; p = c + 1; } return n; }
        if (!sc) break; e = sc + 1; }
    return 0; }
static int comps(unsigned ty) { switch (ty) { case 0x1406: case 0x1404: case 0x8B56: return 1; case 0x8B50: case 0x8B53: case 0x8B57: return 2; case 0x8B51: case 0x8B54: case 0x8B58: return 3; case 0x8B52: case 0x8B55: case 0x8B59: return 4; case 0x8B5A: return 4; case 0x8B5B: return 9; case 0x8B5C: return 16; case 0x8B65: case 0x8B67: return 6; case 0x8B66: case 0x8B69: return 8; case 0x8B68: case 0x8B6A: return 12; } return 0; }
static void tex_setup(void) {
    for (int u = 0; u < 8; u++) {
        glActiveTexture(GL_TEXTURE0 + u);
        unsigned char t[8 * 8 * 8 * 4]; GLuint id[4]; glGenTextures(4, id);
        for (int i = 0; i < 8 * 8 * 8; i++) { t[i * 4] = (i * 37 + u * 53) & 255; t[i * 4 + 1] = (i * 17 + u * 29 + 40) & 255; t[i * 4 + 2] = (i * 11 + u * 71 + 90) & 255; t[i * 4 + 3] = 255 - ((i * 5 + u * 13) & 127); }
        glBindTexture(GL_TEXTURE_1D, id[0]); glTexImage1D(GL_TEXTURE_1D, 0, GL_RGBA8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, t);
        glBindTexture(GL_TEXTURE_2D, id[1]); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, t);
        { static unsigned char t4[64]; static int have = -1; if (have < 0) { have = 0; const char *fn = getenv("GLSLEXEC_TEX"); FILE *f = fn ? fopen(fn, "r") : 0; if (f) { char ln[256]; int n = 0; while (fgets(ln, sizeof ln, f) && n < 16) { if (ln[0] == '#') continue; char *q = ln; int r, g, b, a, k; while (n < 16 && sscanf(q, "%d,%d,%d,%d%n", &r, &g, &b, &a, &k) == 4) { t4[n*4] = r; t4[n*4+1] = g; t4[n*4+2] = b; t4[n*4+3] = a; n++; q += k; while (*q == ' ') q++; } } fclose(f); have = (n == 16); } }
          if (have > 0) glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 4, 4, 0, GL_RGBA, GL_UNSIGNED_BYTE, t4); }
        glBindTexture(GL_TEXTURE_3D, id[2]); glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA8, 4, 4, 4, 0, GL_RGBA, GL_UNSIGNED_BYTE, t);
        glBindTexture(GL_TEXTURE_CUBE_MAP, id[3]); for (int f = 0; f < 6; f++) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + f, 0, GL_RGBA8, 4, 4, 0, GL_RGBA, GL_UNSIGNED_BYTE, t + f * 64);
        GLenum tg[4] = { GL_TEXTURE_1D, GL_TEXTURE_2D, GL_TEXTURE_3D, GL_TEXTURE_CUBE_MAP };
        for (int q = 0; q < 4; q++) { glTexParameteri(tg[q], GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(tg[q], GL_TEXTURE_MAG_FILTER, GL_NEAREST); glTexParameteri(tg[q], GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(tg[q], GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); if (q == 2 || q == 3) glTexParameteri(tg[q], GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE); }
    }
    glActiveTexture(GL_TEXTURE0);
}
/* scan "varying TYPE NAME[,NAME];" declarations; fills decl text for the partner and per-varying code */
typedef struct { char type[16], name[48]; } var_t;
static int scan_varyings(const char *src, var_t *v, int max) {
    int n = 0; const char *p = src;
    while ((p = strstr(p, "varying")) && n < max) { p += 7; if (p[-8] != '\0' && (p[-8] == '_' || (p[-8] >= 'a' && p[-8] <= 'z') || (p[-8] >= 'A' && p[-8] <= 'Z'))) continue;
        char ty[16], nm[48]; int k = 0; while (*p == ' ' || *p == '\t') p++;
        if (!strncmp(p, "invariant", 9)) { p += 9; while (*p == ' ') p++; }
        while (*p && *p != ' ' && k < 15) ty[k++] = *p++; ty[k] = 0; while (*p == ' ') p++;
        k = 0; while (*p && *p != ';' && *p != ',' && *p != ' ' && *p != '[' && k < 47) nm[k++] = *p++; nm[k] = 0;
        if (*p == '[') continue;
        if (ty[0] && nm[0]) { strcpy(v[n].type, ty); strcpy(v[n].name, nm); n++; } }
    return n;
}
static GLhandleARB mk(GLenum t, const char *s, int *ok) { GLhandleARB o = glCreateShaderObjectARB(t); glShaderSourceARB(o, 1, &s, 0); glCompileShaderARB(o); GLint c = 0; glGetObjectParameterivARB(o, GL_OBJECT_COMPILE_STATUS_ARB, &c); *ok = c; return o; }
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: glslexec OUTDIR files...\n"); return 2; }
    const char *od = argv[1];
    CGLPixelFormatAttribute at[] = { kCGLPFADisplayMask, (CGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), kCGLPFAAccelerated, kCGLPFAColorSize, 24, kCGLPFADepthSize, 16, 0 };
    CGLPixelFormatObj pf; GLint np; CGLContextObj cx;
    if (CGLChoosePixelFormat(at, &pf, &np) || !pf || CGLCreateContext(pf, 0, &cx) || CGLSetCurrentContext(cx)) { fprintf(stderr, "no context\n"); return 2; }
    printf("GL_VENDOR %s\nGL_RENDERER %s\nGL_VERSION %s\nGLSL_VERSION %s\n", glGetString(GL_VENDOR), glGetString(GL_RENDERER), glGetString(GL_VERSION), glGetString(0x8B8C));
    { CGLPBufferObj pb; if (CGLCreatePBuffer(W, H, GL_TEXTURE_2D, GL_RGBA, 0, &pb) || CGLSetPBuffer(cx, pb, 0, 0, 0)) { fprintf(stderr, "no pbuffer\n"); return 3; } printf("drawable pbuffer %dx%d\n", W, H); }
    glDrawBuffer(GL_FRONT); glReadBuffer(GL_FRONT);
    tex_setup();
    { glClearColor(0.5f,0.25f,0.75f,1.f); glClear(GL_COLOR_BUFFER_BIT); unsigned char t4[4]={1,2,3,4}; glReadPixels(0,0,1,1,GL_RGBA,GL_UNSIGNED_BYTE,t4); printf("selftest clear read %02x%02x%02x%02x glerror %04x\n",t4[0],t4[1],t4[2],t4[3],glGetError()); }
    glViewport(0, 0, W, H); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE);
    static unsigned char px[W * H * 4];
    for (int a = 2; a < argc; a++) {
        const char *path = argv[a]; const char *base = strrchr(path, '/'); base = base ? base + 1 : path;
        int isv = strstr(base, ".vert") != 0; char *src = slurp(path); if (!src) { printf("== %s\nunreadable\n", base); continue; }
        printf("== %s %s\n", base, isv ? "vertex" : "fragment");
        var_t vs[32]; int nv = scan_varyings(src, vs, 32); static char part[8192]; char *q = part; q += sprintf(q, "");
        for (int i = 0; i < nv; i++) q += sprintf(q, "varying %s %s;\n", vs[i].type, vs[i].name);
        const char *gl = isv ? 0 : 0; (void)gl;
        if (!isv) { /* partner vertex shader */
            q += sprintf(q, "void main(){ gl_Position = gl_Vertex; gl_FrontColor = gl_Color; gl_TexCoord[0]=gl_MultiTexCoord0; gl_TexCoord[1]=gl_MultiTexCoord1; gl_TexCoord[2]=gl_MultiTexCoord2; gl_TexCoord[3]=gl_MultiTexCoord3; gl_FogFragCoord = gl_Vertex.x*0.5+0.5;\n");
            for (int i = 0; i < nv; i++) { const char *t = vs[i].type; if (!strcmp(t, "float")) q += sprintf(q, " %s = gl_MultiTexCoord0.x*0.5+0.25;\n", vs[i].name); else if (!strcmp(t, "vec2")) q += sprintf(q, " %s = gl_MultiTexCoord0.xy;\n", vs[i].name); else if (!strcmp(t, "vec3")) q += sprintf(q, " %s = gl_MultiTexCoord0.xyz;\n", vs[i].name); else if (!strcmp(t, "vec4")) q += sprintf(q, " %s = gl_MultiTexCoord0;\n", vs[i].name); else if (!strncmp(t, "mat", 3)) q += sprintf(q, " %s = %s(gl_MultiTexCoord0.x);\n", vs[i].name, t); }
            q += sprintf(q, "}\n");
        } else { /* partner fragment shader: reads every varying the vertex shader declares */
            q += sprintf(q, "void main(){ vec4 c = vec4(0.1,0.2,0.3,0.4);");
            if (strstr(src, "gl_FrontColor")) q += sprintf(q, " c += gl_Color*0.5;");
            if (strstr(src, "gl_TexCoord")) q += sprintf(q, " c += gl_TexCoord[0]*0.25;");
            if (strstr(src, "gl_FogFragCoord")) q += sprintf(q, " c.w += gl_FogFragCoord*0.125;");
            for (int i = 0; i < nv; i++) { const char *t = vs[i].type; if (!strcmp(t, "float")) q += sprintf(q, " c.x += %s;", vs[i].name); else if (!strcmp(t, "vec2")) q += sprintf(q, " c.xy += %s;", vs[i].name); else if (!strcmp(t, "vec3")) q += sprintf(q, " c.xyz += %s;", vs[i].name); else if (!strcmp(t, "vec4")) q += sprintf(q, " c += %s*0.25;", vs[i].name); else if (!strncmp(t, "mat3", 4)) q += sprintf(q, " c.xyz += %s[1];", vs[i].name); }
            q += sprintf(q, " gl_FragColor = c; }\n");
        }
        int ok1, ok2; GLhandleARB s = mk(isv ? GL_VERTEX_SHADER_ARB : GL_FRAGMENT_SHADER_ARB, src, &ok1), o = mk(isv ? GL_FRAGMENT_SHADER_ARB : GL_VERTEX_SHADER_ARB, part, &ok2);
        if (!ok1 || !ok2) { printf("skip %s\n", !ok1 ? "compile-error" : "partner-compile-error"); glDeleteObjectARB(s); glDeleteObjectARB(o); free(src); continue; }
        GLhandleARB p = glCreateProgramObjectARB(); glAttachObjectARB(p, s); glAttachObjectARB(p, o); glLinkProgramARB(p); GLint lk = 0; glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &lk);
        if (!lk) { printf("skip link-error\n"); glDeleteObjectARB(p); free(src); continue; }
        glUseProgramObjectARB(p); if (getenv("GLSLEXEC_TRACE")) fprintf(stderr, "T use\n");
        GLint nu = 0, na = 0; glGetObjectParameterivARB(p, GL_OBJECT_ACTIVE_UNIFORMS_ARB, &nu); glGetObjectParameterivARB(p, GL_OBJECT_ACTIVE_ATTRIBUTES_ARB, &na); int unit = 0;
        for (int i = 0; i < nu; i++) { char nm[256]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveUniformARB(p, i, sizeof nm, &l, &sz, &ty, nm); if (!strncmp(nm, "gl_", 3)) continue;
            char base2[256]; strcpy(base2, nm); char *br = strchr(base2, '['); if (br && !strcmp(br, "[0]")) *br = 0; else br = 0;
            float ov[256]; int nov = ovr(base2, ov, 256), opos = 0;
            for (int e = 0; e < sz; e++) { char en[256]; if (br) sprintf(en, "%s[%d]", base2, e); else strcpy(en, nm); GLint loc = glGetUniformLocationARB(p, en); if (loc < 0) continue; float f[16]; int n = 0, k;
                if (nov && comps(ty)) { int c = comps(ty); if (opos + c > nov) { printf("override-short %s\n", en); continue; } float *v = ov + opos; opos += c;
                    switch (ty) { case 0x1406: glUniform1fARB(loc, v[0]); break; case 0x8B50: glUniform2fARB(loc, v[0], v[1]); break; case 0x8B51: glUniform3fARB(loc, v[0], v[1], v[2]); break; case 0x8B52: glUniform4fARB(loc, v[0], v[1], v[2], v[3]); break;
                    case 0x1404: case 0x8B56: glUniform1iARB(loc, (int)v[0]); break; case 0x8B53: glUniform2iARB(loc, (int)v[0], (int)v[1]); break; case 0x8B54: glUniform3iARB(loc, (int)v[0], (int)v[1], (int)v[2]); break; case 0x8B55: glUniform4iARB(loc, (int)v[0], (int)v[1], (int)v[2], (int)v[3]); break;
                    case 0x8B5A: glUniformMatrix2fvARB(loc, 1, 0, v); break; case 0x8B5B: glUniformMatrix3fvARB(loc, 1, 0, v); break; case 0x8B5C: glUniformMatrix4fvARB(loc, 1, 0, v); break; default: set_nsq(ty, loc, v); } continue; }
                switch (ty) {
                case 0x1406: glUniform1fARB(loc, fv(en, 0)); break;
                case 0x8B50: glUniform2fARB(loc, fv(en, 0), fv(en, 1)); break; case 0x8B51: glUniform3fARB(loc, fv(en, 0), fv(en, 1), fv(en, 2)); break; case 0x8B52: glUniform4fARB(loc, fv(en, 0), fv(en, 1), fv(en, 2), fv(en, 3)); break;
                case 0x1404: case 0x8B56: glUniform1iARB(loc, iv(en, 0)); break;
                case 0x8B53: case 0x8B57: glUniform2iARB(loc, iv(en, 0), iv(en, 1)); break; case 0x8B54: case 0x8B58: glUniform3iARB(loc, iv(en, 0), iv(en, 1), iv(en, 2)); break; case 0x8B55: case 0x8B59: glUniform4iARB(loc, iv(en, 0), iv(en, 1), iv(en, 2), iv(en, 3)); break;
                case 0x8B5A: n = 4; for (k = 0; k < n; k++) f[k] = fv(en, k); glUniformMatrix2fvARB(loc, 1, 0, f); break;
                case 0x8B5B: n = 9; for (k = 0; k < n; k++) f[k] = fv(en, k); glUniformMatrix3fvARB(loc, 1, 0, f); break;
                case 0x8B5C: n = 16; for (k = 0; k < n; k++) f[k] = fv(en, k); glUniformMatrix4fvARB(loc, 1, 0, f); break;
                case 0x8B5D: case 0x8B5E: case 0x8B5F: case 0x8B60: case 0x8B61: case 0x8B62: glUniform1iARB(loc, unit++ & 7); break;
                case 0x8B65: case 0x8B66: case 0x8B67: case 0x8B68: case 0x8B69: case 0x8B6A: n = comps(ty); for (k = 0; k < n; k++) f[k] = fv(en, k); set_nsq(ty, loc, f); break;
                default: printf("unsupported-uniform-type %04x %s\n", ty, en); } } }
        if (getenv("GLSLEXEC_TRACE")) fprintf(stderr, "T uniforms-set\n"); glClearColor(0.1f, 0.2f, 0.3f, 0.4f); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); if (getenv("GLSLEXEC_TRACE")) fprintf(stderr, "T cleared\n");
        for (int i = 0; i < na; i++) { char nm[256]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveAttribARB(p, i, sizeof nm, &l, &sz, &ty, nm); if (!strncmp(nm, "gl_", 3)) continue; GLint loc = glGetAttribLocationARB(p, nm); if (loc > 0) glVertexAttrib4fARB(loc, fv(nm, 0), fv(nm, 1), fv(nm, 2), fv(nm, 3)); }
        glBegin(GL_QUADS);
        for (int v = 0; v < 4; v++) { float x = (v == 0 || v == 3) ? -1.f : 1.f, y = (v < 2) ? -1.f : 1.f; float s0 = (x + 1) * .5f, t0 = (y + 1) * .5f;
            glColor4f(0.25f + 0.5f * s0, 0.75f - 0.5f * t0, 0.4f, 0.9f); glNormal3f(0.f, 0.f, 1.f);
            glMultiTexCoord4fARB(GL_TEXTURE0, s0, t0, 0.5f, 1.f); glMultiTexCoord4fARB(GL_TEXTURE1, t0, s0, 0.25f, 1.f); glMultiTexCoord4fARB(GL_TEXTURE2, s0, 0.5f, t0, 1.f); glMultiTexCoord4fARB(GL_TEXTURE3, 0.5f, s0, t0, 1.f);
            glVertex4f(x, y, 0.f, 1.f); }
        glEnd(); if (getenv("GLSLEXEC_TRACE")) fprintf(stderr, "T drawn\n"); glFinish(); if (getenv("GLSLEXEC_TRACE")) fprintf(stderr, "T finished\n");
        memset(px, 0xEE, sizeof px); glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, px);
        unsigned h = 2166136261u; int mn[4] = { 255, 255, 255, 255 }, mx[4] = { 0, 0, 0, 0 }; for (int i = 0; i < W * H * 4; i++) { h = (h ^ px[i]) * 16777619u; if (px[i] < mn[i & 3]) mn[i & 3] = px[i]; if (px[i] > mx[i & 3]) mx[i & 3] = px[i]; }
        char fn[512]; snprintf(fn, sizeof fn, "%s/%s.rgba", od, base); FILE *f = fopen(fn, "wb"); if (f) { fwrite(px, 1, sizeof px, f); fclose(f); }
        printf("render fnv %08x min %d %d %d %d max %d %d %d %d center %02x%02x%02x%02x glerror %04x\n", h, mn[0], mn[1], mn[2], mn[3], mx[0], mx[1], mx[2], mx[3], px[(16 * W + 16) * 4], px[(16 * W + 16) * 4 + 1], px[(16 * W + 16) * 4 + 2], px[(16 * W + 16) * 4 + 3], glGetError());
        glUseProgramObjectARB(0); glDeleteObjectARB(p); free(src); fflush(stdout);
    }
    return 0;
}
