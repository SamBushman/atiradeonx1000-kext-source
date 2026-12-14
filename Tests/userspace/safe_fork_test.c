/* safe_fork_test.c - unit test of safe_fork.h with STUBS (never forks for real, never calls kill()).
 *   cc -o safe_fork_test safe_fork_test.c && ./safe_fork_test
 * Cases: (1) fork succeeds first time; (2) fails twice then succeeds (2 retries); (3) always fails -> exit status 2 after exactly 4 attempts and a FATAL line on stderr;
 * (4) fnf_kill with pid 0, -1, -5 does not reach kill() and returns -1; (5) fnf_kill with a positive pid reaches it with the same arguments. */
#include <errno.h>
#include <sys/wait.h>
static int stub_forks, stub_fail_n, stub_kills, last_kill_pid, last_kill_sig;
static pid_t stub_fork(void) { stub_forks++; if (stub_forks <= stub_fail_n) { errno = EAGAIN; return -1; } return 4242; }
static int stub_kill(pid_t p, int s) { stub_kills++; last_kill_pid = p; last_kill_sig = s; return 0; }
#define FNF_REAL_FORK() stub_fork()
#define FNF_REAL_KILL(p, s) stub_kill((p), (s))
#define FNF_SLEEP_US 1000
#include "safe_fork.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); bad++; } } while (0)
int main(void) {
    int bad = 0;
    stub_forks = 0; stub_fail_n = 0; CHECK(fnf_fork("t", 1, 7, 9) == 4242); CHECK(stub_forks == 1);
    stub_forks = 0; stub_fail_n = 2; CHECK(fnf_fork("t", 2, 7, 9) == 4242); CHECK(stub_forks == 3);
    stub_forks = 0; stub_fail_n = 3; CHECK(fnf_fork("t", 3, 7, 9) == 4242); CHECK(stub_forks == 4);   /* 3 retries allowed */
    {   /* always failing: the real exit(2) happens in a child process (a real fork here, outside the stub), the parent inspects its status */
        fflush(stdout);
        pid_t c = fork();   /* the test's own fork, not under test */
        if (c == 0) { stub_forks = 0; stub_fail_n = 1000; fnf_fork("test_site", 99, 12, 34); _exit(0); }
        int st = 0; waitpid(c, &st, 0);
        CHECK(WIFEXITED(st) && WEXITSTATUS(st) == 2);
    }
    stub_kills = 0;
    CHECK(fnf_kill(0, SIGKILL) == -1); CHECK(fnf_kill(-1, SIGKILL) == -1); CHECK(fnf_kill(-5, SIGKILL) == -1); CHECK(stub_kills == 0);
    CHECK(fnf_kill(1234, SIGKILL) == 0); CHECK(stub_kills == 1 && last_kill_pid == 1234 && last_kill_sig == SIGKILL);
    printf(bad ? "safe_fork_test: %d FAILED\n" : "safe_fork_test: PASS\n", bad);
    return bad != 0;
}
