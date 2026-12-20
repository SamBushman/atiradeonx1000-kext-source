/* dlprobe.c - D40 stock-side observation under gdb-696 (crt3 reaches libSystem's __cxa_atexit directly, so no interposer sees it).
 * dlprobe IMAGE ANCHOR INIT_OFF MODE(close|exit): dlopen, call the init function, then dlclose (close) and exit. gdb breaks on the marker functions below. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
void __attribute__((noinline)) probe_ready(char *base, char *anchor) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_init_done(void) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_dlclose_begin(void) { __asm__ volatile(""); }
void __attribute__((noinline)) probe_dlclose_end(void) { __asm__ volatile(""); }
int main(int argc, char **argv) {
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); Dl_info di; char *a;
    if (!L) { printf("dlopen failed\n"); return 2; }
    a = (char *)dlsym(L, argv[2]); if (!a || !dladdr(a, &di)) return 2;
    probe_ready((char *)di.dli_fbase, a);
    if (strcmp(argv[3], "-")) ((int (*)(void))(a + strtol(argv[3], 0, 0)))();
    probe_init_done();
    if (!strcmp(argv[4], "close")) { probe_dlclose_begin(); dlclose(L); probe_dlclose_end(); }
    return 0;
}
