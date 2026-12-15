#!/bin/sh
# loadcmds_test.sh STOCKDIR REBUILTDIR  - D32 (backport #25): every rebuilt userspace image has no load command the stock image lacks
# (ld64 adds LC_UUID / LC_SEGMENT_SPLIT_INFO by default; Tiger's own ld rejects such dylibs). Pairs: same file name in both dirs.
# Run on the Tiger G5: sh loadcmds_test.sh /Library/ATIRadeonX1000-Rebuilt/stock /Library/ATIRadeonX1000-Rebuilt/gl2
S=$1; R=$2; bad=0; n=0
for f in libGL.dylib libGLProgrammability.dylib gleng_GLEngine gld_ATIRadeonX1000GLDriver ga_ATIRadeonX1000GA va_ATIRadeonX1000VADriver; do
  [ -f $S/$f ] && [ -f $R/$f ] || { echo "SKIP $f (missing)"; continue; }
  otool -l $S/$f 2>/dev/null | awk '/^ *cmd LC_|^ *cmd [0-9]/{print $2}' | sort -u > /tmp/lc_s.$$
  otool -l $R/$f 2>/dev/null | awk '/^ *cmd LC_|^ *cmd [0-9]/{print $2}' | sort -u > /tmp/lc_r.$$
  [ -s /tmp/lc_s.$$ ] && [ -s /tmp/lc_r.$$ ] || { echo "WRONG $f: otool printed no load commands"; bad=`expr $bad + 1`; continue; }
  extra=`comm -13 /tmp/lc_s.$$ /tmp/lc_r.$$ | tr '\n' ' '`; n=`expr $n + 1`
  if [ -z "$extra" ]; then echo "OK    $f: rebuilt commands = `tr '\n' ' ' < /tmp/lc_r.$$`"; else echo "WRONG $f: rebuilt has extra load commands: $extra"; bad=`expr $bad + 1`; fi
done
rm -f /tmp/lc_s.$$ /tmp/lc_r.$$
echo "RESULT: `[ $bad = 0 ] && [ $n -gt 0 ] && echo PASS || echo FAIL` ($bad wrong of $n images)"; [ $bad = 0 ] && [ $n -gt 0 ]
