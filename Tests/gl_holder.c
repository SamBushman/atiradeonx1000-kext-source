/* gl_holder.c - holds ONE live accelerated GL context (plus pbuffer) and does nothing else, until killed. Usage: gl_holder READYFILE
 * Why: the kext frees the 3D command-buffer ring (IOATIR500GLContext::stop -> teardown3D -> freeAllCommandBuffers(0)) whenever the LAST live GL/DVD context stops and rebuilds it
 * (start -> setup3D) for the next one. A benchmark that creates/destroys a context per iteration (perf_baseline, perf_blk, perf_gl_*, ...) therefore pays a cold ring every
 * iteration unless another context stays alive: ~105 us per iteration (Draw100Tri+Flush 0.118 -> 0.215 ms). Run such benchmarks through with_gl_holder.sh so the state
 * is always the same (see Tests/evidence/perf_bistable_dec03.md). Writes "ready" to READYFILE once the context has executed a command. */
#include <stdio.h>
#include <unistd.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
int main(int argc, char **argv) {
    GLint npix = 0; CGLPixelFormatObj pf; CGLContextObj ctx; CGLPBufferObj pb; FILE *f;
    CGLPixelFormatAttribute attrs[] = { kCGLPFAPBuffer, kCGLPFAAccelerated, kCGLPFANoRecovery, kCGLPFAColorSize, 32, (CGLPixelFormatAttribute)0 };
    if (CGLChoosePixelFormat(attrs, &pf, &npix) || !npix || CGLCreateContext(pf, NULL, &ctx) || CGLCreatePBuffer(64, 64, GL_TEXTURE_RECTANGLE_EXT, GL_RGBA, 0, &pb)) { fprintf(stderr, "gl_holder: context creation failed\n"); return 1; }
    CGLSetCurrentContext(ctx); CGLSetPBuffer(ctx, pb, 0, 0, 0);
    glViewport(0, 0, 64, 64); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glFinish();
    if (argc > 1 && (f = fopen(argv[1], "w"))) { fputs("ready\n", f); fclose(f); }
    for (;;) sleep(3600);
}
