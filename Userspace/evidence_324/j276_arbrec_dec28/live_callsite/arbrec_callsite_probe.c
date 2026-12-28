/* arbrec_callsite_probe.c - fork G, Dec 28: compile ARB vertex+fragment programs so the driver's arbEmitRecord{1,2,3}Src_op* slots run, with a pause so gdb can attach and set raw-address breakpoints (see Userspace/evidence_324/j276_arbrec_dec28/gdb_callsite_recipe.md). Prints PID and the slide of the ATIRadeonX1000GLDriver bundle, sleeps 60 s, then compiles. NOT RUN.
 * build: cc -std=gnu99 -o arbrec_probe arbrec_callsite_probe.c -framework OpenGL -framework ApplicationServices */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <mach-o/dyld.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>

static GLuint last_id;
static void prog(GLenum target, const char *src) {
    GLuint id; glGenProgramsARB(1, &id); glBindProgramARB(target, id);
    glProgramStringARB(target, GL_PROGRAM_FORMAT_ASCII_ARB, (GLsizei)strlen(src), src);
    GLint pos = -1; glGetIntegerv(GL_PROGRAM_ERROR_POSITION_ARB, &pos);
    last_id = id;
    printf("program target 0x%x: error position %d, glError 0x%x\n", target, pos, glGetError());
}
static void report_slide(void) {
    for (unsigned i = 0; i < _dyld_image_count(); i++) {
        const char *n = _dyld_get_image_name(i);
        if (n && strstr(n, "ATIRadeonX1000GLDriver")) printf("driver image %s slide 0x%lx header %p\n", n, (long)_dyld_get_image_vmaddr_slide(i), (void *)_dyld_get_image_header(i));
    }
}
int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    CGLPixelFormatObj pf; GLint npix = 0;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix) { fprintf(stderr, "FAIL pf\n"); return 1; }
    CGLContextObj ctx = NULL; if (CGLCreateContext(pf, NULL, &ctx)) return 1;
    CGLPBufferObj pb = NULL; if (CGLCreatePBuffer(16, 16, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) return 1;
    if (CGLSetCurrentContext(ctx) || CGLSetPBuffer(ctx, pb, 0, 0, 0)) return 1;
    printf("pid %d\n", getpid()); report_slide();
    printf("sleeping 60 s: attach gdb now (gdb -p %d)\n", getpid()); sleep(60);
    prog(GL_VERTEX_PROGRAM_ARB, "!!ARBvp1.0\nTEMP t;\nMOV t, vertex.position;\nADD t, t, vertex.color;\nMUL t, t, program.local[0];\nMAD t, t, program.local[1], program.local[2];\nDP4 result.position.x, t, state.matrix.mvp.row[0];\nDP4 result.position.y, t, state.matrix.mvp.row[1];\nDP4 result.position.z, t, state.matrix.mvp.row[2];\nDP4 result.position.w, t, state.matrix.mvp.row[3];\nMIN t, t, program.local[3];\nMAX t, t, program.local[4];\nSLT t, t, program.local[5];\nSGE t, t, program.local[6];\nRCP t.x, t.x;\nRSQ t.y, t.y;\nEX2 t.z, t.z;\nLG2 t.w, t.w;\nPOW t.x, t.x, t.y;\nDST t, t, t;\nFRC t, t;\nFLR t, t;\nMOV result.color, t;\nEND\n");
    prog(GL_FRAGMENT_PROGRAM_ARB, "!!ARBfp1.0\nTEMP t, u;\nMOV t, fragment.color;\nADD t, t, program.local[0];\nMUL t, t, program.local[1];\nMAD t, t, program.local[2], program.local[3];\nDP3 u.x, t, t;\nDP4 u.y, t, t;\nMIN t, t, u;\nMAX t, t, u;\nSLT t, t, u;\nSGE t, t, u;\nCMP t, t, u, t;\nLRP t, u, t, u;\nRCP t.x, u.x;\nRSQ t.y, u.y;\nEX2 t.z, u.z;\nLG2 t.w, u.w;\nPOW t.x, t.x, t.y;\nFRC t, t;\nFLR t, t;\nTEX u, fragment.texcoord[0], texture[0], 2D;\nMOV result.color, t;\nEND\n");
    /* bind + enable both programs and draw: the driver compiles/emits the program at validate/draw time */
    GLuint fp = last_id; GLuint vp; glGenProgramsARB(0, &vp);
    glEnable(GL_FRAGMENT_PROGRAM_ARB); glEnable(GL_VERTEX_PROGRAM_ARB);
    for (int i = 0; i < 7; i++) { glProgramLocalParameter4fARB(GL_VERTEX_PROGRAM_ARB, i, 1, 0.5f, 0.25f, 1); glProgramLocalParameter4fARB(GL_FRAGMENT_PROGRAM_ARB, i, 1, 0.5f, 0.25f, 1); }
    static const float verts[] = {-1,-1, 1,-1, 1,1, -1,1};
    glViewport(0, 0, 16, 16); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glVertexPointer(2, GL_FLOAT, 0, verts); glEnableClientState(GL_VERTEX_ARRAY);
    glBindProgramARB(GL_FRAGMENT_PROGRAM_ARB, fp);
    glDrawArrays(GL_QUADS, 0, 4);
    glDisable(GL_FRAGMENT_PROGRAM_ARB); glDisable(GL_VERTEX_PROGRAM_ARB);
    {   /* also a GLSL program with arithmetic, drawn */
        const char *vs = "#version 110\nvarying vec4 c;\nvoid main(){ c = gl_Color * 2.0 + gl_Vertex; gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex; }\n";
        const char *fs = "#version 110\nvarying vec4 c;\nuniform vec4 u;\nvoid main(){ vec4 t = c * u + c; t = min(t, u); t = max(t, c); gl_FragColor = vec4(dot(t, c), t.y / (1.0 + t.x * t.x), pow(abs(t.z) + 0.5, 2.0), sqrt(abs(t.w))); }\n";
        GLhandleARB v = glCreateShaderObjectARB(GL_VERTEX_SHADER_ARB), f = glCreateShaderObjectARB(GL_FRAGMENT_SHADER_ARB);
        glShaderSourceARB(v, 1, &vs, NULL); glCompileShaderARB(v); glShaderSourceARB(f, 1, &fs, NULL); glCompileShaderARB(f);
        GLhandleARB p = glCreateProgramObjectARB(); glAttachObjectARB(p, v); glAttachObjectARB(p, f); glLinkProgramARB(p);
        GLint ok = 0; glGetObjectParameterivARB(p, GL_OBJECT_LINK_STATUS_ARB, &ok); printf("glsl link ok=%d\n", ok);
        glUseProgramObjectARB(p); glUniform4fARB(glGetUniformLocationARB(p, "u"), 1, 2, 3, 4);
        glDrawArrays(GL_QUADS, 0, 4); glFinish(); glUseProgramObjectARB(0);
    }
    {   /* fixed-function state that the driver may implement with generated vertex programs (ffvp builder) */
        static const float nrm[] = {0,0,1, 0,0,1, 0,0,1, 0,0,1};
        static const float col[] = {1,0,0,1, 0,1,0,1, 0,0,1,1, 1,1,1,1};
        static const float tc[] = {0,0, 1,0, 1,1, 0,1};
        glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT, 0, nrm);
        glEnableClientState(GL_COLOR_ARRAY); glColorPointer(4, GL_FLOAT, 0, col);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2, GL_FLOAT, 0, tc);
        for (int pass = 0; pass < 6; pass++) {
            glEnable(GL_LIGHTING); glEnable(GL_NORMALIZE); glEnable(GL_COLOR_MATERIAL);
            glEnable(GL_LIGHT0); if (pass > 0) glEnable(GL_LIGHT1); if (pass > 1) glEnable(GL_LIGHT2);
            GLfloat pos[4] = {0.3f, 0.4f, 1.0f, pass & 1 ? 0.0f : 1.0f}; glLightfv(GL_LIGHT0, GL_POSITION, pos);
            if (pass > 1) { GLfloat sd[3] = {0,0,-1}; glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, sd); glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 45.0f); }
            glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, pass > 2); glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, pass > 3);
            if (pass > 0) { glEnable(GL_FOG); glFogi(GL_FOG_MODE, pass == 1 ? GL_LINEAR : pass == 2 ? GL_EXP : GL_EXP2); glFogf(GL_FOG_DENSITY, 0.5f); }
            if (pass > 1) { glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T); glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, pass & 1 ? GL_OBJECT_LINEAR : GL_EYE_LINEAR); glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP); }
            glEnable(GL_TEXTURE_2D); glEnable(GL_CLIP_PLANE0); { GLdouble cp[4] = {0,1,0,2}; glClipPlane(GL_CLIP_PLANE0, cp); }
            glDrawArrays(GL_QUADS, 0, 4); glFinish();
        }
        glDisable(GL_LIGHTING); glDisable(GL_FOG); glDisable(GL_TEXTURE_GEN_S); glDisable(GL_TEXTURE_GEN_T);
    }
    glFinish();
    printf("draw glError 0x%x\n", glGetError());
    printf("done\n");
    return 0;
}
