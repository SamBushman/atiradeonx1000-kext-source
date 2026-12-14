/* triallog_sync_test.c - stub-style check of triallog_sync.h: the default path (unset/empty/0/negative/garbage) syncs on every trial; EVERY=20 syncs exactly on 20, 40, ...  cc -o t triallog_sync_test.c && ./t */
#include <stdio.h>
#include "triallog_sync.h"
int main(void) {
    int bad = 0; unsigned long n; int k;
    const char *def[] = { NULL, "", "0", "-5", "abc", "1" };
    for (k = 0; k < 6; k++) { int e = triallog_every(def[k]); if (e != 1) { printf("FAIL default %d -> %d\n", k, e); bad++; } for (n = 1; n <= 100; n++) if (!triallog_sync_now(n, e)) { printf("FAIL default path skips a sync at trial %lu\n", n); bad++; break; } }
    { int e = triallog_every("20"); int cnt = 0; for (n = 1; n <= 100; n++) { int s = triallog_sync_now(n, e); if (s) cnt++; if (s != (n % 20 == 0)) { printf("FAIL every20 at %lu\n", n); bad++; } } if (cnt != 5) { printf("FAIL count %d\n", cnt); bad++; } }
    if (triallog_every("99999999999") != 1000000) { printf("FAIL clamp\n"); bad++; }
    printf(bad ? "triallog_sync_test: %d FAILED\n" : "triallog_sync_test: PASS\n", bad);
    return bad != 0;
}
