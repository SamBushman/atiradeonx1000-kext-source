/* gl_lookup_count_interpose.c - PERF_PLAN A.2 (D16 real-workload relevance): a dyld interposer that counts glGetUniformLocation[ARB] / glGetAttribLocation[ARB] calls,
 * how many of them return -1 (not found: the D16 path), and the time spent inside them (mach_absolute_time ticks = the PPC time base, the PowerPC counterpart of rdtsc), plus the
 * frame-flush calls (CGLFlushDrawable, aglSwapBuffers, glutSwapBuffers) so calls/frame and time/frame can be derived.
 * Totals are written to $GLCOUNT_OUT (default stderr) at exit AND, when GLCOUNT_EVERY=<seconds> is set, rewritten every that many seconds from inside the first interposed call
 * after the deadline (a game that ends with _exit() still leaves the last snapshot). Single-threaded counters (a GL context is used by one thread at a time in these titles); the
 * numbers are plain unsigned long long increments, no atomics.
 * Output (one line per counter, parse with grep '^GLCOUNT'):
 *   GLCOUNT uniform calls=<n> notfound=<n> ticks=<t> us=<t in microseconds>
 *   GLCOUNT attrib  calls=<n> notfound=<n> ticks=<t> us=<..>
 *   GLCOUNT flush   cglflush=<n> aglswap=<n> glutswap=<n>
 *   GLCOUNT total   lookup_calls=<n> lookup_notfound=<n> lookup_us=<..> frames=<n> elapsed_us=<wall since first call> lookup_share_pct=<..>
 * Build (G5, Tiger): gcc -arch ppc -std=gnu99 -w -dynamiclib -o gl_lookup_count_interpose.dylib gl_lookup_count_interpose.c -framework OpenGL -framework AGL -framework GLUT
 * Use:   DYLD_INSERT_LIBRARIES=$PWD/gl_lookup_count_interpose.dylib GLCOUNT_OUT=out.txt GLCOUNT_EVERY=10 <game>      (the hand-built tuple section works without dyld-interposing.h, which Tiger lacks) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mach/mach_time.h>

extern int glGetUniformLocation(unsigned program, const char *name);
extern int glGetUniformLocationARB(void *program, const char *name);
extern int glGetAttribLocation(unsigned program, const char *name);
extern int glGetAttribLocationARB(void *program, const char *name);
extern int CGLFlushDrawable(void *ctx);
extern void aglSwapBuffers(void *ctx);
extern void glutSwapBuffers(void);

static unsigned long long u_calls, u_nf, u_ticks, a_calls, a_nf, a_ticks, n_cgl, n_agl, n_glut, t_first, t_last_dump;
static double us_per_tick; static unsigned long long every_ticks; static int inited;

static void dump(void);
static void init(void) {
    mach_timebase_info_data_t tb; const char *e;
    if (inited) return; inited = 1;
    mach_timebase_info(&tb); us_per_tick = (double)tb.numer / tb.denom / 1000.0;
    t_first = t_last_dump = mach_absolute_time();
    e = getenv("GLCOUNT_EVERY"); every_ticks = e ? (unsigned long long)(atof(e) * 1e6 / us_per_tick) : 0;
    atexit(dump);
}
static void maybe_dump(unsigned long long now) { if (every_ticks && now - t_last_dump > every_ticks) { t_last_dump = now; dump(); } }
static void dump(void) {
    const char *path = getenv("GLCOUNT_OUT"); FILE *f = path ? fopen(path, "w") : stderr; unsigned long long now = mach_absolute_time(), tk = u_ticks + a_ticks, fr = n_cgl + n_agl + n_glut;
    double el = (now - t_first) * us_per_tick, lk = tk * us_per_tick;
    if (!f) return;
    fprintf(f, "GLCOUNT uniform calls=%llu notfound=%llu ticks=%llu us=%.1f\n", u_calls, u_nf, u_ticks, u_ticks * us_per_tick);
    fprintf(f, "GLCOUNT attrib calls=%llu notfound=%llu ticks=%llu us=%.1f\n", a_calls, a_nf, a_ticks, a_ticks * us_per_tick);
    fprintf(f, "GLCOUNT flush cglflush=%llu aglswap=%llu glutswap=%llu\n", n_cgl, n_agl, n_glut);
    fprintf(f, "GLCOUNT total lookup_calls=%llu lookup_notfound=%llu lookup_us=%.1f frames=%llu elapsed_us=%.1f lookup_share_pct=%.4f\n", u_calls + a_calls, u_nf + a_nf, lk, fr, el, el > 0 ? 100.0 * lk / el : 0.0);
    if (path) fclose(f); else fflush(f);
}

#define LOOKUP(NAME, CALLS, NF, TICKS, PTYPE, REAL) \
    static int my_##NAME(PTYPE p, const char *n) { unsigned long long t0, t1; int r; init(); t0 = mach_absolute_time(); r = REAL(p, n); t1 = mach_absolute_time(); CALLS++; if (r == -1) NF++; TICKS += t1 - t0; maybe_dump(t1); return r; }
LOOKUP(glGetUniformLocation, u_calls, u_nf, u_ticks, unsigned, glGetUniformLocation)
LOOKUP(glGetUniformLocationARB, u_calls, u_nf, u_ticks, void *, glGetUniformLocationARB)
LOOKUP(glGetAttribLocation, a_calls, a_nf, a_ticks, unsigned, glGetAttribLocation)
LOOKUP(glGetAttribLocationARB, a_calls, a_nf, a_ticks, void *, glGetAttribLocationARB)
static int my_CGLFlushDrawable(void *c) { int r; init(); n_cgl++; r = CGLFlushDrawable(c); maybe_dump(mach_absolute_time()); return r; }
static void my_aglSwapBuffers(void *c) { init(); n_agl++; aglSwapBuffers(c); maybe_dump(mach_absolute_time()); }
static void my_glutSwapBuffers(void) { init(); n_glut++; glutSwapBuffers(); maybe_dump(mach_absolute_time()); }

/* dyld interposing tuples: {replacement, replacee} in __DATA,__interpose */
typedef struct { void *replacement; void *replacee; } interpose_t;
__attribute__((used)) static const interpose_t interposers[] __attribute__((section("__DATA,__interpose"))) = {
    { (void *)my_glGetUniformLocation, (void *)glGetUniformLocation }, { (void *)my_glGetUniformLocationARB, (void *)glGetUniformLocationARB },
    { (void *)my_glGetAttribLocation, (void *)glGetAttribLocation }, { (void *)my_glGetAttribLocationARB, (void *)glGetAttribLocationARB },
    { (void *)my_CGLFlushDrawable, (void *)CGLFlushDrawable }, { (void *)my_aglSwapBuffers, (void *)aglSwapBuffers }, { (void *)my_glutSwapBuffers, (void *)glutSwapBuffers },
};
