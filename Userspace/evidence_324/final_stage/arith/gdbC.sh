#!/bin/sh
export PATH=/usr/local/bin:$PATH; cd $HOME/rung3/glslcc || exit 1
cat > gdbC.cmd <<'X'
run
bt 12
info registers pc lr r3 r4 r5 r30 r31
x/6i $pc
quit
X
export GLSLEXEC_UNI="u=0.3,0.7,2.3,0.4"
( DYLD_LIBRARY_PATH=$1 gdb -batch -x gdbC.cmd --args ./glslexec4 out/ar_x arithw2/c2b_if_no_continue.frag > gdbC.$2.out 2>&1 & P=$!; i=0; while [ $i -lt 120 ] && kill -0 $P 2>/dev/null; do sleep 2; i=$((i+2)); done; kill $P 2>/dev/null )
grep -a -A40 "Program received" gdbC.$2.out | head -40 | cut -c1-150
