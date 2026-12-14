/* safe_fork.h - fork()/kill() wrappers for the fuzz and test harnesses (issue: unchecked fork() < 0).
 *
 * fnf_fork(where, line, a, b): fork(); on failure (EAGAIN/ENOMEM: the per-user process cap, kern.maxprocperuid) retry up to 3 times with a 100 ms sleep, then
 * abort the WHOLE run loudly: message on stderr naming the call site and the caller's trial numbers (a, b), exit status 2. Never returns -1, so a failed fork can no
 * longer be recorded as a trial with status 99 (and silently agree when both sides fail).
 * fnf_kill(pid, sig): never signals pid <= 0 (kill(0, ..) is the whole process group, kill(-1, ..) every process of the user); returns -1 and does nothing.
 * FNF_REAL_FORK / FNF_REAL_KILL / FNF_SLEEP_US can be defined before inclusion (safe_fork_test.c stubs them). */
#ifndef SAFE_FORK_H
#define SAFE_FORK_H
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#ifndef FNF_REAL_FORK
#define FNF_REAL_FORK() fork()
#endif
#ifndef FNF_REAL_KILL
#define FNF_REAL_KILL(p, s) kill((p), (s))
#endif
#ifndef FNF_SLEEP_US
#define FNF_SLEEP_US 100000
#endif
static pid_t fnf_fork(const char *where, int line, long a, long b) {
    int tries;
    for (tries = 0; tries < 4; tries++) {
        pid_t p = FNF_REAL_FORK();
        if (p >= 0) return p;
        int e = errno;
        if (tries < 3) { usleep(FNF_SLEEP_US); continue; }
        fflush(stdout);
        fprintf(stderr, "FATAL: fork() failed on all %d attempts (errno %d: %s) at %s:%d, trial context %ld %ld; aborting the run (no result may be trusted from this trial on). Per-user process cap?\n",
                tries + 1, e, strerror(e), where, line, a, b);
        exit(2);
    }
    exit(2);
}
static int fnf_kill(pid_t p, int sig) { if (p <= 0) return -1; return FNF_REAL_KILL(p, sig); }
#endif
