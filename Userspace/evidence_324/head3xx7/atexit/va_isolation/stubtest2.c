/* stubtest2.c - remaining 5 pic_jump stubs (check_cxa_atexit 1694, find_atexit_10_3 16d4, add_routine 1fb8, run_routines 1b5c/1c98). Transfer to the recorded target is shown by gdb breakpoints on stub and target (stub2.gdb). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <signal.h>
#include <setjmp.h>
#include "stub_offsets.h"
static sigjmp_buf jb;
static void onsig(int s) { siglongjmp(jb, s); }
static int lookup_ok_calls, lookup_fail_calls, fb_calls;
static int lookup_fail(const char *n, void **o, void **o2) { lookup_fail_calls++; return 0; }
static int fallback(void **o) { fb_calls++; *o = (void *)fallback; return 0; }
static void h1(void) { printf("RUN h1\n"); fflush(stdout); }
void __attribute__((noinline)) probe_ready(char *base) { __asm__ volatile(""); }
static int guarded(const char *name, int (*f)(void *, void *), void *a1, void *a2) {
    int r, s = sigsetjmp(jb, 1);
    if (!s) { r = f(a1, a2); printf("%s returned %d\n", name, r); }
    else printf("%s faulted with signal %d (after the transfer: the callee ran with the test args)\n", name, s);
    fflush(stdout); return s;
}
int main(int argc, char **argv) {
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); char *a = (char *)dlsym(L, "AVACreateRenderer"); unsigned *e; void *g;
    signal(SIGSEGV, onsig); signal(SIGBUS, onsig);
    probe_ready(a - 0x2100);
    g = ((void *(*)(void))(a + OFF_PIC_JUMP_GET_GLOBALS_1FD8))();
    e = calloc(3, 4); e[0] = (unsigned)h1;
    guarded("add_routine stub 1fb8", (int (*)(void *, void *))(a + OFF_PIC_JUMP_ADD_ROUTINE_1FB8), g, e);
    guarded("run_routines stub 1b5c", (int (*)(void *, void *))(a + OFF_PIC_JUMP_RUN_ROUTINES_1B5C), g, 0);
    guarded("run_routines stub 1c98", (int (*)(void *, void *))(a + OFF_PIC_JUMP_RUN_ROUTINES_1C98), g, 0);
    { int r = ((int (*)(void *, void *))(a + OFF_PIC_JUMP_CHECK_CXA_ATEXIT_1694))((void *)(a + OFF_PIC_JUMP_DYLD_FUNC_LOOKUP_1444), (void *)fallback); printf("check_cxa_atexit stub 1694 with the real dyld_func_lookup stub: returned %#x (0xffff = __cxa_atexit found)\n", r);
      r = ((int (*)(void *, void *))(a + OFF_PIC_JUMP_CHECK_CXA_ATEXIT_1694))((void *)lookup_fail, (void *)fallback); printf("check_cxa_atexit stub 1694 with failing lookup: returned %#x, fallback calls %d\n", r, fb_calls); fflush(stdout); }
    { int r = ((int (*)(void))(a + OFF_PIC_JUMP_FIND_ATEXIT_10_3_16D4))(); printf("find_atexit_10_3 stub 16d4 returned %#x\n", r); fflush(stdout); }
    { int r = ((int (*)(void (*)(void)))(a + 0x1bbc - 0x2100))(h1); printf("our_atexit (direct, 0x1bbc) returned %d\n", r); fflush(stdout); }
    return 0;
}
