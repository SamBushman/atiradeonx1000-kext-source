/* nsu_probe.c - uniform side of the non-square matrix support (tiger-opengl2-backport #15): locations, reflection and the
 * glUniformMatrix{2x3,3x2,2x4,4x2,3x4,4x3}fv entry points, checked by rendering the uploaded matrix.
 * Build on the G5: gcc -o nsu_probe nsu_probe.c -framework OpenGL -framework GLUT        Run from a GUI session. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
typedef char GLch;
typedef void (*MatFn)(GLint, GLsizei, GLboolean, const GLfloat *);
static const char *VS = "void main(){ gl_Position = ftransform(); }\n";
static GLuint build(const char *fs) {
    GLuint v = glCreateShader(GL_VERTEX_SHADER), f = glCreateShader(GL_FRAGMENT_SHADER), p = glCreateProgram(); GLint st = 0, len = 0; char log[1024];
    const char *vs = VS; glShaderSource(v, 1, (const GLch **)&vs, NULL); glCompileShader(v);
    glShaderSource(f, 1, (const GLch **)&fs, NULL); glCompileShader(f); glGetShaderiv(f, GL_COMPILE_STATUS, &st);
    if (!st) { glGetShaderInfoLog(f, sizeof(log) - 1, &len, log); printf("  FS compile FAILED: %s\n", log); return 0; }
    glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &st);
    if (!st) { glGetProgramInfoLog(p, sizeof(log) - 1, &len, log); printf("  link FAILED: %s\n", log); return 0; }
    return p;
}
static void px(const char *tag, int er, int eg, int eb) {
    unsigned char c[4] = {7,7,7,7};
    glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,1); glVertex2f(-1,1); glEnd(); glFinish();
    glReadBuffer(GL_BACK); glReadPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, c);
    printf("  RESULT %s: pixel %u,%u,%u expect %d,%d,%d %s (glGetError 0x%04x)\n", tag, c[0], c[1], c[2], er, eg, eb,
           (abs(c[0]-er) <= 2 && abs(c[1]-eg) <= 2 && abs(c[2]-eb) <= 2) ? "OK" : "WRONG", glGetError());
}
static void dump(GLuint p) {
    GLint n = 0, i; glGetProgramiv(p, GL_ACTIVE_UNIFORMS, &n); printf("  active uniforms: %d\n", n);
    for (i = 0; i < n; i++) { char nm[64]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveUniform(p, i, sizeof(nm), &l, &sz, &ty, nm);
        printf("    #%d '%s' size %d type 0x%04x location %d\n", i, nm, sz, ty, glGetUniformLocation(p, nm)); }
}
/* one matrix shape: the shader reads three entries of column 1 (rows 0..2 or fewer), the program sets a known matrix */
static void shape(const char *name, int c, int r, const char *entry, const char *fn) {
    char fs[512]; GLuint p; GLint loc; float v[16]; int i; MatFn f; char tag[64];
    snprintf(fs, sizeof(fs), "#version 120\nuniform mat%dx%d m;\nvoid main(){ gl_FragColor = vec4(m[0].x, m[1].y, m[%d].%s, 1.0); }\n", c, r, c - 1, r > 2 ? "z" : "y");
    printf("[%s]\n", name); p = build(fs); if (!p) { printf("  RESULT %s: build failed\n", name); return; }
    glUseProgram(p); dump(p);
    loc = glGetUniformLocation(p, "m");
    {   char cn[32]; GLint cnt = 0, k, found = 0; GLenum want = 0x8B65 + (c - 2) * 2 + (r < c ? r - 2 : r - 3);
        snprintf(cn, sizeof(cn), "m._bk%dc1", c); printf("  glGetUniformLocation(m) = %d  (%s = %d)\n", loc, cn, glGetUniformLocation(p, cn));
        glGetProgramiv(p, GL_ACTIVE_UNIFORMS, &cnt);
        for (k = 0; k < cnt; k++) { char nm[64]; GLsizei l = 0; GLint sz = 0; GLenum ty = 0; glGetActiveUniform(p, k, sizeof(nm), &l, &sz, &ty, nm); if (!strcmp(nm, "m")) found = (ty == want); }
        printf("  RESULT %s-reported-type: %s (want 0x%04x, %d active uniform(s))\n", name, found ? "OK" : "WRONG", want, cnt); }
    /* column-major: column k holds 0.25*(k+1) .. in each row slot: value = (k*r + row + 1) / (c*r) */
    for (i = 0; i < c * r; i++) v[i] = (float)(i + 1) / (float)(c * r);
    f = (MatFn)dlsym(RTLD_DEFAULT, fn); if (!f) { printf("  RESULT %s: %s not exported\n", name, fn); return; }
    f(loc, 1, GL_FALSE, v);
    snprintf(tag, sizeof(tag), "%s-set", name);
    {   /* m[0].x = v[0], m[1].y = v[r+1], m[c-1].(z|y) = v[(c-1)*r + (r>2?2:1)] */
        float a = v[0], b = v[r + 1], d = v[(c - 1) * r + (r > 2 ? 2 : 1)]; px(tag, (int)(a * 255 + 0.5f), (int)(b * 255 + 0.5f), (int)(d * 255 + 0.5f)); }
    /* transpose = GL_TRUE: the array is row-major (r columns of c values) */
    { float t[16]; int row, col; for (row = 0; row < r; row++) for (col = 0; col < c; col++) t[row * c + col] = v[col * r + row];
      f(loc, 1, GL_TRUE, t); snprintf(tag, sizeof(tag), "%s-transpose", name);
      px(tag, (int)(v[0] * 255 + 0.5f), (int)(v[r + 1] * 255 + 0.5f), (int)(v[(c - 1) * r + (r > 2 ? 2 : 1)] * 255 + 0.5f)); }
    glUseProgram(0);
}
/* control: an ordinary structure uniform (what a non-square matrix uniform is lowered to) */
static void structctl(void) {
    GLuint p; GLint a, b;
    printf("[struct-uniform-control]\n");
    p = build("struct S { vec3 c0; vec3 c1; };\nuniform S m;\nvoid main(){ gl_FragColor = vec4(m.c0.x, m.c1.y, m.c1.z, 1.0); }\n"); if (!p) return;
    glUseProgram(p); dump(p); a = glGetUniformLocation(p, "m.c0"); b = glGetUniformLocation(p, "m.c1");
    printf("  m = %d, m._bk3c0 = %d, m._bk3c1 = %d\n", glGetUniformLocation(p, "m"), a, b);
    if (a >= 0 && b >= 0) { glUniform3f(a, 0.5f, 0, 0); glUniform3f(b, 0, 0.25f, 1.0f); px("struct-uniform-set", 128, 64, 255); }
    glUseProgram(0);
}
static void plainctl(void) {
    GLuint p;
    printf("[plain-uniform-control]\n");
    p = build("uniform vec3 v; uniform float f[2]; uniform mat3 q;\nvoid main(){ gl_FragColor = vec4(v.x + f[0] + q[0].x, v.y + f[1], v.z, 1.0); }\n"); if (!p) return;
    glUseProgram(p); dump(p); glUseProgram(0);
    printf("[struct-uniform-control-2]\n");
    p = build("struct S { vec3 c0; vec3 c1; };\nuniform S m;\nuniform vec3 v;\nvoid main(){ gl_FragColor = vec4(m.c0 + m.c1 + v, 1.0); }\n"); if (!p) return;
    glUseProgram(p); dump(p); glUseProgram(0);
}
/* an array of non-square matrices: element i of the array occupies columns m[i].c0, m[i].c1 */
static void arrayctl(void) {
    GLuint p; GLint loc; float v[12]; int i; MatFn f;
    printf("[struct-array-control]\n");
    p = build("struct S { vec3 c0; vec3 c1; };\nuniform S m[2];\nvoid main(){ gl_FragColor = vec4(m[1].c1.x, m[0].c0.y, m[1].c0.z, 1.0); }\n");
    if (p) { glUseProgram(p); dump(p); glUseProgram(0); }
    printf("[mat2x3-array]\n");
    p = build("#version 120\nuniform mat2x3 m[2];\nvoid main(){ gl_FragColor = vec4(m[1][1].x, m[0][0].y, m[1][0].z, 1.0); }\n"); if (!p) { printf("  RESULT mat2x3-array: build failed\n"); return; }
    glUseProgram(p); dump(p); loc = glGetUniformLocation(p, "m"); printf("  glGetUniformLocation(m) = %d\n", loc);
    for (i = 0; i < 12; i++) v[i] = (float)(i + 1) / 12.0f;
    f = (MatFn)dlsym(RTLD_DEFAULT, "glUniformMatrix2x3fv"); if (!f || loc < 0) { printf("  RESULT mat2x3-array: no entry point or location\n"); return; }
    f(loc, 2, GL_FALSE, v);
    /* m[1] = v[6..11]: column 1 = v[9..11]; m[0] column 0 = v[0..2]; m[1] column 0 = v[6..8] */
    px("mat2x3-array-set", (int)(v[9] * 255 + 0.5f), (int)(v[1] * 255 + 0.5f), (int)(v[8] * 255 + 0.5f));
    glUseProgram(0);
}
/* a non-square matrix attribute: glBindAttribLocation / glGetAttribLocation of the matrix name, glGetActiveAttrib, and the values set per column */
static void attribs(int bindIt) {
    const char *vs = "#version 120\nattribute mat2x3 m;\nvarying vec3 c;\nvoid main(){ gl_Position = ftransform(); c = m * vec2(1.0, 1.0); }\n";
    const char *fs = "#version 120\nvarying vec3 c;\nvoid main(){ gl_FragColor = vec4(c, 1.0); }\n";
    GLuint v = glCreateShader(GL_VERTEX_SHADER), f = glCreateShader(GL_FRAGMENT_SHADER), p = glCreateProgram(); GLint st = 0, n = 0, i, loc; char log[1024]; GLsizei len = 0;
    const char *tag = bindIt ? "mat2x3-attrib-bound" : "mat2x3-attrib-auto";
    glShaderSource(v, 1, (const GLch **)&vs, NULL); glCompileShader(v); glGetShaderiv(v, GL_COMPILE_STATUS, &st);
    if (!st) { glGetShaderInfoLog(v, sizeof(log) - 1, &len, log); printf("  RESULT %s: VS compile FAILED: %s\n", tag, log); return; }
    glShaderSource(f, 1, (const GLch **)&fs, NULL); glCompileShader(f);
    glAttachShader(p, v); glAttachShader(p, f);
    if (bindIt) glBindAttribLocation(p, 3, "m");
    glLinkProgram(p); glGetProgramiv(p, GL_LINK_STATUS, &st);
    if (!st) { glGetProgramInfoLog(p, sizeof(log) - 1, &len, log); printf("  RESULT %s: link FAILED: %s\n", tag, log); return; }
    glUseProgram(p);
    glGetProgramiv(p, GL_ACTIVE_ATTRIBUTES, &n);
    for (i = 0; i < n; i++) { char nm[64]; GLint sz = 0; GLenum ty = 0; len = 0; glGetActiveAttrib(p, i, sizeof(nm), &len, &sz, &ty, nm); printf("    attrib #%d '%s' size %d type 0x%04x location %d\n", i, nm, sz, ty, glGetAttribLocation(p, nm)); }
    loc = glGetAttribLocation(p, "m");
    printf("  glGetAttribLocation(m) = %d, active attributes %d (0x8b65 = FLOAT_MAT2x3)\n", loc, n);
    if (loc < 0) { printf("  RESULT %s: no location\n", tag); return; }
    if (bindIt && loc != 3) { printf("  RESULT %s: bound at 3 but located at %d WRONG\n", tag, loc); return; }
    glVertexAttrib3f(loc, 1.0f, 0.0f, 0.0f); glVertexAttrib3f(loc + 1, 0.0f, 0.5f, 0.25f);
    px(tag, 255, 128, 64);
    glUseProgram(0);
}
static void display(void) {
    static int done = 0; if (done) return; done = 1;
    printf("GL_VERSION %s | RENDERER %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));
    glViewport(0, 0, 64, 64); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    plainctl();
    arrayctl();
    structctl();
    attribs(1);
    attribs(0);
    shape("mat2x3", 2, 3, "", "glUniformMatrix2x3fv");
    shape("mat3x2", 3, 2, "", "glUniformMatrix3x2fv");
    shape("mat2x4", 2, 4, "", "glUniformMatrix2x4fv");
    shape("mat4x2", 4, 2, "", "glUniformMatrix4x2fv");
    shape("mat3x4", 3, 4, "", "glUniformMatrix3x4fv");
    shape("mat4x3", 4, 3, "", "glUniformMatrix4x3fv");
    printf("DONE\n"); fflush(stdout); exit(0);
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    glutInit(&argc, argv); glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH); glutInitWindowSize(64, 64); glutCreateWindow("nsu_probe");
    glutDisplayFunc(display); glutMainLoop(); return 0;
}
