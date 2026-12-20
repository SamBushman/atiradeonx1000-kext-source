/* unwtest2.c - D40/#393: the image's own libgcc unwinder WITH handlers. Separate process per image, fill 0 / 0xA5.
   A) catch: image __cxa_throw -> image _Unwind_RaiseException -> handler in cf_call (install_context path)
   B) cleanup: same with a destructor frame (cf_mid): pad -> image _Unwind_Resume (patched) -> handler
   C) forced: image _Unwind_ForcedUnwind through the cleanup frame (stop fn called per frame, cleanup runs, image Resume) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
static void __attribute__((noinline)) fill(int v) { volatile char b[0x3000]; memset((void *)b, v, sizeof b); }
typedef unsigned long long (*cf_fn_t)(void);
int main(int argc, char **argv) {
    int stock = !strcmp(argv[2], "stock"), fv = strtol(argv[3], 0, 16), i; unsigned long sl = 0;
    void *cf = dlopen(argv[4], RTLD_NOW | RTLD_GLOBAL), *L;
    if (!cf) { printf("cf dlopen failed %s\n", dlerror()); return 2; }
    if (!(L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL))) { printf("dlopen failed %s\n", dlerror()); return 2; }
    for (i = 0; i < (int)_dyld_image_count(); i++) if (strstr(_dyld_get_image_name(i), "libGLProgrammability")) sl = _dyld_get_image_vmaddr_slide(i);
    { unsigned P = (stock ? 0x97c1992c : 0xbd590) + sl, A = (stock ? 0x97c19134 : 0x2654) + sl, T = (stock ? 0x97c19308 : 0xbd9b0) + sl;
      unsigned RES = (stock ? 0x97c1be20 : 0xc1f20) + sl, FOR = (stock ? 0x97c1bd8c : 0xc2090) + sl;
      int (*cf_init)(unsigned, unsigned, unsigned, unsigned, unsigned) = dlsym(cf, "cf_init");
      int (*cf_patch_resume)(unsigned) = dlsym(cf, "cf_patch_resume");
      unsigned long long (*cf_call)(void *, ...) = dlsym(cf, "cf_call");
      unsigned *caught = dlsym(cf, "cf_caught"), *cleanups = dlsym(cf, "cf_cleanups"), *stops = dlsym(cf, "cf_stops"), *nlog = dlsym(cf, "cf_nlog"), *target = dlsym(cf, "cf_target"), *ncalls = dlsym(cf, "cf_ncalls");
      int *logv = dlsym(cf, "cf_log"); void *thr = dlsym(cf, "cf_throw_stub"), *mid = dlsym(cf, "cf_mid");
      int (*forced_run)(void *, void *) = dlsym(cf, "cf_forced_run");
      printf("%s fill=%02x: cf_init patched %d personality slots; cf_patch_resume patched %d lazy ptrs\n", argv[2], fv, cf_init(P, A, T, 1, 0), getenv("NOPATCH") ? 0 : cf_patch_resume(RES));
      /* A */ *caught = 0; *cleanups = 0; *ncalls = 0; *target = 1; fill(fv); { unsigned long long r = cf_call(thr, 0, 0, 0, 0, 0, 0, 0, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.);
        printf("A catch:   caught=%u cleanups=%u ret=%#llx\n", *caught, *cleanups, r); }
      /* B */ *caught = 0; *cleanups = 0; *ncalls = 0; *target = 1; fill(fv); { unsigned long long r = cf_call(mid, 0, 0, 0, 0, 0, 0, 0, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.,0.);
        printf("B cleanup: caught=%u cleanups=%u ret=%#llx\n", *caught, *cleanups, r); }
      /* C */ { unsigned ue[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; int r; *caught = 0; fill(fv); r = forced_run((void *)FOR, ue);
        printf("C forced:  rc=%d (101 = longjmp from stop fn after cleanup) cleanups=%u stops=%u log:", r, *cleanups, *stops); for (i = 0; i < (int)*nlog; i += 2) printf(" [actions %#x, cleanups %d]", logv[i], logv[i + 1]); printf("\n"); }
    }
    return 0;
}
