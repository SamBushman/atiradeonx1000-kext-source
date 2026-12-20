/* vatest.c - D40 isolation test for the crt3 atexit family inside a stock image that never calls it (VA).
 *   vatest IMAGE ANCHOR ATEXIT_OFF CXA_OFF MODE      (offsets = function addr - anchor addr in the stock image; "-" = do not call image code: libSystem atexit/__cxa_atexit directly = what the rebuilt image gets)
 * Registers: atexit(h1), atexit(h2) and __cxa_atexit(c3, 3, dso=image header), __cxa_atexit(c4, 4, NULL); then dlclose (MODE close) and exit. Handlers log number and phase. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
static int phase;   /* 0 early, 1 dlclose, 2 exit */
static const char *PH(void) { return phase == 1 ? "dlclose" : phase == 2 ? "exit" : "early"; }
static void h1(void) { printf("RUN h1(atexit) %s\n", PH()); fflush(stdout); }
static void h2(void) { printf("RUN h2(atexit) %s\n", PH()); fflush(stdout); }
static void c3(void *a) { printf("RUN c3(cxa dso=image) arg=%ld %s\n", (long)a, PH()); fflush(stdout); }
static void c4(void *a) { printf("RUN c4(cxa dso=NULL) arg=%ld %s\n", (long)a, PH()); fflush(stdout); }
extern int __cxa_atexit(void (*)(void *), void *, void *);
void __attribute__((noinline)) probe_ready(char *base) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_registered(void) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_dlclose_begin(void) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_dlclose_end(void) { __asm__ volatile(""); }
int main(int argc, char **argv) {
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); Dl_info di; char *a; int (*ae)(void (*)(void)); int (*cx)(void (*)(void *), void *, void *);
    if (!L) { printf("dlopen failed\n"); return 2; }
    a = (char *)dlsym(L, argv[2]); if (!a || !dladdr(a, &di)) return 2;
    probe_ready((char *)di.dli_fbase);
    if (strcmp(argv[3], "-")) { ae = (int (*)(void (*)(void)))(a + strtol(argv[3], 0, 0)); cx = (int (*)(void (*)(void *), void *, void *))(a + strtol(argv[4], 0, 0)); }
    else { ae = atexit; cx = __cxa_atexit; }
    printf("atexit rc %d\n", ae(h1)); printf("atexit rc %d\n", ae(h2));
    printf("cxa rc %d\n", cx(c3, (void *)3, di.dli_fbase)); printf("cxa rc %d\n", cx(c4, (void *)4, 0));
    fflush(stdout); probe_registered();
    if (!strcmp(argv[5], "close")) { phase = 1; probe_dlclose_begin(); dlclose(L); probe_dlclose_end(); }
    phase = 2; printf("exiting\n"); fflush(stdout); return 0;
}
