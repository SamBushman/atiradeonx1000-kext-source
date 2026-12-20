/* unwtest.c - call the glprog private _Unwind_* entries (stock: 0x97c1bb6c/bd8c/be20 which call save_world/eh_rest_world_r10; head3xx7: 0xc2200/0xc2090/0xc1f20 which have the world-save inline) with the same arguments. G Dec 20. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
typedef struct { unsigned long long cls; void (*cleanup)(int, void *); unsigned private_1, private_2; unsigned pad[8]; } UE __attribute__((aligned(16)));
static jmp_buf jb; static int stops;
static int stop_fn(int version, int actions, unsigned long long cls, void *exc, void *ctx, void *arg) { stops++; printf("  stop_fn call %d version %d actions %#x\n", stops, version, actions); if (stops >= 2 || (actions & 16)) longjmp(jb, 1); return 0; }
static void __attribute__((noinline)) fill(void) { volatile char b[0x3000]; memset((void *)b, 0xA5, sizeof b); }
int main(int argc, char **argv) {
    int stock = !strcmp(argv[2], "stock"); unsigned i; unsigned long base = 0, sl = 0; unsigned a_raise, a_forced;
    if (!dlopen(argv[1], RTLD_NOW | RTLD_LOCAL)) { printf("dlopen failed %s\n", dlerror()); return 2; }
    for (i = 0; i < _dyld_image_count(); i++) if (strstr(_dyld_get_image_name(i), "libGLProgrammability")) { sl = _dyld_get_image_vmaddr_slide(i); base = (unsigned long)_dyld_get_image_header(i); }
    a_raise = stock ? 0x97c1bb6c : 0xc2200; a_forced = stock ? 0x97c1bd8c : 0xc2090;
    { UE e; int r; memset(&e, 0, sizeof e); e.cls = 0x474e5543432b2b00ULL; /* GNUCC++ */
      fill(); r = ((int (*)(void *))(a_raise + sl))(&e); printf("%s _Unwind_RaiseException(no handler, stack prefilled 0xA5) -> %#x (r3 restored from the never-written frame slot by eh_rest_world_r10 / the inline epilogue in both)\n", argv[2], r); }
    { UE e; int r = -99; memset(&e, 0, sizeof e); e.cls = 0x474e5543432b2b00ULL; stops = 0;
      fill(); if (!setjmp(jb)) r = ((int (*)(void *, void *, void *))(a_forced + sl))(&e, (void *)stop_fn, 0);
      printf("%s _Unwind_ForcedUnwind -> %s%d, stop_fn called %d times\n", argv[2], r == -99 ? "longjmp out of stop_fn, r=" : "returned ", r, stops); }
    { int (*dl)(const char *, void **) = (int (*)(const char *, void **))((stock ? 0x97b853f8 : 0x1188) + sl); void *fn = 0; int r = dl("__dyld_image_count", &fn);
      printf("%s __dyld_func_lookup (stock 97b853f8 = target of the 97b85470 stub; h7 0x1188): rc %d, fn() = %u, dyld_image_count %u\n", argv[2], r, fn ? ((unsigned (*)(void))fn)() : 0, _dyld_image_count()); }
    return 0;
}
