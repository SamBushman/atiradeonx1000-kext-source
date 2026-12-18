#!/bin/sh
# perf_p2_run.sh BINDIR OUTFILE [iterations]: run the four P2 microbenchmarks once (one "visit") in a fixed order, METRIC lines + IMAGE lines appended to OUTFILE.
# NOT to be run on the G5 until the coordinator says it is free (GL runs). One visit = about 4 min; the PERF_PLAN driver repeats it 10x per userspace set (ABBA).
B=$1; O=$2; N=${3:-200}; [ -d "$B" ] && [ -n "$O" ] || { echo "usage: perf_p2_run.sh BINDIR OUTFILE [iterations]"; exit 2; }
ulimit -u 280
for p in perf_p2_shader perf_p2_readback perf_p2_arbprog perf_p2_dlist; do
  echo "=== $p `date`" >> "$O"; "$B/$p" $N >> "$O" 2>&1; echo "=== $p rc=$?" >> "$O"
done
