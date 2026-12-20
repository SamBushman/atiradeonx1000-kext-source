// catchframe.cc (fork G, Dec 19): hand-free catch frame for the fnfuzz harness. Built with Apple g++-4.0 (-fexceptions): the compiler writes the FDE + LSDA of cf_call; at run time the
// personality slot of THIS dylib (___gxx_personality_v0$non_lazy_ptr) is repointed at the IMAGE's own personality, so the image's own _Unwind_RaiseException (called by the image's own
// ___cxa_throw) walks cf_throw_stub -> function under test (the image's FDE/LSDA, its pads) -> cf_call and the image's personality finds the catch(...) here.
// (Measured Dec 19, t1.cc: with the system personality the image's unwinder gets _URC_CONTINUE_UNWIND from this frame and terminates; with the repointed slot it is caught.)
#include <typeinfo>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include <mach-o/getsect.h>
#include <mach-o/loader.h>
#define IA8 unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned
#define SA16 IA8, IA8
#define DA13 double, double, double, double, double, double, double, double, double, double, double, double, double
typedef unsigned long long (*cf_fn_t)(SA16, SA16, DA13);   /* 8 + 16 integer words (SP+0x38..), 13 FP args: the harness's fi_t */
extern "C" {
extern struct mach_header _mh_dylib_header;
unsigned cf_busy, cf_caught, cf_ncalls, cf_target = 1, cf_selector;
void *(*cf_alloc)(unsigned); void (*cf_thr)(void *, const std::type_info *, void (*)(void *));
int cf_patched;
unsigned cf_ti;
int cf_init(unsigned pers_img, unsigned alloc_img, unsigned thr_img, unsigned target, unsigned ti_img) {
    cf_ti = ti_img;
    cf_alloc = (void *(*)(unsigned))alloc_img; cf_thr = (void (*)(void *, const std::type_info *, void (*)(void *)))thr_img; cf_target = target; cf_ncalls = 0; cf_caught = 0; cf_busy = 0;
    void *sysp = dlsym(RTLD_DEFAULT, "__gxx_personality_v0"); int n = 0;
    const struct section *sec = getsectbynamefromheader(&_mh_dylib_header, "__DATA", "__nl_symbol_ptr");
    long slide = 0; for (unsigned i = 0; i < _dyld_image_count(); i++) if (_dyld_get_image_header(i) == &_mh_dylib_header) slide = _dyld_get_image_vmaddr_slide(i);
    if (sec) { unsigned *p = (unsigned *)(sec->addr + slide); for (unsigned i = 0; i < sec->size / 4; i++) if (p[i] == (unsigned)(unsigned long)sysp || p[i] == cf_patched) { p[i] = pers_img; n++; } }
    cf_patched = pers_img; return n;
}
unsigned long long cf_call(cf_fn_t fn, unsigned a0, unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5, unsigned a6, unsigned a7,
    unsigned s0, unsigned s1, unsigned s2, unsigned s3, unsigned s4, unsigned s5, unsigned s6, unsigned s7, unsigned s8, unsigned s9, unsigned s10, unsigned s11, unsigned s12, unsigned s13, unsigned s14, unsigned s15,
    double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, double d9, double d10, double d11, double d12) {
    try {
        typedef unsigned long long (*real_t)(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned,
            double, double, double, double, double, double, double, double, double, double, double, double, double);
        return ((real_t)fn)(a0, a1, a2, a3, a4, a5, a6, a7, s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15, d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, d10, d11, d12);
    } catch (...) { cf_caught = 1; return 0; }
}
/* installed in place of an interposed import (e.g. _pthread_mutex_lock): throws an int via the image's own ___cxa_allocate_exception/___cxa_throw on call number cf_target, returns 0 before that */
/* cf_busy: once the throw has started, the image's own ___cxa_allocate_exception may call the SAME import (malloc) again; that nested call must not throw again (infinite recursion, Dec 19), so it gets a real malloc(n) */
unsigned cf_throw_stub(unsigned n) { if (cf_busy) return (unsigned)(unsigned long)malloc(n ? n : 1); if (++cf_ncalls >= cf_target) { cf_busy = 1; void *e = cf_alloc(4); *(int *)e = 1; if (cf_ti) cf_thr(e, (const std::type_info *)cf_ti, 0); else cf_thr(e, &typeid(int), 0); } return 0; }
}
/* ---- additions (fork G, Dec 20): handler/cleanup tests of the image's own _Unwind_RaiseException/_Unwind_Resume/_Unwind_ForcedUnwind ---- */
#include <setjmp.h>
#include <signal.h>
extern "C" {
unsigned cf_cleanups, cf_stops; int cf_resume_patched; int cf_log[32]; unsigned cf_nlog;
struct CfG { ~CfG() { cf_cleanups++; } };
/* frame with a cleanup (destructor) between the throw point and cf_call's catch(...): the landing pad ends in a call to _Unwind_Resume (patched to the image's own) */
unsigned cf_mid(unsigned n) { CfG g; return cf_throw_stub(n); }
/* patch the lazy pointer(s) of THIS dylib that hold the system _Unwind_Resume to the image's _Unwind_Resume (needs DYLD_BIND_AT_LAUNCH=1 so the pointers are bound) */
int cf_patch_resume(unsigned img_resume) {
    void *sysr = dlsym(RTLD_DEFAULT, "_Unwind_Resume"); int n = 0; if (!sysr) return -1;
    const struct section *sec = getsectbynamefromheader(&_mh_dylib_header, "__DATA", "__la_symbol_ptr");
    long slide = 0; for (unsigned i = 0; i < _dyld_image_count(); i++) if (_dyld_get_image_header(i) == &_mh_dylib_header) slide = _dyld_get_image_vmaddr_slide(i);
    if (sec) { unsigned *p = (unsigned *)(sec->addr + slide); for (unsigned i = 0; i < sec->size / 4; i++) if (p[i] == (unsigned)(unsigned long)sysr) { p[i] = img_resume; n++; } }
    cf_resume_patched = n; return n;
}
typedef int (*forced_t)(void *, void *, void *);
static sigjmp_buf cf_jb;
static int cf_stop(int version, int actions, unsigned long long cls, void *exc, void *ctx, void *arg) {
    cf_stops++; if (cf_nlog < 16) { cf_log[cf_nlog++] = actions; cf_log[cf_nlog++] = (int)cf_cleanups; }
    if (cf_cleanups >= 1 && cf_stops >= 3) siglongjmp(cf_jb, 1);
    if (cf_stops > 40) siglongjmp(cf_jb, 2);
    return 0;
}
/* forced unwind through a frame with a cleanup: the image's _Unwind_ForcedUnwind calls cf_stop per frame; the cleanup pad runs and calls the (patched) image _Unwind_Resume */
unsigned cf_forced_mid(forced_t forced, void *exc) { CfG g; return forced(exc, (void *)cf_stop, 0); }
int cf_forced_run(forced_t forced, void *exc) { cf_cleanups = 0; cf_stops = 0; cf_nlog = 0; int s = sigsetjmp(cf_jb, 1); if (s) return 100 + s; return (int)cf_forced_mid(forced, exc); }
}
