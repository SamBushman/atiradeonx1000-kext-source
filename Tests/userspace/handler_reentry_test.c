/* handler_reentry_test.c - model test for #343 (handler must not reach dyld). Builds anywhere: cc -o handler_reentry_test handler_reentry_test.c && ./handler_reentry_test
 * MODEL, not dyld itself: `binder()` stands for dyld's lazy-binding routine (bindLazySymbol): it is NOT re-entrant (a busy flag; entering it while busy spins forever, as the G5 gdb
 * backtraces showed). `lazy_getenv()` is a lazy stub: its first call goes through binder(). The test runs main code that is inside binder() when SIGALRM arrives:
 *   OLD handler  = report() as before: calls getenv through the lazy stub, reads FNFUZZ_* at signal time -> re-enters binder() -> hangs (the test's own watchdog kills it, PASS = hang seen).
 *   NEW handler  = report() as in the fix: env read once before the alarm (cfg), libc through pre-bound pointers (no stub) -> finishes, writes its result, exits 0.
 * Each case runs in a forked child; the parent waits at most 2 s, then SIGKILLs by pid (never pkill). What the model shows: the failure mechanism and that the fix removes the path.
 * What it does not show: that dyld on Tiger behaves exactly so (that is the gdb observation on rows 221 / _evaluateImageUnits); the fnfuzz.c change itself is checked by the G5 build + difftest. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <time.h>
static volatile int binder_busy, stub_bound;
static void binder(void) { if (binder_busy) for (;;) ; binder_busy = 1; struct timespec ts = { 0, 300000000 }; nanosleep(&ts, 0); /* long enough for SIGALRM to land inside */ stub_bound = 1; binder_busy = 0; }
static char *lazy_getenv(const char *n) { if (!stub_bound) binder(); return getenv(n); }   /* the lazy stub */
static int cfg_verbose; static ssize_t (*pre_write)(int, const void *, size_t) = write;      /* new: read once, bound at load */
static int g_fd;
static void report_old(void) { int v = lazy_getenv("FNFUZZ_VERBOSE") != NULL; (void)v; (void)!write(g_fd, "R", 1); _exit(0); }
static void report_new(void) { (void)cfg_verbose; (void)!pre_write(g_fd, "R", 1); _exit(0); }
static int use_new;
static void on_alarm(int s) { (void)s; if (use_new) report_new(); else report_old(); }
static int run_case(int new_handler) {
    int p[2]; if (pipe(p)) return -1; g_fd = p[1];
    pid_t c = fork();
    if (c == 0) { use_new = new_handler; stub_bound = 0;
        if (new_handler) cfg_verbose = getenv("FNFUZZ_VERBOSE") != NULL;   /* the fix: env read before the alarm is armed */
        signal(SIGALRM, on_alarm); ualarm(100000, 0); binder(); /* main code is inside the binder when the alarm fires */ pause(); _exit(3); }
    int st = 0, waited = 0; for (int i = 0; i < 20; i++) { if (waitpid(c, &st, WNOHANG) == c) { waited = 1; break; } usleep(100000); }
    if (!waited) { kill(c, SIGKILL); waitpid(c, &st, 0); close(p[0]); close(p[1]); return 1; }   /* hang */
    char b = 0; (void)!read(p[0], &b, 1); close(p[0]); close(p[1]);
    return (WIFEXITED(st) && WEXITSTATUS(st) == 0 && b == 'R') ? 0 : 2;   /* 0 = handler finished and reported */
}
int main(void) {
    int bad = 0, o = run_case(0), n = run_case(1);
    printf("old handler: %s\n", o == 1 ? "HUNG (killed by test watchdog after 2 s) - the #343 mechanism reproduced" : o == 0 ? "finished (mechanism NOT reproduced)" : "unexpected");
    printf("new handler: %s\n", n == 0 ? "finished, result written, exit 0" : n == 1 ? "HUNG" : "unexpected");
    if (o != 1) bad++;
    if (n != 0) bad++;
    printf(bad ? "handler_reentry_test: %d FAILED\n" : "handler_reentry_test: PASS\n", bad);
    return bad != 0;
}
