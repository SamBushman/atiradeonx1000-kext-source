#!/bin/sh
# fork G Dec 19: under the current set, find the GLDriver bundle load base (gdb info sharedlibrary after glClear break)
cd $HOME/rung3/glslcc
cat > g108s1.cmd <<EOF
set breakpoint pending on
break glClear
run
info sharedlibrary
quit
EOF
( gdb -batch -x g108s1.cmd --args ./glslexec3 out/t Tests/userspace/glsl_corpus/108_bi_common.frag > g108s1.out 2>&1 & P=$!; i=0; while [ $i -lt 60 ] && kill -0 $P 2>/dev/null; do sleep 2; i=$((i+2)); done; kill $P 2>/dev/null )
grep -a -i "GLDriver" g108s1.out | head -5
