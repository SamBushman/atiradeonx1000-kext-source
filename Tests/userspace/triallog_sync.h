/* triallog_sync.h - when FNFUZZ_TRIALLOG fsyncs. FNFUZZ_TRIALLOG_EVERY=N: write() the line before every fork as always (survives a harness crash), but fsync only every Nth trial.
 * Default (unset, empty, 0, negative, not a number) = 1 = fsync before every fork, the behaviour before this knob. After a kernel halt the last (N-1) lines may be missing from the
 * disk: the halted trial is then identified only to within the last N trials. */
#ifndef TRIALLOG_SYNC_H
#define TRIALLOG_SYNC_H
#include <stdlib.h>
static int triallog_every(const char *s) { long v = s ? strtol(s, NULL, 10) : 1; return v < 1 ? 1 : (v > 1000000 ? 1000000 : (int)v); }
static int triallog_sync_now(unsigned long nrun, int every) { return every <= 1 || nrun % (unsigned long)every == 0; }
#endif
