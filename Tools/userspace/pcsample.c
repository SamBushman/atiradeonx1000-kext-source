/* pcsample.c - in-process program-counter sampler for the Tiger PPC G5 (issue #315): a helper thread suspends the thread that loaded the dylib every $PCS_US microseconds
 * (default 300), reads srr0 with thread_get_state and resumes it; the PCs are kept in memory and written at exit to $PCS_OUT as `PC <hex>` lines followed by one
 * `IMG <header> <slide> <path>` line per loaded image (so a stock, stripped binary is resolved offline from the corpus function-address comments minus the slide).
 * Only active when $PCS_OUT is set and the process name contains $PCS_PROG. Build: gcc -arch ppc -dynamiclib -o pcsample.dylib pcsample.c -lpthread */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#define MAXS 2000000
static unsigned long g_pc[MAXS]; static long g_n = 0; static mach_port_t g_main; static volatile int g_stop = 0; static int g_us = 300; static pthread_t g_th;
static void *run(void *a) {
    while (!g_stop) {
        ppc_thread_state_t st; mach_msg_type_number_t cnt = PPC_THREAD_STATE_COUNT;
        usleep(g_us + (unsigned)(rand() % (g_us)));
        if (thread_suspend(g_main) != KERN_SUCCESS) continue;
        if (thread_get_state(g_main, PPC_THREAD_STATE, (thread_state_t)&st, &cnt) == KERN_SUCCESS && g_n < MAXS) g_pc[g_n++] = st.srr0;
        thread_resume(g_main);
    }
    return 0;
}
static void dump(void) {
    const char *o = getenv("PCS_OUT"); FILE *f; unsigned i, n; g_stop = 1; pthread_join(g_th, 0);
    if (!o || !(f = fopen(o, "w"))) return;
    for (long k = 0; k < g_n; k++) fprintf(f, "PC %lx\n", g_pc[k]);
    n = _dyld_image_count();
    for (i = 0; i < n; i++) fprintf(f, "IMG %lx %lx %s\n", (unsigned long)_dyld_get_image_header(i), (unsigned long)_dyld_get_image_vmaddr_slide(i), _dyld_get_image_name(i));
    fclose(f);
}
__attribute__((constructor)) static void init(void) {
    const char *o = getenv("PCS_OUT"), *p = getenv("PCS_PROG"), *e = getenv("PCS_US"); extern char **NXArgv; (void)NXArgv;
    if (!o) return; if (e) g_us = atoi(e);
    if (p) { char ex[1024]; uint32_t sz = sizeof ex; if (_NSGetExecutablePath(ex, &sz) != 0 || !strstr(ex, p)) return; }
    srand(getpid()); g_main = mach_thread_self(); atexit(dump); pthread_create(&g_th, 0, run, 0);
}
