#!/bin/sh
# Tests/with_gl_holder.sh CMD [ARGS...] - run CMD while a gl_holder process keeps one live GL context (keeps the kext's command-buffer ring warm; see gl_holder.c and
# Tests/evidence/perf_bistable_dec03.md). Use for EVERY benchmark that creates/destroys GL contexts, stock and rebuilt alike. Environment (GLD_REDIRECT_*, DYLD_*) is inherited,
# so the holder runs on the same userspace as CMD. Needs ./gl_holder next to this script (built by build_all.sh). Exit status = CMD's.
D=`dirname "$0"`; R=${TMPDIR:-/tmp}/glholder.$$.ready; rm -f "$R"
"$D/gl_holder" "$R" > /dev/null 2>&1 &
H=$!
n=0; while [ ! -f "$R" ]; do
  n=`expr $n + 1`; [ $n -gt 100 ] && { echo "with_gl_holder: holder did not become ready" >&2; kill $H 2>/dev/null; exit 99; }
  kill -0 $H 2>/dev/null || { echo "with_gl_holder: holder exited" >&2; exit 98; }
  sleep 1
done
"$@"; rc=$?
kill $H 2>/dev/null; wait $H 2>/dev/null; rm -f "$R"
exit $rc
