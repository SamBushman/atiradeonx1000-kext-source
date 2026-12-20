#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include "stub_offsets.h"
static int bad;
#define CHECK(c, msg) do { int ok_ = (c); printf("%s %s\n", ok_ ? "PASS" : "FAIL", msg); if (!ok_) bad++; } while (0)
extern void *_keymgr_get_and_lock_processwide_ptr(unsigned);
extern void _keymgr_set_and_unlock_processwide_ptr(unsigned, void *);
static int hr;
static void h1(void) { printf("RUN h1\n"); fflush(stdout); }
static void h2(void) { printf("RUN h2\n"); fflush(stdout); }
void __attribute__((noinline)) probe_stub(const char *name) { __asm__ volatile(""); }
int main(int argc, char **argv) {
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); char *a; int i; void *p, *q;
    if (!L) { printf("dlopen failed\n"); return 2; }
    a = (char *)dlsym(L, "AVACreateRenderer");
#define F(off) ((char *)a + (off))
    /* strcmp */
    { int (*s)(const char *, const char *) = (int (*)(const char *, const char *))F(OFF_PIC_JUMP_STRCMP_1424);
      CHECK(s("abc", "abc") == 0 && (s("abc", "abd") < 0) == (strcmp("abc", "abd") < 0) && s("b", "a") > 0, "1424 strcmp stub"); }
    /* dyld_func_lookup: image local lookup stub (lwz via non-lazy pointer) */
    { int (*dl)(const char *, void **) = (int (*)(const char *, void **))F(OFF_PIC_JUMP_DYLD_FUNC_LOOKUP_1444); void *fn = 0; int r = dl("__dyld_image_count", &fn);
      CHECK(r != 0 && fn && ((unsigned (*)(void))fn)() == _dyld_image_count(), "1444 dyld_func_lookup stub -> __dyld_image_count()"); }
    /* keymgr get/set pairs on a key nobody else uses: set value then get returns it */
    { void *(*g[4])(unsigned) = { (void *(*)(unsigned))F(OFF_PIC_JUMP_KEYMGR_GET_AND_LOCK_PROCESSWIDE_PTR_1734), (void *(*)(unsigned))F(OFF_PIC_JUMP_KEYMGR_GET_AND_LOCK_PROCESSWIDE_PTR_19C4), (void *(*)(unsigned))F(OFF_PIC_JUMP_KEYMGR_GET_AND_LOCK_PROCESSWIDE_PTR_1B9C), (void *(*)(unsigned))F(OFF_PIC_JUMP_KEYMGR_GET_AND_LOCK_PROCESSWIDE_PTR_1CB8) };
      void (*s[6])(unsigned, void *) = { (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1674), (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1860), (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1A04), (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1B7C), (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1C78), (void (*)(unsigned, void *))F(OFF_PIC_JUMP_KEYMGR_SET_AND_UNLOCK_PROCESSWIDE_PTR_1F98) };
      char buf[8];
      for (i = 0; i < 6; i++) { p = g[i % 4](40); s[i](40, (void *)(buf + i)); q = _keymgr_get_and_lock_processwide_ptr(40); _keymgr_set_and_unlock_processwide_ptr(40, q);
          printf("%s keymgr set stub #%d stores %p, libSystem get returns %p\n", q == (void *)(buf + i) ? "PASS" : "FAIL", i, (void *)(buf + i), q); if (q != (void *)(buf + i)) bad++; }
      for (i = 0; i < 4; i++) { s[0](40, (void *)(buf + 7)); p = g[i](40); s[0](40, p); CHECK(p == (void *)(buf + 7), "keymgr get stub returns the stored pointer"); }
      s[0](40, 0); }
    /* dlsym / dlopen */
    { void *(*ds)(void *, const char *) = (void *(*)(void *, const char *))F(OFF_PIC_JUMP_DLSYM_16B4); void *(*dof)(const char *, int) = (void *(*)(const char *, int))F(OFF_PIC_JUMP_DLOPEN_16F4);
      CHECK(ds(RTLD_DEFAULT, "malloc") == dlsym(RTLD_DEFAULT, "malloc") && ds(RTLD_DEFAULT, "malloc") != 0, "16b4 dlsym stub");
      p = dof("/usr/lib/libSystem.dylib", RTLD_NOW); CHECK(p != 0 && p == dlopen("/usr/lib/libSystem.dylib", RTLD_NOW), "16f4 dlopen stub"); }
    /* calloc / malloc / free */
    { void *(*c)(size_t, size_t) = (void *(*)(size_t, size_t))F(OFF_PIC_JUMP_CALLOC_1714); void *(*m1)(size_t) = (void *(*)(size_t))F(OFF_PIC_JUMP_MALLOC_1880), *(*m2)(size_t) = (void *(*)(size_t))F(OFF_PIC_JUMP_MALLOC_1F78); void (*fr)(void *) = (void (*)(void *))F(OFF_PIC_JUMP_FREE_19E4);
      unsigned char *z = c(16, 4); for (i = 0; i < 64; i++) if (z[i]) break; CHECK(z && i == 64, "1714 calloc stub zeroed 64 bytes");
      p = m1(64); q = m2(64); memset(p, 0x5a, 64); memset(q, 0xa5, 64); CHECK(p && q && p != q && ((unsigned char *)p)[63] == 0x5a && ((unsigned char *)q)[63] == 0xa5, "1880/1f78 malloc stubs");
      fr(z); fr(p); fr(q); CHECK(1, "19e4 free stub returned"); }
    /* internal-target stubs: get_globals (no args), atexit_common (entry {fn,kind,arg}, dso), add_routine, run_routines */
    { void *(*gg)(void) = (void *(*)(void))F(OFF_PIC_JUMP_GET_GLOBALS_1FD8); void *g = gg(), *g2 = ((void *(*)(void))(a + 0x1464 - 0x2100))();
      printf("get_globals stub %p direct %p third %p\n", g, g2, gg()); CHECK(g != 0 && g2 != 0 && memcmp(g, g2, 0x14) == 0, "1fd8 get_globals stub returns an equal 0x14-byte globals block as the direct call (fresh block per call: keymgr key 14 not stored)");
      { unsigned e1[3] = { (unsigned)h1, 0, 0 }, e2[3] = { (unsigned)h2, 0, 0 };
        int (*ac1)(void *, void *) = (int (*)(void *, void *))F(OFF_PIC_JUMP_ATEXIT_COMMON_2058), (*ac2)(void *, void *) = (int (*)(void *, void *))F(OFF_PIC_JUMP_ATEXIT_COMMON_20D4);
        printf("atexit_common stub 2058 rc %d, stub 20d4 rc %d (h1, h2 registered, expect RUN h2 then RUN h1 at exit)\n", ac1(e1, 0), ac2(e2, 0)); } }
    probe_stub("done"); fflush(stdout);
    printf("bad=%d\n", bad); return bad ? 1 : 0;
}
