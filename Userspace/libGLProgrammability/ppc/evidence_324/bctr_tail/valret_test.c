/* valret_test.c IMAGE : the value-returning libGL API entries (GL prototypes: return type != void) through a fake context whose every dispatch slot is a function returning 0x5A5A0001.
   A stub that tail-calls through the dispatch table must return that value to its caller (#324/#333, thunks dropped as `call; return;`). Prints name=value per entry; stock vs rebuilt must agree. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <alloca.h>
#include <signal.h>
#include <setjmp.h>
static unsigned ctx[0x4000 / 4] __attribute__((aligned(64)));
static jmp_buf jb; static void onsig(int s) { longjmp(jb, s); }
static unsigned marker(void) { return 0x5A5A0001; }
static volatile unsigned RES;
static void call_deep(unsigned (*f)(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned), void **cc) {
    volatile char *pad = alloca(64);
    unsigned sp = (unsigned)&pad;
    if ((sp & 0xfff) < 0xa00) { call_deep(f, cc); return; }
    ctx[0xab0 / 4] = sp - 0x100; *cc = ctx;
    RES = f(1, 2, 3, 4, 5, 6);
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IOLBF, 0);
    void *L = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL); if (!L) { printf("DLOPEN FAILED %s\n", dlerror()); return 2; }
    void **cc = dlsym(L, "gll_cc"); if (!cc) { printf("NO gll_cc\n"); return 2; }
    for (int i = 0; i < 0x4000 / 4; i++) ctx[i] = (unsigned)marker;
    signal(SIGSEGV, onsig); signal(SIGBUS, onsig); signal(SIGILL, onsig);
    char line[128];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = 0; if (!line[0]) continue;
        void *f = dlsym(L, line); if (!f) { printf("%s: NOSYM\n", line); continue; }
        int s = setjmp(jb);
        if (s) { printf("%s: SIGNAL %d\n", line, s); continue; }
        call_deep(f, cc);
        printf("%s: %08x\n", line, RES);
    }
    return 0;
}
