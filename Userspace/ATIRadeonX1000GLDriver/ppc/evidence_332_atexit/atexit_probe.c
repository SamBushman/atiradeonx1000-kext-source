/* atexit_probe.c - issue #332: cost and behaviour of the GLDriver's function-static destructor registration, stock vs rebuilt.
 *   atexit_probe init  IMAGE ANCHOR INIT_OFF [noclose]      dlopen IMAGE, call Compiler__initStaticLocals (= ANCHOR export + INIT_OFF, 253 atexit registrations), report:
 *        time of the call (mach_absolute_time, us), malloc/calloc count and size histogram during the call, malloc_zone_statistics delta (blocks, bytes in use), then time of dlclose
 *   atexit_probe order IMAGE ANCHOR SHIM_OFF MODE  register 4 handlers: the image's atexit shim (ANCHOR+SHIM_OFF) with H1, libSystem atexit with H2, the shim with H3, libSystem atexit with H4;
 *        MODE = close: dlclose then exit; MODE = exit: exit without dlclose. Every handler prints its number and the phase it ran in. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <malloc/malloc.h>
#include <mach/mach_time.h>
static malloc_zone_t *Z; static void *(*orig_malloc)(malloc_zone_t *, size_t); static void *(*orig_calloc)(malloc_zone_t *, size_t, size_t);
static int rec; static unsigned nm, nc; static unsigned long bytes; static struct { size_t sz; unsigned n; } hist[64]; static int nh;
static void note(size_t s) { int i; bytes += s; for (i = 0; i < nh; i++) if (hist[i].sz == s) { hist[i].n++; return; } if (nh < 64) { hist[nh].sz = s; hist[nh].n = 1; nh++; } }
static void *hm(malloc_zone_t *z, size_t s) { if (rec) { nm++; note(s); } return orig_malloc(z, s); }
static void *hc(malloc_zone_t *z, size_t n, size_t s) { if (rec) { nc++; note(n * s); } return orig_calloc(z, n, s); }
static double us(uint64_t t) { static mach_timebase_info_data_t tb; if (!tb.denom) mach_timebase_info(&tb); return (double)t * tb.numer / tb.denom / 1000.0; }
static int phase;
static const char *ph(void) { return phase == 1 ? "during dlclose" : phase == 2 ? "at exit" : "early"; }
static void h1(void) { printf("H1 (image shim) ran %s\n", ph()); fflush(stdout); }
static void h2(void) { printf("H2 (libSystem atexit) ran %s\n", ph()); fflush(stdout); }
static void h3(void) { printf("H3 (image shim) ran %s\n", ph()); fflush(stdout); }
static void h4(void) { printf("H4 (libSystem atexit) ran %s\n", ph()); fflush(stdout); }
int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    void *L = dlopen(argv[2], RTLD_NOW | RTLD_LOCAL); if (!L) { printf("dlopen failed: %s\n", dlerror()); return 2; }
    char *b = (char *)dlsym(L, argv[3]); if (!b) { printf("no anchor\n"); return 2; }
    long off = strtol(argv[4], 0, 0);
    if (!strcmp(argv[1], "init")) {
        Z = malloc_default_zone(); orig_malloc = Z->malloc; orig_calloc = Z->calloc; Z->malloc = hm; Z->calloc = hc;
        malloc_statistics_t s0, s1; malloc_zone_statistics(Z, &s0);
        int (*f)(void) = (int (*)(void))(b + off);
        uint64_t t0 = mach_absolute_time(); rec = 1; f(); rec = 0; uint64_t t1 = mach_absolute_time();
        malloc_zone_statistics(Z, &s1);
        int i; printf("INIT_US %.1f\nMALLOCS %u CALLOCS %u BYTES_REQUESTED %lu\nBLOCKS_IN_USE_DELTA %ld BYTES_IN_USE_DELTA %ld\n", us(t1 - t0), nm, nc, bytes, (long)s1.blocks_in_use - (long)s0.blocks_in_use, (long)s1.size_in_use - (long)s0.size_in_use);
        for (i = 0; i < nh; i++) printf("HIST size 0x%lx x %u\n", (unsigned long)hist[i].sz, hist[i].n);
        fflush(stdout); if (argc > 5 && !strcmp(argv[5], "noclose")) return 0;   /* image stays mapped: the process-lifetime registrations run at exit against mapped code */
        uint64_t t2 = mach_absolute_time(); int r = dlclose(L); uint64_t t3 = mach_absolute_time(); printf("DLCLOSE_US %.1f rc %d\n", us(t3 - t2), r); fflush(stdout);
        return 0;
    }
    int (*shim)(void (*)(void)) = (int (*)(void (*)(void)))(b + off);
    shim(h1); atexit(h2); shim(h3); atexit(h4);
    printf("registered 4 handlers\n"); fflush(stdout);
    if (!strcmp(argv[5], "close")) { phase = 1; dlclose(L); }
    phase = 2; printf("exiting (%s)\n", argv[5]); fflush(stdout); return 0;
}
