#!/bin/sh
# run_matrix.sh [-b] [-n PATTERN] OUTDIR   - build (once, into OUTDIR/bin) and run every gm_*.c, write OUTDIR/results.tsv
#   results.tsv columns: name, hash (color[:depth][:stencil]:err:glsl as printed by the program), rc   (rc 0 = ran; 3 = context/pbuffer failure; 124 = watchdog; 139/138 = crash)
#   -b  build only; -n PATTERN  only programs whose name contains PATTERN (default all).  Env: GM_TIMEOUT seconds (default 30), GM_CC (default gcc), GM_JOBS (compile jobs, default 2, max 3).
# Rules: runs one program at a time (GL on the shared X1900); watchdog kills by PID only; ulimit -u 280.
ulimit -u 280
BUILD_ONLY=0; PAT=""
while [ $# -gt 1 ]; do case $1 in -b) BUILD_ONLY=1; shift;; -n) PAT=$2; shift 2;; *) break;; esac; done
OUT=${1:?usage: run_matrix.sh [-b] [-n PATTERN] OUTDIR}
HERE=`cd \`dirname $0\` && pwd`; CC=${GM_CC:-gcc}; TO=${GM_TIMEOUT:-30}; JOBS=${GM_JOBS:-2}
mkdir -p $OUT/bin $OUT/log; : > $OUT/build.err
list=`ls $HERE/gm_*.c | sed 's|.*/||; s|\.c$||'`
# one source of truth: the program list is programs.tsv (header + one line per program); tool_*.c (decode tools) are not matrix programs
exp=`awk 'NR>1' $HERE/programs.tsv | wc -l | tr -d ' '`; got=`echo "$list" | wc -l | tr -d ' '`
[ "$exp" = "$got" ] || { echo "run_matrix: $got gm_*.c but programs.tsv lists $exp - regenerate (gen_matrix.py) or fix the tree" >&2; exit 2; }
[ -n "$PAT" ] && list=`echo "$list" | grep -F "$PAT"`
# build, at most JOBS compiles at a time
n=0
for p in $list; do
  if [ ! -x $OUT/bin/$p ] || [ $HERE/$p.c -nt $OUT/bin/$p ] || [ $HERE/gm_common.h -nt $OUT/bin/$p ]; then
    ( $CC -std=gnu99 -I$HERE -o $OUT/bin/$p $HERE/$p.c -framework OpenGL > $OUT/log/$p.build 2>&1 || echo "BUILDFAIL $p" >> $OUT/build.err ) &
    n=`expr $n + 1`; if [ $n -ge $JOBS ]; then wait; n=0; fi
  fi
done
wait
if [ -s $OUT/build.err ]; then echo "build failures:"; cat $OUT/build.err; fi
[ $BUILD_ONLY = 1 ] && exit 0
runpass() {  # runpass TAG ORDER... : run each program once, write TAG.tsv (name, hash, rc)
  tag=$1; shift
  : > $OUT/$tag.tsv
  for p in "$@"; do
    if [ ! -x $OUT/bin/$p ]; then printf '%s\t%s\t%s\n' $p NOBUILD 127 >> $OUT/$tag.tsv; continue; fi
    ( $OUT/bin/$p > $OUT/log/$p.out 2> $OUT/log/$p.err; echo $? > $OUT/log/$p.rc ) &
    pid=$!; t=0
    while kill -0 $pid 2>/dev/null; do
      if [ $t -ge $TO ]; then kill $pid 2>/dev/null; sleep 1; kill -9 $pid 2>/dev/null; echo 124 > $OUT/log/$p.rc; break; fi
      sleep 1; t=`expr $t + 1`
    done
    wait $pid 2>/dev/null
    rc=`cat $OUT/log/$p.rc 2>/dev/null`; [ -z "$rc" ] && rc=999
    line=`grep '^GMRESULT' $OUT/log/$p.out | head -1`
    if [ -n "$line" ]; then
      hash=`echo "$line" | awk '{ h=""; for (i=3;i<=NF;i++) { if ($i ~ /^devs=/) break; sub(/^[a-z]+=/,"",$i); h = h (h==""?"":":") $i } print h }'`
    else hash=NORESULT; fi
    printf '%s\t%s\t%s\n' $p "$hash" $rc >> $OUT/$tag.tsv
  done
}
# STABILITY GATE: pass 1 in name order, pass 2 in reverse order (other GL work in between); a program counts only when both passes give the same hash.
# Unstable programs get hash UNSTABLE:<h1>/<h2> in results.tsv and are listed in unstable.txt. GM_STABLE=0 runs a single pass.
runpass pass1 $list
if [ "${GM_STABLE:-1}" = 1 ]; then
  rev=`echo "$list" | awk '{a[NR]=$0} END{for(i=NR;i>=1;i--) print a[i]}'`
  runpass pass2 $rev
  { echo "# name	hash	rc	(host `uname -n`, `date '+%Y-%m-%d %H:%M:%S'`; stable = pass1 == pass2)"; : ; } > $OUT/results.tsv.new
  : > $OUT/unstable.txt
  awk -F'\t' 'NR==FNR{h2[$1]=$2; r2[$1]=$3; next} { if ($2==h2[$1] && $3==r2[$1]) print $1"\t"$2"\t"$3; else { print $1"\tUNSTABLE:"$2"/"h2[$1]"\t"$3; print $1 > "'$OUT'/unstable.txt" } }' $OUT/pass2.tsv $OUT/pass1.tsv >> $OUT/results.tsv.new
else
  { echo "# name	hash	rc	(host `uname -n`, `date '+%Y-%m-%d %H:%M:%S'`; single pass)"; cat $OUT/pass1.tsv; } > $OUT/results.tsv.new
fi
mv $OUT/results.tsv.new $OUT/results.tsv
echo "done: `grep -vc '^#' $OUT/results.tsv` programs, `[ -f $OUT/unstable.txt ] && wc -l < $OUT/unstable.txt` unstable, `awk -F'\t' '$3!=0' $OUT/results.tsv | grep -vc '^#'` with rc != 0 (see $OUT/results.tsv)"
