#!/bin/sh
# runexec.sh SET [files...] (fork G, Dec 19): one glslexec process per file so a driver crash (glprog InlineFunctionsBranch, seen on gl2 Dec 19) is recorded as CRASH and does not end the run. Output out/exec_SET.txt, pixels out/px_SET/.
cd $HOME/rung3/glslcc || exit 1; SET=$1; shift; O=out/exec_$SET.txt; mkdir -p out/px_$SET; : > $O
C=Tests/userspace/glsl_corpus; [ $# -eq 0 ] && set -- $C/*.frag $C/*.vert
hdr=0
for f in "$@"; do
  ./glslexec out/px_$SET $f > out/t1.txt 2> out/t1.err & P=$!; i=0
  while [ $i -lt 20 ] && kill -0 $P 2>/dev/null; do sleep 1; i=$((i+1)); done
  if kill -0 $P 2>/dev/null; then kill $P; wait $P 2>/dev/null; rc=HANG; else wait $P; rc=$?; fi
  if [ $hdr = 0 ]; then grep -a "^GL_\|^drawable\|^selftest" out/t1.txt >> $O; hdr=1; fi
  b=`basename $f`; if grep -a -q "^== " out/t1.txt; then grep -a -A5 "^== " out/t1.txt | grep -a -v "^--" >> $O; else echo "== $b" >> $O; fi
  [ "$rc" = 0 ] || echo "CRASH rc=$rc" >> $O
done
echo "done `grep -a -c '^== ' $O` files"
