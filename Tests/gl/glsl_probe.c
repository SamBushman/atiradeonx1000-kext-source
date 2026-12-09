/* glsl_probe.c - GLSL front-end probe for the Tiger OpenGL 2.x backport (tiger-opengl2-backport #10 #12 #13 #14 #15).
 * Compiles small shaders, prints compile status + info log, and for the ones that link also renders and checks pixels.
 * Build on the G5: gcc -o glsl_probe glsl_probe.c -framework OpenGL -framework GLUT        Run from a GUI session. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
typedef char GLch;
static int win;
static GLuint mk(GLenum type, const char *src, int *ok, const char *tag) {
    GLuint s = glCreateShader(type); GLint st = 0, len = 0; char log[2048]; log[0] = 0;
    glShaderSource(s, 1, (const GLch **)&src, NULL); glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &st); glGetShaderInfoLog(s, sizeof(log) - 1, &len, log);
    printf("  %s %s: compile %s%s%s\n", tag, type == GL_VERTEX_SHADER ? "VS" : "FS", st ? "OK" : "FAILED", len ? " log: " : "", len ? log : "");
    { char *n; while ((n = strchr(log, '\n'))) *n = ' '; }
    *ok = st; return s;
}
static const char *VS_PASS = "void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }\n";
/* Draw a full-window quad with FS (and VS), read the centre pixel, compare with the expected rgb. */
static const char *only_filter = 0;   /* argv[1]: run only the cases whose tag contains it */
static int render(const char *tag, const char *vs, const char *fs, int er, int eg, int eb, int points) {
    int ok1, ok2; GLuint v, f, p; GLint linked = 0; unsigned char px[4] = {7,7,7,7}; char log[1024]; GLint len = 0;
    if (only_filter && !strstr(tag, only_filter)) return 1;
    printf("[%s]\n", tag);
    v = mk(GL_VERTEX_SHADER, vs, &ok1, tag); f = mk(GL_FRAGMENT_SHADER, fs, &ok2, tag);
    if (!ok1 || !ok2) { printf("  RESULT %s: compile failed\n", tag); return 0; }
    p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &linked);
    glGetProgramInfoLog(p, sizeof(log) - 1, &len, log); if (len) { char *n; while ((n = strchr(log, '\n'))) *n = ' '; }
    printf("  link %s%s%s\n", linked ? "OK" : "FAILED", len ? " log: " : "", len ? log : "");
    if (!linked) { printf("  RESULT %s: link failed\n", tag); return 0; }
    glUseProgram(p); glViewport(0, 0, 64, 64); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glColor4f(1, 1, 1, 1);
    if (points) { glEnable(GL_POINT_SPRITE_ARB); glTexEnvi(GL_POINT_SPRITE_ARB, GL_COORD_REPLACE_ARB, GL_TRUE); glPointSize(64.0f); glBegin(GL_POINTS); glVertex2f(0, 0); glEnd(); }
    else { glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-1,-1); glTexCoord2f(1,0); glVertex2f(1,-1); glTexCoord2f(1,1); glVertex2f(1,1); glTexCoord2f(0,1); glVertex2f(-1,1); glEnd(); }
    glFinish(); glUseProgram(0); glReadBuffer(GL_BACK); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
    printf("  RESULT %s: pixel %u,%u,%u expect %d,%d,%d %s  (glGetError 0x%04x)\n", tag, px[0], px[1], px[2], er, eg, eb,
           (abs(px[0]-er) <= 2 && abs(px[1]-eg) <= 2 && abs(px[2]-eb) <= 2) ? "OK" : "WRONG", glGetError());
    return 1;
}
static void runtests(void) {
    printf("GL_VERSION %s | GLSL %s | RENDERER %s\n", glGetString(GL_VERSION), glGetString(0x8B8C), glGetString(GL_RENDERER));
    render("110-baseline", VS_PASS, "#version 110\nvoid main(){ gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("no-version", VS_PASS, "void main(){ gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("version-120", VS_PASS, "#version 120\nvoid main(){ gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0); }\n", 0, 0, 255, 0);
    render("version-130-must-fail", VS_PASS, "#version 130\nvoid main(){ gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("version-100-must-fail", VS_PASS, "#version 100\nvoid main(){ gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    /* #10: variable declared in the taken branch of a nested conditional */
    render("nested-ifdef-A", VS_PASS,
        "#define OUTER\n#define INNER\nvoid main(){\n"
        "#ifdef OUTER\n#ifdef INNER\n vec4 c = vec4(1.0, 1.0, 0.0, 1.0);\n#else\n vec4 c = vec4(0.0);\n#endif\n#else\n vec4 c = vec4(0.5);\n#endif\n gl_FragColor = c; }\n", 255, 255, 0, 0);
    render("nested-ifdef-B", VS_PASS,
        "#define OUTER\nvoid main(){\n"
        "#ifdef OUTER\n#ifdef INNER\n vec4 c = vec4(0.0);\n#else\n vec4 c = vec4(0.0, 1.0, 1.0, 1.0);\n#endif\n#else\n vec4 c = vec4(0.5);\n#endif\n gl_FragColor = c; }\n", 0, 255, 255, 0);
    render("nested-ifdef-C", VS_PASS,
        "void main(){\n"
        "#ifdef OUTER\n#ifdef INNER\n vec4 c = vec4(0.0);\n#else\n vec4 c = vec4(0.1);\n#endif\n#else\n#ifdef OTHER\n vec4 c = vec4(0.2);\n#else\n vec4 c = vec4(1.0, 0.0, 1.0, 1.0);\n#endif\n#endif\n gl_FragColor = c; }\n", 255, 0, 255, 0);
    render("nested-if-expr", VS_PASS,
        "#define A 1\n#define B 0\nvoid main(){\n#if A\n#if B\n vec4 c = vec4(0.0);\n#else\n vec4 c = vec4(0.25, 0.5, 0.75, 1.0);\n#endif\n#endif\n gl_FragColor = c; }\n", 64, 128, 191, 0);
    /* more #10 cases: nested conditionals inside a SKIPPED region */
    render("skip-nested-endif", VS_PASS,
        "void main(){\n#ifdef NO1\n#ifdef NO2\n junk junk\n#endif\n junk\n#endif\n gl_FragColor = vec4(0.0, 0.5, 1.0, 1.0); }\n", 0, 128, 255, 0);
    render("skip-nested-else-after", VS_PASS,
        "void main(){\n#ifdef NO1\n#ifdef NO2\n junk\n#else\n junk2\n#endif\n#else\n vec4 c = vec4(1.0, 0.5, 0.0, 1.0);\n#endif\n gl_FragColor = c; }\n", 255, 128, 0, 0);
    render("skip-three-deep", VS_PASS,
        "void main(){\n#if 0\n#if 1\n#ifdef X\n junk\n#else\n junk\n#endif\n#else\n junk\n#endif\n#else\n vec4 c = vec4(0.25, 0.25, 0.5, 1.0);\n#endif\n gl_FragColor = c; }\n", 64, 64, 128, 0);
    render("skip-then-reuse-depth", VS_PASS,
        "void main(){ vec4 c = vec4(0.0);\n#ifdef NO\n#ifdef NO2\n#else\n#endif\n#endif\n#ifdef YES_NOT\n#else\n c = vec4(0.5, 1.0, 0.5, 1.0);\n#endif\n gl_FragColor = c; }\n", 128, 255, 128, 0);
    render("elif-chain", VS_PASS,
        "#define V 2\nvoid main(){\n#if V == 1\n vec4 c = vec4(0.0);\n#elif V == 2\n vec4 c = vec4(0.5, 0.25, 0.75, 1.0);\n#elif V == 3\n vec4 c = vec4(1.0);\n#else\n vec4 c = vec4(0.1);\n#endif\n gl_FragColor = c; }\n", 128, 64, 191, 0);
    render("else-after-else-stock-accepts", VS_PASS, "void main(){\n#ifdef X\n#else\n#else\n#endif\n gl_FragColor = vec4(1.0); }\n", 255, 255, 255, 0);
    render("endif-without-if-must-fail", VS_PASS, "void main(){\n#endif\n gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    /* #13 matN(matM) */
    render("mat3-from-mat4-110-must-fail", VS_PASS, "#version 110\nvoid main(){ mat4 m = mat4(2.0); mat3 n = mat3(m); gl_FragColor = vec4(n[0][0] * 0.5, 0.0, 0.0, 1.0); }\n", 0, 0, 0, 0);
    render("mat3-from-mat4-120", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(2.0); m[1][1] = 1.0; mat3 n = mat3(m); gl_FragColor = vec4(n[0][0] * 0.25, n[1][1] * 0.5, n[2][2] * 0.25, 1.0); }\n", 128, 128, 128, 0);
    render("mat4-from-mat3-120", VS_PASS, "#version 120\nvoid main(){ mat3 m = mat3(0.5); mat4 n = mat4(m); gl_FragColor = vec4(n[0][0], n[3][3], n[0][1] + 0.25, 1.0); }\n", 128, 255, 64, 0);
    /* #13 value tests with distinct entries (column-major: m[c][r]) */
    render("mat3-from-mat4-values", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(0.1,0.2,0.3,0.4, 0.5,0.6,0.7,0.8, 0.9,0.25,0.35,0.45, 0.55,0.65,0.75,0.85); mat3 n = mat3(m); gl_FragColor = vec4(n[1][0], n[0][1], n[2][1], 1.0); }\n", 128, 51, 64, 0);
    render("mat3-from-mat4-corner", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(0.1,0.2,0.3,0.4, 0.5,0.6,0.7,0.8, 0.9,0.25,0.35,0.45, 0.55,0.65,0.75,0.85); mat3 n = mat3(m); gl_FragColor = vec4(n[2][2], n[0][0], n[1][2], 1.0); }\n", 89, 26, 179, 0);
    render("mat2-from-mat4-values", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(0.1,0.2,0.3,0.4, 0.5,0.6,0.7,0.8, 0.9,0.25,0.35,0.45, 0.55,0.65,0.75,0.85); mat2 n = mat2(m); gl_FragColor = vec4(n[1][0], n[0][1], n[1][1], 1.0); }\n", 128, 51, 153, 0);
    render("mat2-from-mat3-values", VS_PASS, "#version 120\nvoid main(){ mat3 m = mat3(0.1,0.2,0.3, 0.4,0.5,0.6, 0.7,0.8,0.9); mat2 n = mat2(m); gl_FragColor = vec4(n[1][0], n[0][1], n[1][1], 1.0); }\n", 102, 51, 128, 0);
    render("mat4-from-mat2-padding", VS_PASS, "#version 120\nvoid main(){ mat2 s = mat2(0.1,0.2,0.3,0.4); mat4 n = mat4(s); gl_FragColor = vec4(n[0][1], n[1][0], n[2][2] * 0.5 + n[3][2] * 0.5 + n[2][0], 1.0); }\n", 51, 77, 128, 0);
    render("mat3-from-mat2-padding", VS_PASS, "#version 120\nvoid main(){ mat2 s = mat2(0.1,0.2,0.3,0.4); mat3 n = mat3(s); gl_FragColor = vec4(n[1][0], n[2][2], n[0][2] + n[2][1] + n[2][0], 1.0); }\n", 77, 255, 0, 0);
    render("mat4-from-mat3-padding-values", VS_PASS, "#version 120\nvoid main(){ mat3 s = mat3(0.1,0.2,0.3, 0.4,0.5,0.6, 0.7,0.8,0.9); mat4 n = mat4(s); gl_FragColor = vec4(n[2][1], n[3][3], n[3][0] + n[0][3] + n[3][2], 1.0); }\n", 204, 255, 0, 0);
    render("mat3-from-const-mat4", VS_PASS, "#version 120\nvoid main(){ mat3 n = mat3(mat4(0.5)); gl_FragColor = vec4(n[0][0], n[1][0], n[2][2], 1.0); }\n", 128, 0, 128, 0);
    render("mat3-from-mat4-function-param", VS_PASS, "#version 120\nmat3 f(mat4 a){ return mat3(a); }\nvoid main(){ mat4 m = mat4(0.1,0.2,0.3,0.4, 0.5,0.6,0.7,0.8, 0.9,0.25,0.35,0.45, 0.55,0.65,0.75,0.85); mat3 n = f(m); gl_FragColor = vec4(n[1][0], n[0][1], n[2][1], 1.0); }\n", 128, 51, 64, 0);
    render("mat3-from-mat3-same-120", VS_PASS, "#version 120\nvoid main(){ mat3 s = mat3(0.1,0.2,0.3, 0.4,0.5,0.6, 0.7,0.8,0.9); mat3 n = mat3(s); gl_FragColor = vec4(n[1][0], n[2][1], n[2][2], 1.0); }\n", 102, 204, 230, 0);
    render("mat3-two-args-must-fail-120", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(1.0); mat3 n = mat3(m, vec3(1.0)); gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    /* other GLSL 1.20 features (and 1.10 gaps) - information probes, expected values per the 1.20 spec */
    render("implicit-int-to-float-120", VS_PASS, "#version 120\nvoid main(){ float f = 1; vec2 v = vec2(f, 0); float g = 2 * 0.25; gl_FragColor = vec4(f, g, v.y, 1.0); }\n", 255, 128, 0, 0);
    render("implicit-int-arg-120", VS_PASS, "#version 120\nfloat half_(float x){ return x * 0.5; }\nvoid main(){ gl_FragColor = vec4(half_(1), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("implicit-int-110-must-fail", VS_PASS, "#version 110\nvoid main(){ float f = 1; gl_FragColor = vec4(f); }\n", 0, 0, 0, 0);
    render("const-array-init-120", VS_PASS, "#version 120\nvoid main(){ const float a[2] = float[2](0.25, 0.75); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 64, 191, 0, 0);
    render("array-length-120", VS_PASS, "#version 120\nvoid main(){ float a[3]; a[0] = 0.0; a[1] = 0.0; a[2] = 0.0; gl_FragColor = vec4(float(a.length()) * 0.25, 0.0, 0.0, 1.0); }\n", 191, 0, 0, 0);
    render("outerProduct-120", VS_PASS, "#version 120\nvoid main(){ mat2 m = outerProduct(vec2(0.5, 1.0), vec2(0.25, 0.5)); gl_FragColor = vec4(m[0][0], m[1][0], m[1][1], 1.0); }\n", 32, 64, 128, 0);
    render("centroid-varying-120", VS_PASS, "#version 120\ncentroid varying vec4 c;\nvoid main(){ gl_FragColor = vec4(0.5); }\n", 128, 128, 128, 0);
    render("invariant-varying-110", VS_PASS, "#version 110\ninvariant varying vec4 c;\nvoid main(){ gl_FragColor = vec4(0.5); }\n", 128, 128, 128, 0);
    render("sampler-textureprojlod-120", VS_PASS, "#version 120\nuniform sampler2D t;\nvoid main(){ gl_FragColor = texture2DProj(t, vec3(0.5, 0.5, 1.0)); }\n", 0, 0, 0, 0);
    render("uniform-init-110", VS_PASS, "#version 110\nuniform float u;\nvoid main(){ gl_FragColor = vec4(u); }\n", 0, 0, 0, 0);
    render("fn-exact-float-120", VS_PASS, "#version 120\nfloat half_(float x){ return x * 0.5; }\nvoid main(){ gl_FragColor = vec4(half_(1.0), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("fn-exact-float-110", VS_PASS, "#version 110\nfloat half_(float x){ return x * 0.5; }\nvoid main(){ gl_FragColor = vec4(half_(1.0), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("builtin-max-int-120", VS_PASS, "#version 120\nvoid main(){ gl_FragColor = vec4(max(0.5, 0), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("builtin-pow-int-120", VS_PASS, "#version 120\nvoid main(){ gl_FragColor = vec4(pow(0.5, 2) * 4.0 / 4.0, 0.0, 0.0, 1.0); }\n", 64, 0, 0, 0);
    render("fn-two-arg-mixed-120", VS_PASS, "#version 120\nfloat f(int a, float b){ return float(a) * 0.25 + b; }\nvoid main(){ gl_FragColor = vec4(f(1, 0.25) , 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("fn-int-to-float-second-120", VS_PASS, "#version 120\nfloat f(int a, float b){ return float(a) * 0.25 + b; }\nvoid main(){ gl_FragColor = vec4(f(1, 1), 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("fn-int-arg-110-must-fail", VS_PASS, "#version 110\nfloat half_(float x){ return x * 0.5; }\nvoid main(){ gl_FragColor = vec4(half_(1), 0.0, 0.0, 1.0); }\n", 0, 0, 0, 0);
    render("builtin-max-int-110-must-fail", VS_PASS, "#version 110\nvoid main(){ gl_FragColor = vec4(max(0.5, 0), 0.0, 0.0, 1.0); }\n", 0, 0, 0, 0);
    render("fn-overload-exact-wins-120", VS_PASS, "#version 120\nfloat f(int a){ return 0.25; }\nfloat f(float a){ return 0.75; }\nvoid main(){ gl_FragColor = vec4(f(1), f(1.0), 0.0, 1.0); }\n", 64, 191, 0, 0);
    render("invariant-gl_Position-vs-120", "#version 120\ninvariant gl_Position;\nvoid main(){ gl_Position = ftransform(); }\n", "#version 120\nvoid main(){ gl_FragColor = vec4(0.25, 0.5, 0.75, 1.0); }\n", 64, 128, 191, 0);
    render("invariant-centroid-varying-120", "#version 120\ninvariant centroid varying vec4 c;\nvoid main(){ gl_Position = ftransform(); c = vec4(0.5); }\n", "#version 120\ninvariant centroid varying vec4 c;\nvoid main(){ gl_FragColor = c; }\n", 128, 128, 128, 0);
    render("invariant-list-vs-110", "#version 110\nvarying vec4 c;\ninvariant c, gl_Position;\nvoid main(){ gl_Position = ftransform(); c = vec4(0.5); }\n", "#version 110\nvarying vec4 c;\nvoid main(){ gl_FragColor = c; }\n", 128, 128, 128, 0);
    /* #14 gl_PointCoord */
    render("pointcoord-120", VS_PASS, "#version 120\nvoid main(){ gl_FragColor = vec4(gl_PointCoord.x, gl_PointCoord.y, 0.0, 1.0); }\n", 128, 128, 0, 1);
    /* #15 non-square matrix types in the shader */
    render("mat3x4-type-120", VS_PASS, "#version 120\nuniform mat3x4 m;\nvoid main(){ gl_FragColor = vec4(0.5); }\n", 128, 128, 128, 0);
    /* other 1.20 features worth knowing about */
    render("array-ctor-120", VS_PASS, "#version 120\nvoid main(){ float a[3] = float[3](0.25, 0.5, 0.75); gl_FragColor = vec4(a[0], a[1], a[2], 1.0); }\n", 64, 128, 191, 0);
    /* #20 array constructors / initializers / length() */
    render("arr-vec3-120", VS_PASS, "#version 120\nvoid main(){ vec3 a[2] = vec3[2](vec3(1.0,0.0,0.5), vec3(0.0,0.25,1.0)); gl_FragColor = vec4(a[0].x, a[1].y, a[0].z + a[1].z * 0.0, 1.0); }\n", 255, 64, 128, 0);
    render("arr-unsized-120", VS_PASS, "#version 120\nvoid main(){ float a[] = float[](0.25, 0.5, 0.75, 1.0); gl_FragColor = vec4(a[3], a[1], float(a.length()) * 0.125, 1.0); }\n", 255, 128, 128, 0);
    render("arr-int-120", VS_PASS, "#version 120\nvoid main(){ int a[3] = int[3](1, 2, 4); gl_FragColor = vec4(float(a[0]) * 0.25, float(a[1]) * 0.25, float(a[2]) * 0.25, 1.0); }\n", 64, 128, 255, 0);
    render("arr-loop-sum-120", VS_PASS, "#version 120\nvoid main(){ float a[4] = float[4](0.1, 0.2, 0.3, 0.4); float s = 0.0; for (int i = 0; i < a.length(); i++) s += a[i]; gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-global-120", VS_PASS, "#version 120\nfloat g[3] = float[3](0.25, 0.5, 0.75);\nvoid main(){ gl_FragColor = vec4(g[0], g[1], g[2], 1.0); }\n", 64, 128, 191, 0);
    render("arr-const-global-120", VS_PASS, "#version 120\nconst float g[3] = float[3](0.25, 0.5, 0.75);\nfloat f(int i){ return g[i]; }\nvoid main(){ gl_FragColor = vec4(f(0), f(1), f(2), 1.0); }\n", 64, 128, 191, 0);
    render("arr-mat2-120", VS_PASS, "#version 120\nvoid main(){ mat2 m[2] = mat2[2](mat2(0.5), mat2(0.25)); gl_FragColor = vec4(m[0][0][0], m[1][1][1], m[0][0][1], 1.0); }\n", 128, 64, 0, 0);
    render("arr-bool-120", VS_PASS, "#version 120\nvoid main(){ bool b[2] = bool[2](true, false); gl_FragColor = vec4(b[0] ? 1.0 : 0.0, b[1] ? 1.0 : 0.0, 0.5, 1.0); }\n", 255, 0, 128, 0);
    render("arr-comma-decl-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0.5, 0.25), b = 0.75; gl_FragColor = vec4(a[0], a[1], b, 1.0); }\n", 128, 64, 191, 0);
    render("arr-dyn-index-120", VS_PASS, "#version 120\nvoid main(){ float a[3] = float[3](0.0, 0.5, 1.0); int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(a[i], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    /* stock quirk (reproduced with the stock GLDriver on 1.10 code, see ctl-dyn-110 / ctl-after-dyn-110): the first draw after a program that indexes an array
     * dynamically comes out black, so a throwaway draw separates the cases below from the dynamic-index test */
    render("warmup-after-dyn-index", VS_PASS, "void main(){ gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-int-literal-to-float-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-count-mismatch-must-fail", VS_PASS, "#version 120\nvoid main(){ float a[3] = float[3](1.0, 2.0); gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("arr-size-mismatch-must-fail", VS_PASS, "#version 120\nvoid main(){ float a[3] = float[2](1.0, 2.0); gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("arr-type-mismatch-must-fail", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](vec2(1.0), 2.0); gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("arr-not-ctor-must-fail", VS_PASS, "#version 120\nvoid main(){ float a[2] = 1.0; gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("arr-110-must-fail", VS_PASS, "#version 110\nvoid main(){ float a[2] = float[2](1.0, 0.0); gl_FragColor = vec4(a[0]); }\n", 0, 0, 0, 0);
    render("length-nonarray-must-fail", VS_PASS, "#version 120\nvoid main(){ float a = 1.0; gl_FragColor = vec4(float(a.length())); }\n", 0, 0, 0, 0);
    render("arr-nonconst-elements-120", VS_PASS, "#version 120\nvoid main(){ float x = gl_Color.r; float a[2] = float[2](x * 0.5, x * 0.25); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 128, 64, 0, 0);
    /* controls for the two array probe failures: plain element assignment with an int literal; global array read through a function parameter */
    render("ctl-elem-assign-int-120", VS_PASS, "#version 120\nvoid main(){ float a[2]; a[0] = 1; a[1] = 0; gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ctl-elem-assign-int-110-must-fail", VS_PASS, "#version 110\nvoid main(){ float a[2]; a[0] = 1; a[1] = 0; gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 0, 0, 0, 0);
    render("ctl-global-arr-fn-110", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(0), f(1), f(2), 1.0); }\n", 64, 128, 191, 0);
    render("q23-h-oneexpr-vars", VS_PASS, "float g[3];\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; int k0 = int(gl_Color.r * 0.0); int k1 = k0 + 1; int k2 = k0 + 2; gl_FragColor = vec4(g[k0], g[k1], g[k2], 1.0); }\n", 64, 128, 191, 0);
    render("q23-i-sum-vars", VS_PASS, "float g[3];\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; int k0 = int(gl_Color.r * 0.0); int k1 = k0 + 1; int k2 = k0 + 2; gl_FragColor = vec4(g[k0] + g[k1] + g[k2], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("q23-j-two", VS_PASS, "float g[3];\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; int k0 = int(gl_Color.r * 0.0); int k1 = k0 + 1; int k2 = k0 + 2; gl_FragColor = vec4(g[k0], g[k2], 0.0, 1.0); }\n", 64, 191, 0, 0);
    render("q23-k-generic-param", VS_PASS, "#version 110\nfloat h(int i){ return float(i) * 0.25 + 0.25; }\nvoid main(){ gl_FragColor = vec4(h(0), h(1), h(2), 1.0); }\n", 64, 128, 191, 0);
    render("q23-k1-single", VS_PASS, "float h(int i){ return float(i) * 0.25 + 0.25; }\nvoid main(){ gl_FragColor = vec4(h(1), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("q23-p1-optoff", VS_PASS, "#pragma optimize(off)\nfloat h(float x){ return x * 0.25 + 0.25; }\nvoid main(){ gl_FragColor = vec4(h(0.0), h(1.0), h(2.0), 1.0); }\n", 64, 128, 191, 0);
    render("q23-p2-opton", VS_PASS, "#pragma optimize(on)\nfloat h(float x){ return x * 0.25 + 0.25; }\nvoid main(){ gl_FragColor = vec4(h(0.0), h(1.0), h(2.0), 1.0); }\n", 64, 128, 191, 0);
    render("q23-p3-sum", VS_PASS, "float h(float x){ return x * 0.25; }\nvoid main(){ gl_FragColor = vec4(h(1.0) + h(2.0), 0.0, 0.0, 1.0); }\n", 191, 0, 0, 0);
    render("q23-p4-twice-sep-vec", VS_PASS, "float h(float x){ return x * 0.25; }\nvoid main(){ vec2 v = vec2(h(1.0), h(2.0)); gl_FragColor = vec4(v, 0.0, 1.0); }\n", 64, 128, 0, 0);
    render("q23-k2-seq", VS_PASS, "float h(int i){ return float(i) * 0.25 + 0.25; }\nvoid main(){ float a = h(0); float b = h(1); float c = h(2); gl_FragColor = vec4(a, b, c, 1.0); }\n", 64, 128, 191, 0);
    render("q23-k3-float-param", VS_PASS, "float h(float x){ return x * 0.25 + 0.25; }\nvoid main(){ gl_FragColor = vec4(h(0.0), h(1.0), h(2.0), 1.0); }\n", 64, 128, 191, 0);
    render("q23-k4-int-mul", VS_PASS, "float h(int i){ return float(i) * 0.25; }\nvoid main(){ gl_FragColor = vec4(h(1), h(2), h(3), 1.0); }\n", 64, 128, 191, 0);
    render("q23-l-array-local-fn", VS_PASS, "float f(int i){ float l[3]; l[0] = 0.25; l[1] = 0.5; l[2] = 0.75; return l[i]; }\nvoid main(){ gl_FragColor = vec4(f(0), f(1), f(2), 1.0); }\n", 64, 128, 191, 0);
    render("q23-m-arr-fnparam-float", VS_PASS, "float g[3];\nfloat f(float x){ return g[int(x)]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(0.0), f(1.0), f(2.0), 1.0); }\n", 64, 128, 191, 0);
    render("q23-n-two-calls", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(0), f(2), 0.0, 1.0); }\n", 64, 191, 0, 0);
    render("q23-a-f0", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(0), 0.0, 0.0, 1.0); }\n", 64, 0, 0, 0);
    render("q23-b-f1", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(1), 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("q23-c-f2", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(2), 0.0, 0.0, 1.0); }\n", 191, 0, 0, 0);
    render("q23-d-seq", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; float a = f(0); float b = f(1); float c = f(2); gl_FragColor = vec4(a, b, c, 1.0); }\n", 64, 128, 191, 0);
    render("q23-e-var", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; int k = 1; gl_FragColor = vec4(g[k], 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("q23-f-f1-then-f0", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; float a = f(1); float b = f(0); gl_FragColor = vec4(a, b, 0.0, 1.0); }\n", 128, 64, 0, 0);
    render("q23-g-colorindex", VS_PASS, "float g[3];\nfloat f(int i){ return g[i]; }\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; int k = int(gl_Color.r * 2.0); gl_FragColor = vec4(g[k], 0.0, 0.0, 1.0); }\n", 191, 0, 0, 0);
    render("ctl-global-arr-direct-110", VS_PASS, "float g[3];\nvoid main(){ g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(g[0], g[1], g[2], 1.0); }\n", 64, 128, 191, 0);
    render("ctl-local-arr-fn-110", VS_PASS, "float f(float g[3], int i){ return g[i]; }\nvoid main(){ float g[3]; g[0] = 0.25; g[1] = 0.5; g[2] = 0.75; gl_FragColor = vec4(f(g, 0), f(g, 1), f(g, 2), 1.0); }\n", 64, 128, 191, 0);
    render("arr-conv-a-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0.0); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-conv-b-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0.0, 1); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("arr-conv-c-120", VS_PASS, "#version 120\nvoid main(){ float a[1] = float[1](1); gl_FragColor = vec4(a[0], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-conv-d-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0.5, 1); float b = 1; gl_FragColor = vec4(a[1], b, a[0], 1.0); }\n", 255, 255, 128, 0);
    render("arr-conv-e-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0, 1); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("arr-conv-f-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 1); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("arr-conv-g-120", VS_PASS, "#version 120\nvoid main(){ float a[3] = float[3](1, 0, 1); gl_FragColor = vec4(a[0], a[1], a[2], 1.0); }\n", 255, 0, 255, 0);
    render("arr-conv-h-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); float r = a[0]; gl_FragColor = vec4(r, 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-conv-i-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], a[0], a[0], 1.0); }\n", 255, 255, 255, 0);
    render("arr-f10-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1.0, 0.0); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-f10b-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1.0, 0.0); gl_FragColor = vec4(a[0], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-f01-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0.0, 1.0); gl_FragColor = vec4(a[1], a[0], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-f10-var-120", VS_PASS, "#version 120\nvoid main(){ float a[2]; a[0] = 1.0; a[1] = 0.0; gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-f10-vec-110", VS_PASS, "void main(){ float a0 = 1.0; float a1 = 0.0; gl_FragColor = vec4(a0, a1, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-i10-r-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-i10-g-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(0.0, a[1], 0.0, 1.0); }\n", 0, 0, 0, 0);
    render("arr-i10-both-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], a[1], 0.5, 1.0); }\n", 255, 0, 128, 0);
    render("arr-i01-both-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](0, 1); gl_FragColor = vec4(a[0], a[1], 0.5, 1.0); }\n", 0, 255, 128, 0);
    render("arr-i21-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](2, 1); gl_FragColor = vec4(a[0] * 0.25, a[1] * 0.25, 0.5, 1.0); }\n", 128, 64, 128, 0);
    render("arr-int-literal-dup-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("arr-int-literal-dup2-120", VS_PASS, "#version 120\nvoid main(){ float a[2] = float[2](1, 0); gl_FragColor = vec4(a[0], a[1], 0.0, 1.0); }\n", 255, 0, 0, 0);
    /* does a dynamically indexed array leave state behind that blacks out the next program? (1.10 only, no 1.20 features) */
    render("ctl-dyn-110", VS_PASS, "float a[3];\nvoid main(){ a[0] = 0.0; a[1] = 0.5; a[2] = 1.0; int i = int(gl_Color.r * 2.0); gl_FragColor = vec4(a[i], 0.0, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ctl-after-dyn-110", VS_PASS, "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ctl-after-dyn2-110", VS_PASS, "void main(){ float x = 1.0; float y = 0.0; gl_FragColor = vec4(x, y, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("st-ctor-field", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nvoid main(){ S a = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); gl_FragColor = vec4(a.c0.x, a.c1.y, 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("st-assign", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nvoid main(){ S a = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); S b; b = a; gl_FragColor = vec4(b.c0.x, b.c1.y, 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("st-eq", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nvoid main(){ S a = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); S b = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); S c = S(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.0)); gl_FragColor = vec4(float(a == b), float(a != c), 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("st-param-return", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nS f(S s, float k){ return S(s.c0 * k, s.c1 + vec3(0.0, k, 0.0)); }\nvoid main(){ S a = S(vec3(0.5,0.0,0.0), vec3(0.0,0.25,0.0)); S b = f(a, 2.0); gl_FragColor = vec4(b.c0.x, b.c1.y, 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("st-array", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nS arr[2];\nvoid main(){ arr[0] = S(vec3(1.0,0.0,0.0), vec3(0.0)); arr[1] = S(vec3(0.0), vec3(0.0,1.0,0.0)); gl_FragColor = vec4(arr[0].c0.x, arr[1].c1.y, 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("st-select", VS_PASS, "struct S { vec3 c0; vec3 c1; };\nvoid main(){ S a = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); int i = int(gl_Color.r * 0.0) + 1; vec3 c = (i == 0) ? a.c0 : a.c1; gl_FragColor = vec4(c, 1.0); }\n", 0, 255, 0, 0);
    render("ns-decl-global-120", VS_PASS, "#version 120\nmat2x3 g;\nvoid main(){ gl_FragColor = vec4(0.5); }\n", 128, 128, 128, 0);
    render("ns-ctor-columns-120", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); gl_FragColor = vec4(m[0].x, m[1].y, 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("ns-transpose-120", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); mat3x2 t = transpose(m); gl_FragColor = vec4(t[0].x, t[0].y, t[2].y, 1.0); }\n", 255, 0, 255, 0);
    render("ns-outer-120", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = outerProduct(vec3(1.0,0.5,0.0), vec2(1.0,0.5)); gl_FragColor = vec4(m[0].x, m[1].x, m[1].y, 1.0); }\n", 255, 128, 64, 0);
    render("ns-compmult-120", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(1.0), vec3(0.5)); mat2x3 b = mat2x3(vec3(0.5), vec3(1.0)); mat2x3 c = matrixCompMult(a, b); gl_FragColor = vec4(c[0].x, c[1].y, 0.0, 1.0); }\n", 128, 128, 0, 0);
    render("ns-eq-120", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(1.0), vec3(0.5)); mat2x3 b = a; mat2x3 c = mat2x3(vec3(1.0), vec3(0.25)); gl_FragColor = vec4(float(a == b), float(a != c), 0.0, 1.0); }\n", 255, 255, 0, 0);
    render("ns-same-as-square-120", VS_PASS, "#version 120\nvoid main(){ mat2x2 a = mat2(1.0); mat3x3 b = mat3(1.0); mat4x4 c = mat4(1.0); gl_FragColor = vec4(a[0].x, b[1].y, c[3].w, 1.0); }\n", 255, 255, 255, 0);
    render("trx-c0", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ return M32(vec2(m.c0.x,m.c1.x),vec2(m.c0.y,m.c1.y),vec2(m.c0.z,m.c1.z)); }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c0.x, t.c0.y, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("trx-c1", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ return M32(vec2(m.c0.x,m.c1.x),vec2(m.c0.y,m.c1.y),vec2(m.c0.z,m.c1.z)); }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c1.x, t.c1.y, 0.0, 1.0); }\n", 64, 128, 0, 0);
    render("trx-c2", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ return M32(vec2(m.c0.x,m.c1.x),vec2(m.c0.y,m.c1.y),vec2(m.c0.z,m.c1.z)); }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("trv-A-members", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ M32 r; r.c0 = vec2(m.c0.x,m.c1.x); r.c1 = vec2(m.c0.y,m.c1.y); r.c2 = vec2(m.c0.z,m.c1.z); return r; }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("trv-B-locals", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ vec2 a = vec2(m.c0.x,m.c1.x); vec2 b = vec2(m.c0.y,m.c1.y); vec2 c = vec2(m.c0.z,m.c1.z); return M32(a,b,c); }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("trv-C-swz", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\nM32 tr(M23 m){ return M32(vec2(m.c0.x,m.c1.x),vec2(m.c0.y,m.c1.y),vec2(m.c0.z,m.c1.z)); }\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("trv-D-inline", VS_PASS, "struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };\n void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = M32(vec2(m.c0.x,m.c1.x),vec2(m.c0.y,m.c1.y),vec2(m.c0.z,m.c1.z)); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("trv-E-vec-only", VS_PASS, "void main(){ vec3 a = vec3(1.0,0.25,0.0); vec3 b = vec3(0.0,0.5,1.0); vec2 c2 = vec2(a.z, b.z); gl_FragColor = vec4(c2.x, c2.y, 0.0, 1.0); }\n", 0, 255, 0, 0);
    render("ns2-index-const", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.25,1.0)); gl_FragColor = vec4(m[0].x, m[0].y, m[1].z, 1.0); }\n", 255, 128, 255, 0);
    render("ns2-index-elem", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.25,1.0)); gl_FragColor = vec4(m[1][1], m[1][2], m[0][1], 1.0); }\n", 64, 255, 128, 0);
    render("ns2-index-dyn", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); int i = int(gl_Color.r * 0.0) + 1; gl_FragColor = vec4(m[i], 1.0); }\n", 0, 255, 0, 0);
    render("ns2-ctor-scalars", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(1.0, 0.5, 0.0, 0.0, 0.25, 1.0); gl_FragColor = vec4(m[0].x, m[0].y, m[1].z, 1.0); }\n", 255, 128, 255, 0);
    render("ns2-ctor-ints", VS_PASS, "#version 120\nvoid main(){ mat3x2 m = mat3x2(1, 0, 0, 1, 1, 1); gl_FragColor = vec4(m[0].x, m[1].y, m[2].x, 1.0); }\n", 255, 255, 255, 0);
    render("ns2-ctor-mixed", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec4(1.0,0.5,0.0,0.25), vec2(0.0,1.0)); gl_FragColor = vec4(m[0].y, m[1].x, m[1].z, 1.0); }\n", 128, 64, 255, 0);
    render("ns2-ctor-diag", VS_PASS, "#version 120\nvoid main(){ mat3x2 m = mat3x2(1.0); gl_FragColor = vec4(m[0].x, m[1].y, m[2].x, 1.0); }\n", 255, 255, 0, 0);
    render("ns2-ctor-from-mat", VS_PASS, "#version 120\nvoid main(){ mat2 s = mat2(1.0, 0.5, 0.25, 0.75); mat3x3 d = mat3x3(1.0); mat2x3 m = mat2x3(s); gl_FragColor = vec4(m[0].y, m[1].x, m[1].z, 1.0); }\n", 128, 64, 0, 0);
    render("ns2-mul-vec", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); vec3 r = m * vec2(1.0, 1.0); gl_FragColor = vec4(r, 1.0); }\n", 255, 128, 64, 0);
    render("ns2-vec-mul", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.25), vec3(0.0,1.0,0.5)); vec2 r = vec3(1.0, 0.0, 0.0) * m; gl_FragColor = vec4(r, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ns2-vec-mul-b", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.5,0.5,0.25), vec3(0.0,1.0,0.5)); vec2 r = vec3(0.0, 1.0, 1.0) * m; gl_FragColor = vec4(r, 0.0, 1.0); }\n", 191, 255, 0, 0);
    render("ns2-mul-scalar", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.5,1.0)); mat2x3 n = m * 0.5; gl_FragColor = vec4(n[0].x, n[0].y, n[1].z, 1.0); }\n", 128, 64, 128, 0);
    render("ns2-scalar-mul", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.5,1.0)); mat2x3 n = 0.5 * m; gl_FragColor = vec4(n[0].x, n[0].y, n[1].z, 1.0); }\n", 128, 64, 128, 0);
    render("ns2-add", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(0.25,0.0,0.0), vec3(0.0,0.5,0.0)); mat2x3 b = mat2x3(vec3(0.25,0.5,0.0), vec3(0.0,0.0,1.0)); mat2x3 c = a + b; gl_FragColor = vec4(c[0].x, c[0].y, c[1].z, 1.0); }\n", 128, 128, 255, 0);
    render("ns2-sub", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(1.0,1.0,0.0), vec3(0.0,0.5,1.0)); mat2x3 b = mat2x3(vec3(0.5,0.5,0.0), vec3(0.0,0.0,0.5)); mat2x3 c = a - b; gl_FragColor = vec4(c[0].x, c[0].y, c[1].z, 1.0); }\n", 128, 128, 128, 0);
    render("ns2-div-scalar", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.5,1.0)); mat2x3 c = a / 2.0; gl_FragColor = vec4(c[0].x, c[0].y, c[1].z, 1.0); }\n", 128, 64, 128, 0);
    render("ns2-mat-mat", VS_PASS, "#version 120\nvoid main(){ mat2x3 a = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); mat3x2 b = mat3x2(vec2(1.0,0.0), vec2(0.0,0.5), vec2(0.25,0.25)); mat3 c = a * b; gl_FragColor = vec4(c[0].x, c[1].y, c[2].y, 1.0); }\n", 255, 128, 64, 0);
    render("ns2-mat-mat-ns", VS_PASS, "#version 120\nvoid main(){ mat3x2 b = mat3x2(vec2(1.0,0.0), vec2(0.0,0.5), vec2(0.25,0.25)); mat2 s = mat2(1.0, 0.0, 0.0, 0.5); mat3x2 c = s * b; gl_FragColor = vec4(c[0].x, c[1].y, c[2].y, 1.0); }\n", 255, 64, 32, 0);
    render("ns2-compound", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.5,1.0)); m *= 0.5; m += mat2x3(0.25); gl_FragColor = vec4(m[0].x, m[0].y, m[1].z, 1.0); }\n", 191, 64, 128, 0);
    render("ns2-param-return", VS_PASS, "#version 120\nmat2x3 f(mat2x3 m, float k){ return m * k; }\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.5,0.0), vec3(0.0,0.5,1.0)); mat2x3 n = f(m, 0.5); gl_FragColor = vec4(n[0].x, n[0].y, n[1].z, 1.0); }\n", 128, 64, 128, 0);
    render("ns3-sel-vec", VS_PASS, "#version 120\nvoid main(){ vec3 a=vec3(1.0,0.0,0.0); vec3 b=vec3(0.0,1.0,0.0); int i = int(gl_Color.r * 0.0) + 1; gl_FragColor = vec4(i == 0 ? a : b, 1.0); }\n", 0, 255, 0, 0);
    render("ns3-sel-field", VS_PASS, "#version 120\nstruct S{vec3 c0; vec3 c1;};\nvoid main(){ S m = S(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); int i = int(gl_Color.r * 0.0) + 1; gl_FragColor = vec4(i == 0 ? m.c0 : m.c1, 1.0); }\n", 0, 255, 0, 0);
    render("ns3-dyn-simple", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); int i = 1; gl_FragColor = vec4(m[i], 1.0); }\n", 0, 255, 0, 0);
    render("ns4-transpose-operand", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec2 r = transpose(m) * vec3(1.0,0.5,0.25); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-call-operand", VS_PASS, "#version 120\nmat2x3 f(float k){ mat2x3 r = mat2x3(vec3(k,0.0,0.0), vec3(0.0,k,0.0)); return r; }\nvoid main(){ vec3 r = f(0.5) * vec2(1.0, 1.0); gl_FragColor = vec4(r, 1.0); }\n", 128, 128, 0, 0);
    render("hc-once", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ mat2x3 r = mk() * 2.0; gl_FragColor = vec4(r[1].x, cnt*0.25, 0.0, 1.0); }\n", 255, 64, 0, 0);
    render("hc-out", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ float o = 0.0; mat2x3 r = mk2(o) * 2.0; gl_FragColor = vec4(r[1].x, o, r[0].x, 1.0); }\n", 255, 128, 128, 0);
    render("hc-matvec", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ vec3 v = mk() * vec2(1.0, 1.0); gl_FragColor = vec4(v.x, cnt*0.25, 0.0, 1.0); }\n", 191, 64, 0, 0);
    render("hc-twice", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ mat2x3 r = mk() * 0.5 + mk() * 1.0; gl_FragColor = vec4(r[1].x, cnt*0.25, 0.0, 1.0); }\n", 191, 128, 0, 0);
    render("hc-index", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ vec3 v = mk()[1]; gl_FragColor = vec4(v.x, cnt*0.25, 0.0, 1.0); }\n", 128, 64, 0, 0);
    render("hc-transpose", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ mat3x2 t = transpose(mk()) * 2.0; gl_FragColor = vec4(t[2].y, cnt*0.25, t[1].x, 1.0); }\n", 255, 64, 128, 0);
    render("hc-ctor", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nmat2x3 mk2(out float o){ o = 0.5; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ mat2x3 r = mat2x3(mk()[0], mk()[1]) * 2.0; gl_FragColor = vec4(r[1].x, cnt*0.25, r[0].x, 1.0); }\n", 255, 128, 128, 0);
    render("nw-component", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[i].y = 0.5; gl_FragColor = vec4(m[1].y, m[1].x, m[0].y, 1.0); }\n", 128, 64, 64, 0);
    render("nw-swizzle", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[i].xz = vec2(1.0, 0.5); gl_FragColor = vec4(m[1].x, m[1].y, m[1].z, 1.0); }\n", 255, 64, 128, 0);
    render("nw-index2", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[i][2] = 0.75; gl_FragColor = vec4(m[1].z, m[1].x, m[0].z, 1.0); }\n", 191, 64, 64, 0);
    render("nw-compound", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[i].x += 0.5; gl_FragColor = vec4(m[1].x, m[0].x, m[1].y, 1.0); }\n", 191, 64, 64, 0);
    render("nw-value", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; float r = (m[i].x = 0.5); gl_FragColor = vec4(r, m[1].x, m[0].x, 1.0); }\n", 128, 128, 64, 0);
    render("nw-call-index", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[idx()] = vec3(0.5); gl_FragColor = vec4(m[1].x, cnt*0.25, m[0].x, 1.0); }\n", 128, 64, 64, 0);
    render("nw-call-index-comp", VS_PASS, "#version 120\nfloat cnt = 0.0;\nint idx(){ cnt += 1.0; return 1; }\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25), vec3(0.25)); int i = 1; m[idx()].z = 1.0; gl_FragColor = vec4(m[1].z, cnt*0.25, m[1].x, 1.0); }\n", 255, 64, 64, 0);
    render("hc-chain4", VS_PASS, "#version 120\nfloat cnt = 0.0;\nmat2x3 mk(){ cnt += 1.0; mat2x3 r = mat2x3(vec3(0.25), vec3(0.5)); return r; }\nvoid main(){ mat2x3 r = mk()*0.1 + mk()*0.1 + mk()*0.1 + mk()*0.1; gl_FragColor = vec4(r[1].x*1.25, 0.0, 0.0, 1.0); }\n", 64, 0, 0, 0);
    render("ns4-unary-vec-operand", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec3 r = m * (-vec2(-1.0,-0.5)); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-nested-call", VS_PASS, "#version 120\nmat2x3 f(float k){ mat2x3 r = mat2x3(vec3(k,0.0,0.0), vec3(0.0,k,0.0)); return r; }\nvoid main(){ vec2 r = transpose(f(0.5)) * vec3(1.0,1.0,1.0); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 128, 128, 0, 0);
    render("nv-varying-assign", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-index-assign", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m[0] = vec3(1.0,0.0,0.0); m[1] = vec3(0.0,0.5,0.25); }\n", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-matmul", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\nvarying mat2x3 m;\nvoid main(){ vec3 r = m * vec2(1.0, 1.0); gl_FragColor = vec4(r, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-4x3", "#version 120\nvarying mat4x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat4x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25), vec3(0.0), vec3(0.25,0.25,0.25)); }\n", "#version 120\nvarying mat4x3 m;\nvoid main(){ gl_FragColor = vec4(m[3].x, m[1].y, m[1].z, 1.0); }\n", 64, 128, 64, 0);
    render("nv-varying-two-decl", "#version 120\nvarying mat3x2 a, b;\nvoid main(){ gl_Position = ftransform(); a = mat3x2(vec2(1.0,0.0), vec2(0.0,0.5), vec2(0.0,0.0)); b = a * 0.5; }\n", "#version 120\nvarying mat3x2 a, b;\nvoid main(){ gl_FragColor = vec4(a[0].x, a[1].y, b[1].y, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-line-numbers", "#version 120\nvarying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\nvarying\nmat2x3\nm;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-attribute-compile", "#version 120\nattribute mat2x3 m;\nvarying vec3 c;\nvoid main(){ gl_Position = ftransform(); c = m * vec2(1.0, 1.0); }\n", "#version 120\nvarying vec3 c;\nvoid main(){ gl_FragColor = vec4(c, 1.0); }\n", 0, 0, 0, 0);
    render("nd-write", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; m[i] = vec3(1.0,0.5,0.25); gl_FragColor = vec4(m[1], 1.0); }\n", 255, 128, 64, 0);
    render("nd-write-other-column-kept", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.25,0.0,0.0), vec3(0.0)); int i = 1; m[i] = vec3(1.0,0.5,0.0); gl_FragColor = vec4(m[0].x, m[1].x, m[1].y, 1.0); }\n", 64, 255, 128, 0);
    render("nd-compound-add", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.5,0.25,0.0), vec3(0.25)); int i = 0; m[i] += vec3(0.25,0.25,0.5); gl_FragColor = vec4(m[0], 1.0); }\n", 191, 128, 128, 0);
    render("nd-compound-mul", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.25,0.125,0.5)); int i = 1; m[i] *= 2.0; gl_FragColor = vec4(m[1], 1.0); }\n", 128, 64, 255, 0);
    render("nd-write-value", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; vec3 r = (m[i] = vec3(0.5,0.25,1.0)); gl_FragColor = vec4(r, 1.0); }\n", 128, 64, 255, 0);
    render("nd-write-4x3", VS_PASS, "#version 120\nvoid main(){ mat4x3 m = mat4x3(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0)); int i = 3; m[i] = vec3(1.0,0.5,0.25); gl_FragColor = vec4(m[3], 1.0); }\n", 255, 128, 64, 0);
    render("ndx-loop-const", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); for (int j = 0; j < 2; j++) { m[j] = vec3(0.5); } gl_FragColor = vec4(m[0].x, m[1].x, 0.0, 1.0); }\n", 128, 128, 0, 0);
    render("ndx-conv", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; m[i] = vec3(float(i)); gl_FragColor = vec4(m[1].x, m[0].x, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ndx-binary", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; m[i] = vec3(0.5) * 0.5; gl_FragColor = vec4(m[1].x, m[0].x, 0.0, 1.0); }\n", 64, 0, 0, 0);
    render("ndx-add-float", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); float f = 0.5; int i = 1; m[i] = vec3(f + 0.25); gl_FragColor = vec4(m[1].x, m[0].x, 0.0, 1.0); }\n", 191, 0, 0, 0);
    render("ndy-a", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; m[i] = vec3(float(i) + 1.0); gl_FragColor = vec4(m[1].x*0.5, m[0].x, 0.0, 1.0); }\n", 255, 0, 0, 0);
    render("ndy-b", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; m[i] = vec3(float(i)) * 0.5; gl_FragColor = vec4(m[1].x, m[0].x, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("ndy-c", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); int i = 1; float f = 1.0; m[i] = vec3(f + 1.0) * 0.25; gl_FragColor = vec4(m[1].x, m[0].x, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("nd-write-loop", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(0.0), vec3(0.0)); for (int j = 0; j < 2; j++) { m[j] = vec3(float(j) + 1.0) * 0.5; } gl_FragColor = vec4(m[0].x, m[1].x, 0.0, 1.0); }\n", 128, 255, 0, 0);
    render("nv-varying-invariant", "#version 120\ninvariant varying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\ninvariant varying mat2x3 m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-centroid", "#version 120\ncentroid varying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\ncentroid varying mat2x3 m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-invariant-centroid", "#version 120\ninvariant centroid varying mat2x3 m;\nvoid main(){ gl_Position = ftransform(); m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); }\n", "#version 120\ninvariant centroid varying mat2x3 m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[1].z, 1.0); }\n", 255, 128, 64, 0);
    render("nv-varying-array", "#version 120\nvarying mat2x3 m[2];\nvoid main(){ gl_Position = ftransform(); m[0] = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); m[1] = mat2x3(vec3(0.25,0.0,0.0), vec3(0.0,0.0,1.0)); }\n", "#version 120\nvarying mat2x3 m[2];\nvoid main(){ gl_FragColor = vec4(m[0][0].x, m[0][1].y, m[1][1].z, 1.0); }\n", 255, 128, 255, 0);
    render("nv-varying-array-matmul", "#version 120\nvarying mat2x3 m[2];\nvoid main(){ gl_Position = ftransform(); m[0] = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,0.5,0.25)); m[1] = mat2x3(vec3(0.0,0.0,0.0), vec3(0.0,0.25,0.0)); }\n", "#version 120\nvarying mat2x3 m[2];\nvoid main(){ vec3 r = m[0] * vec2(1.0,1.0) + m[1] * vec2(0.0,1.0); gl_FragColor = vec4(r, 1.0); }\n", 255, 191, 64, 0);
    render("ns4x-stock-index-neg-const", VS_PASS, "#version 120\nvoid main(){ float y = (-vec2(-1.0,-0.5))[1]; gl_FragColor = vec4(y, 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("ns4x-stock-index-const", VS_PASS, "#version 120\nvoid main(){ float y = (vec2(1.0,0.5))[1]; gl_FragColor = vec4(y, 0.0, 0.0, 1.0); }\n", 128, 0, 0, 0);
    render("ns4x-plain-neg-const", VS_PASS, "#version 120\nvoid main(){ vec2 r = -vec2(-1.0,-0.5); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4x-plain-mul-neg-const", VS_PASS, "#version 120\nvoid main(){ vec2 a = vec2(1.0,1.0); vec2 r = a * (-vec2(-1.0,-0.5)); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4x-mat3-neg-const", VS_PASS, "#version 120\nvoid main(){ mat3 m = mat3(1.0); vec3 r = m * (-vec3(-1.0,-0.5,0.0)); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-ctor-vars", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec2 v = vec2(1.0,0.5); vec3 r = m * vec2(v.x, v.y); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-neg-ctor-plain", VS_PASS, "#version 120\nvoid main(){ vec2 v = vec2(-1.0,-0.5); vec2 r = -vec2(v.x, v.y); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-neg-ctor-m", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec2 v = vec2(-1.0,-0.5); vec3 r = m * (-vec2(v.x, v.y)); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-unary-var", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec2 v = vec2(-1.0,-0.5); vec3 r = m * (-v); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-unary-const", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec3 r = m * vec2(1.0,0.5); gl_FragColor = vec4(r.x, r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-unary-neg-const", VS_PASS, "#version 120\nvoid main(){ mat2x3 m = mat2x3(vec3(1.0,0.0,0.0), vec3(0.0,1.0,0.0)); vec3 r = m * vec2(-1.0,-0.5); gl_FragColor = vec4(-r.x, -r.y, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("ns4-outer-times", VS_PASS, "#version 120\nvoid main(){ vec3 r = outerProduct(vec3(1.0,0.5,0.0), vec2(1.0,0.5)) * vec2(1.0, 1.0); gl_FragColor = vec4(r.x, r.y, r.z, 1.0); }\n", 255, 191, 0, 0);
    render("invariant-120", VS_PASS, "#version 120\ninvariant gl_FragColor;\nvoid main(){ gl_FragColor = vec4(1.0, 0.5, 0.0, 1.0); }\n", 255, 128, 0, 0);
    render("transpose-mat3-120", VS_PASS, "#version 120\nvoid main(){ mat3 m = mat3(1.0,2.0,3.0, 4.0,5.0,6.0, 7.0,8.0,9.0); mat3 t = transpose(m); gl_FragColor = vec4(t[0][1] / 8.0, t[2][0] / 8.0, t[1][2] / 8.0, 1.0); }\n", 128, 96, 255, 0);
    render("transpose-mat4-120", VS_PASS, "#version 120\nvoid main(){ mat4 m = mat4(1.0); m[3][0] = 0.5; m[0][3] = 0.25; mat4 t = transpose(m); gl_FragColor = vec4(t[0][3], t[3][0], t[1][1], 1.0); }\n", 128, 64, 255, 0);
    render("outerProduct-vec3-120", VS_PASS, "#version 120\nvoid main(){ mat3 m = outerProduct(vec3(1.0,0.5,0.25) * gl_Color.x, vec3(0.5,1.0,0.0)); gl_FragColor = vec4(m[0][0], m[1][1], m[0][2], 1.0); }\n", 128, 128, 32, 0);
    render("outerProduct-vec4-120", VS_PASS, "#version 120\nvoid main(){ mat4 m = outerProduct(vec4(1.0,0.5,0.25,0.125) * gl_Color.x, vec4(0.5,1.0,0.0,0.25)); gl_FragColor = vec4(m[0][0], m[3][3], m[3][0], 1.0); }\n", 128, 8, 64, 0);
    render("transpose-110-must-fail", VS_PASS, "void main(){ mat2 m = mat2(1.0); mat2 t = transpose(m); gl_FragColor = vec4(1.0); }\n", 0, 0, 0, 0);
    render("op3-user-110", VS_PASS, "mat3 op(vec3 c, vec3 r){return mat3(c*r[0],c*r[1],c*r[2]);}\nvoid main(){ mat3 m = op(vec3(1.0,0.5,0.25), vec3(0.5,1.0,0.0)); gl_FragColor = vec4(m[0][0], m[1][1], m[0][2], 1.0); }\n", 128, 128, 32, 0);
    render("op3-inline-110", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); mat3 m = mat3(c*r[0],c*r[1],c*r[2]); gl_FragColor = vec4(m[0][0], m[1][1], m[0][2], 1.0); }\n", 128, 128, 32, 0);
    render("op3-vec-110", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r[0]; vec3 b = c*r[1]; gl_FragColor = vec4(a.x, b.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("v3-rx", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r.x; gl_FragColor = vec4(a.x, a.y, a.z, 1.0); }\n", 128, 64, 32, 0);
    render("v3-mul", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; gl_FragColor = vec4(a.x, a.y, a.z, 1.0); }\n", 128, 64, 32, 0);
    render("v3-xyz-id", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); gl_FragColor = vec4(c.x, c.y, c.z, 1.0); }\n", 255, 128, 64, 0);
    render("q1-float-s", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); float s = r[0]; vec3 a = c*s; gl_FragColor = vec4(a.x, a.y, a.z, 1.0); }\n", 128, 64, 32, 0);
    render("q2-idx0-only", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r[0]; gl_FragColor = vec4(a.x, a.y, a.z, 1.0); }\n", 128, 64, 32, 0);
    render("q3-idx1-only", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r[1]; gl_FragColor = vec4(a.x, a.y, a.z, 1.0); }\n", 255, 128, 64, 0);
    render("q4-two-vecs", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r.x; vec3 b = c*r.y; gl_FragColor = vec4(a.x, b.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q5-two-idx", VS_PASS, "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r[0]; vec3 b = c*r[1]; gl_FragColor = vec4(a.x, a.y, b.y, 1.0); }\n", 128, 64, 128, 0);
    render("q6-dyn-c", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25)*gl_Color.x; vec3 r = vec3(0.5,1.0,0.0); vec3 a = c*r.x; vec3 b = c*r.y; gl_FragColor = vec4(a.x, b.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q7-dyn-all", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25)*gl_Color.x; vec3 r = vec3(0.5,1.0,0.0)*gl_Color.x; vec3 a = c*r.x; vec3 b = c*r.y; gl_FragColor = vec4(a.x, b.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q8-xy", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; vec3 b = c*1.0; gl_FragColor = vec4(a.x, b.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q9-two-only", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; vec3 b = c*1.0; gl_FragColor = vec4(a.x, b.y, 0.0, 1.0); }\n", 128, 128, 0, 0);
    /* #318: constant vec3 values with different output scales merged into one MAD (mixed-scale lanes); expected values are c*scale per selected lane */
    render("q318-f2-aax", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; gl_FragColor = vec4(a.x, a.x, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q318-f6-zxy", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; vec3 b = c*1.0; gl_FragColor = vec4(a.z, a.x, b.y, 1.0); }\n", 32, 128, 128, 0);
    render("q318-f10-zyx", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; vec3 b = c*1.0; gl_FragColor = vec4(a.z, b.y, a.x, 1.0); }\n", 32, 128, 128, 0);
    render("q318-e11-cy", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(1.0,0.5,0.25); vec3 a = c*0.5; gl_FragColor = vec4(a.x, c.y, a.z, 1.0); }\n", 128, 128, 32, 0);
    render("q318-r38-pow2", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(0.5,2.0,0.125); vec3 a = c*0.5; vec3 b = c*0.5; gl_FragColor = vec4(b.x, b.z, a.y, 1.0); }\n", 64, 16, 255, 0);
    render("q320-r7", "void main(){ gl_Position=ftransform(); gl_FrontColor=gl_Color; }\n", "void main(){ vec3 c = vec3(0.25,0.0,0.5); vec3 a = c*0.6; vec3 b = c*2.0; gl_FragColor = vec4(b.y, a.x, a.z, 1.0); }\n", 0, 38, 77, 0);
    render("transpose-120", VS_PASS, "#version 120\nvoid main(){ mat2 m = mat2(1.0, 2.0, 3.0, 4.0); mat2 t = transpose(m); gl_FragColor = vec4(t[0][1] * 0.25, t[1][0] * 0.25, 0.0, 1.0); }\n", 191, 128, 0, 0);
    render("lowp-ignored-no", VS_PASS, "void main(){ gl_FragColor = vec4(gl_Color.rgb, 1.0); }\n", 255, 255, 255, 0);
    printf("DONE\n");
}
static void display(void) { static int done; if (!done) { done = 1; runtests(); exit(0); } }
int main(int argc, char **argv) {
    if (argc > 1) only_filter = argv[1];
    setvbuf(stdout, NULL, _IONBF, 0);
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH); glutInitWindowSize(64, 64); win = glutCreateWindow("glsl_probe");
    glutDisplayFunc(display); glutMainLoop(); return 0;
}
