#!/bin/sh
# codegen_gate.sh [host=G5] IMAGE... (paths relative to the host's home, e.g. rung3/gleng_<tag>/gleng_link/GLEngine_rebuilt) - code-model gate for a rebuilt GLDriver/GLEngine image (issue #315). Run after every image build (checklist of the userspace parity method).
# The static code model (-fno-pic -mno-dynamic-no-pic) reaches every corpus global with direct lis/lo16 addressing: the image must contain NO __nl_symbol_ptr entries (an image built
# with -mdynamic-no-pic had 1862 (GLDriver) / 3237 (GLEngine) and its program-switch+draw path was 12.6 % slower than stock). Prints entries and __text size; exit 1 if any image has entries.
# Speed gate that goes with it: Tests/userspace/perf_gl_progcpu (mode 0: <= 5.6 us per pair; stock 5.18, static 5.46, -mdynamic-no-pic 5.82; stable to 0.01 us).
H=G5; case "$1" in G5|G4) H=$1; shift;; esac; rc=0
for img in "$@"; do
  nl=$(ssh $H "export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:\$PATH; cd; otool -l $img | grep -A4 'sectname __nl_symbol_ptr' | grep ' size' | head -1" | awk '{print $2}')
  tx=$(ssh $H "export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:\$PATH; cd; otool -l $img | grep -A4 'sectname __text' | grep ' size' | head -1" | awk '{print $2}')
  [ -z "$tx" ] && { echo "GATE FAIL: cannot read $img"; rc=1; continue; }
  n=0; [ -n "$nl" ] && n=$(( ($nl) / 4 ))
  echo "$img: nl_symbol_ptr entries $n, __text $tx"
  [ "$n" -gt 0 ] && { echo "GATE FAIL: $img has non-lazy pointers (built with -mdynamic-no-pic / -fPIC?)"; rc=1; }
done
exit $rc
