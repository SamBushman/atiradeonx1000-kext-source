/* atlog.c - D40 dynamic check: log every static-destructor registration an image makes, then the dlclose/exit behaviour. Fork G, Dec 20 (written, NOT RUN: G5 run owned by H).
 *   atlog IMAGE ANCHOR INIT_OFF MODE [DROP_N]
 *     IMAGE      path of the image (stock copy or head3xx7 rebuilt image), loaded with dlopen(RTLD_NOW|RTLD_LOCAL) like unload_test
 *     ANCHOR     exported symbol used to find the image base (dladdr)   e.g. _gldCreateContext
 *     INIT_OFF   offset from ANCHOR of the function that registers the destructors (GLDriver: Compiler__initStaticLocals), or "-" for images with no registration function (VA, glprog: only dlopen is done)
 *     MODE       close | exit   (close: dlclose then exit; exit: exit with the image still mapped)
 *     DROP_N     CONTROL: swallow registration number N (1-based) in the log/forward path; the comparator must then report a difference
 * Run with DYLD_FORCE_FLAT_NAMESPACE=1 so this program's __cxa_atexit/atexit win over libSystem's for the image's calls (as unload_test does).
 * Output (one line each, all addresses image-relative = value - dli_fbase, so stock/rebuilt logs can be mapped to ledger rows with the image's own address base 0):
 *   REG <n> via=<__cxa_atexit|atexit> fn=<hex image offset or ABS hex> arg=<hex> dso=<hex image offset|0|OTHER:hex>
 *   ENTRYCOPY <n> w0=<hex> w1=<hex> w2=<hex>     (stock crt3 mode 2 registers through a private malloc(0xc) entry copy [function, kind, argument] and a libSystem __cxa_atexit it found with dlsym: those calls bypass this program's definition, so the entry copies are the stock's registration record; read after the init call)
 *   RUN  <k> fn=<hex image offset> phase=<dlclose|exit>         (destructor run order: every function this program registers through its own hook is wrapped; stock entry-copy runs are observed through the wrapper registered by crt3 only as libSystem-side runs, see ENTRYCOPY)
 *   SUMMARY regs=<n> entrycopies=<m> dsos=<set> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#ifdef __APPLE__
#include <malloc/malloc.h>
#endif
#define MAXREG 1024
static char *base; static int nreg, drop, phase;       /* phase: 0 early, 1 dlclose, 2 exit */
static struct { void (*fn)(void *); void *arg; void *dso; int idx; } R[MAXREG];
static int nrun;
static const char *PH(void) { return phase == 1 ? "dlclose" : phase == 2 ? "exit" : "early"; }
static void relhex(char *out, void *p) {
    unsigned long v = (unsigned long)p;
    if (!v) { strcpy(out, "0"); return; }
    if (base && v >= (unsigned long)base && v < (unsigned long)base + 0x4000000) sprintf(out, "%lx", v - (unsigned long)base); else sprintf(out, "ABS%lx", v);
}
static void run_tramp(void *ix) {
    int i = (int)(long)ix; char f[40]; relhex(f, (void *)R[i].fn);
    printf("RUN %d fn=%s phase=%s\n", ++nrun, f, PH()); fflush(stdout);
    R[i].fn(R[i].arg);
}
static void atexit_tramp(void *ix) { int i = (int)(long)ix; char f[40]; relhex(f, (void *)R[i].fn); printf("RUN %d fn=%s phase=%s\n", ++nrun, f, PH()); fflush(stdout); ((void (*)(void))R[i].fn)(); }
static int (*real_cxa_atexit)(void (*)(void *), void *, void *);
static int record(int via, void (*fn)(void *), void *arg, void *dso) {
    char f[40], a[40], d[40]; int n;
    if (nreg >= MAXREG - 1) return -1;
    n = ++nreg; R[n].fn = fn; R[n].arg = arg; R[n].dso = dso; R[n].idx = n;
    relhex(f, (void *)fn); relhex(a, arg); if (!dso) strcpy(d, "NULL"); else if (dso == (void *)base) strcpy(d, "IMGBASE"); else relhex(d, dso);
    if (!real_cxa_atexit) real_cxa_atexit = (int (*)(void (*)(void *), void *, void *))dlsym(RTLD_NEXT, "__cxa_atexit");
    printf("REG %d via=%s fn=%s arg=%s dso=%s\n", n, via ? "atexit" : "__cxa_atexit", f, a, d); fflush(stdout);
    if (drop && n == drop) return 0;                   /* control: swallow registration N */
    return real_cxa_atexit(via ? atexit_tramp : run_tramp, (void *)(long)n, dso);
}
int __cxa_atexit(void (*fn)(void *), void *arg, void *dso) { return record(0, fn, arg, dso); }
int atexit(void (*fn)(void)) { return record(1, (void (*)(void *))fn, 0, 0); }
#ifdef __APPLE__
static malloc_zone_t *Z; static void *(*orig_malloc)(malloc_zone_t *, size_t); static void *e12[MAXREG]; static int ne12, rec12;
static void *hm(malloc_zone_t *z, size_t s) { void *p = orig_malloc(z, s); if (rec12 && s == 0xc && ne12 < MAXREG) e12[ne12++] = p; return p; }
#endif
int main(int argc, char **argv) {
    Dl_info di; void *L, *anc; int i = 0; (void)i;
    if (argc < 5) { fprintf(stderr, "usage: atlog IMAGE ANCHOR INIT_OFF|- close|exit [DROP_N]\n"); return 2; }
    drop = argc > 5 ? atoi(argv[5]) : 0;
#ifdef __APPLE__
    Z = malloc_default_zone(); orig_malloc = Z->malloc; Z->malloc = hm; rec12 = 1;
#endif
    L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); if (!L) { printf("dlopen failed: %s\n", dlerror()); return 2; }
    anc = dlsym(L, argv[2]); if (!anc || !dladdr(anc, &di)) { printf("no anchor\n"); return 2; }
    base = (char *)di.dli_fbase; printf("BASE_RELATIVE anchor=%s anchor_off=%lx\n", argv[2], (unsigned long)((char *)anc - base));
    printf("REGISTRATIONS_DURING_DLOPEN %d\n", nreg); fflush(stdout);
    if (strcmp(argv[3], "-")) { int (*f)(void) = (int (*)(void))((char *)anc + strtol(argv[3], 0, 0)); f(); }
#ifdef __APPLE__
    rec12 = 0;
    for (i = 0; i < ne12; i++) { unsigned *w = (unsigned *)e12[i]; char x0[40], x2[40]; relhex(x0, (void *)w[0]); relhex(x2, (void *)w[2]);
        printf("ENTRYCOPY %d w0=%s w1=%x w2=%s\n", i + 1, x0, w[1], x2); }
#endif
    printf("SUMMARY regs=%d entrycopies=%d\n", nreg,
#ifdef __APPLE__
        ne12
#else
        0
#endif
    ); fflush(stdout);
    if (!strcmp(argv[4], "close")) { phase = 1; dlclose(L); }
    phase = 2; printf("exiting (%s)\n", argv[4]); fflush(stdout); return 0;
}
