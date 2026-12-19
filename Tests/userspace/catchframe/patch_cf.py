import sys,re
src,dst=sys.argv[1],sys.argv[2]; s=open(src).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:60],s.count(a)); s=s.replace(a,b)
# 1. globals + loader (after install_stubs definition line)
a="static void install_stubs(int img) { for (int i = 0; i < nslots[img]; i++) *slots[img][i].slot = (unsigned)(uintptr_t)stub_fns[slots[img][i].idx]; }"
b='''/* ---- fork G Dec 19, cov17: catch frame (libcatchframe.dylib built with Apple g++-4.0; Tests/userspace/catchframe/catchframe.cc) ----
   FNFUZZ_CFLIB=path enables it. FNFUZZ_CFADDRS=PS,AS,TS,PR,AR,TR = nm vaddr of ___gxx_personality_v0, ___cxa_allocate_exception, ___cxa_throw in the stock (S) and rebuilt (R) image.
   FNFUZZ_THROWAT=name[:k]: the interposed import `name` (as nm prints it) is replaced by cf_throw_stub, which throws an int through the image's own ___cxa_throw at its k-th call (default 1).
   The call under test then goes through cf_call (try/catch(...) in the catch frame); a caught exception ends the trial as a normal return with r3 = 0x4343 (the row must be an `i` row so r3 is compared), an exception that no handler takes ends in the image's terminate (SIGABRT). */
static void *cf_h; static unsigned cf_on, cf_thr_idx = -1, cf_k = 1, cf_addr[8]; static unsigned (*cf_throw_stub_p)(void); static int (*cf_init_p)(unsigned, unsigned, unsigned, unsigned, unsigned); static unsigned *cf_caught_p;
typedef unsigned long long (*cfcall_t)(fi_t, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned,
    double, double, double, double, double, double, double, double, double, double, double, double, double);
static cfcall_t cf_call_p; static unsigned cf_dereg[6]; static void *cf_dob; static void *cf_dbegin; static void (*cf_regfn)(void *, void *);   /* FNFUZZ_CFDEREG=DS,DR,BS,BR: vaddr/offset of ___deregister_frame_info in the stock/rebuilt image, and of the __eh_frame section start (the object key) of the stock/rebuilt image: before each trial the TESTED image's own unwinder deregisters the OTHER image's eh object, because the keymgr object list is process-wide and the tested unwinder otherwise runs init_object on the other image's frames first (Dec 19: stock 4 vs head 3 init_object groups) */
static int stub_index(const char *n);
static void cf_load(void) {
    const char *lib = getenv("FNFUZZ_CFLIB"); if (!lib) return;
    cf_h = dlopen(lib, RTLD_NOW | RTLD_LOCAL); if (!cf_h) { fprintf(stderr, "FNFUZZ_CFLIB: %s\\n", dlerror()); exit(2); }
    cf_call_p = (cfcall_t)dlsym(cf_h, "cf_call"); cf_throw_stub_p = (unsigned (*)(void))dlsym(cf_h, "cf_throw_stub"); cf_init_p = (int (*)(unsigned, unsigned, unsigned, unsigned, unsigned))dlsym(cf_h, "cf_init"); cf_caught_p = (unsigned *)dlsym(cf_h, "cf_caught");
    if (!cf_call_p || !cf_throw_stub_p || !cf_init_p || !cf_caught_p) { fprintf(stderr, "FNFUZZ_CFLIB: missing symbol\\n"); exit(2); }
    const char *ad = getenv("FNFUZZ_CFADDRS"); if (!ad || sscanf(ad, "%x,%x,%x,%x,%x,%x,%x,%x", &cf_addr[0], &cf_addr[1], &cf_addr[2], &cf_addr[3], &cf_addr[4], &cf_addr[5], &cf_addr[6], &cf_addr[8]) < 6) { fprintf(stderr, "FNFUZZ_CFADDRS=PS,AS,TS,PR,AR,TR needed\\n"); exit(2); }
    { const char *dr = getenv("FNFUZZ_CFDEREG"); if (dr) sscanf(dr, "%x,%x,%x,%x,%x,%x", &cf_dereg[0], &cf_dereg[1], &cf_dereg[2], &cf_dereg[3], &cf_dereg[4], &cf_dereg[5]); }
    const char *ta = getenv("FNFUZZ_THROWAT"); if (ta) { char nm[64]; snprintf(nm, sizeof nm, "%s", ta); char *c = strchr(nm, ':'); if (c) { *c = 0; cf_k = (unsigned)atoi(c + 1); } cf_thr_idx = stub_index(nm); }
    cf_on = 1;
}
static void install_stubs(int img) { for (int i = 0; i < nslots[img]; i++) *slots[img][i].slot = (cf_on && slots[img][i].idx == (int)cf_thr_idx) ? (unsigned)(uintptr_t)cf_throw_stub_p : (unsigned)(uintptr_t)stub_fns[slots[img][i].idx]; }'''
rep(a,b)
# 2. the call
a="if (mode == 0) { unsigned long long r = ((fi_t)fn)(ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]);"
assert s.count(a)==1
b='''if (mode == 0) { unsigned long long r; if (cf_on) { int im = cur_img; unsigned base = g_ap[im] - (im ? g_areb : g_astock); if (cf_dereg[0]) { int ot = 1 - im; unsigned obase = g_ap[ot] - (ot ? g_areb : g_astock); cf_dbegin = (void *)(obase + cf_dereg[ot ? 3 : 2]); cf_dob = ((void *(*)(void *))(base + cf_dereg[im ? 1 : 0]))(cf_dbegin); cf_regfn = (void (*)(void *, void *))(base + cf_dereg[im ? 5 : 4]); } cf_init_p(base + cf_addr[im ? 3 : 0], base + cf_addr[im ? 4 : 1], base + cf_addr[im ? 5 : 2], cf_k, cf_addr[im ? 7 : 6] ? base + cf_addr[im ? 7 : 6] : 0); r = cf_call_p((fi_t)fn, ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]); if (cf_dereg[0] && cf_dob) cf_regfn(cf_dbegin, cf_dob); if (*cf_caught_p) { report(0, 0x4343, 0, 0); _exit(0); } } else r = ((fi_t)fn)(ia[0], ia[1], ia[2], ia[3], ia[4], ia[5], ia[6], ia[7], sa[0], sa[1], sa[2], sa[3], sa[4], sa[5], sa[6], sa[7], sa[8], sa[9], sa[10], sa[11], sa[12], sa[13], sa[14], sa[15], da[0], da[1], da[2], da[3], da[4], da[5], da[6], da[7], da[8], da[9], da[10], da[11], da[12]);'''
rep(a,b)
open(dst,'w').write(s)
