#!/bin/sh
cd $HOME/rung3/glslcc || exit 1; S=$1; mkdir -p out/ar_$S; O=out/arithB_$S.txt; : > $O
for f in arithb/*.frag; do echo "## `basename $f`" >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S $f 2>&1 | grep -a '^render\|^skip' | head -2 >> $O; done
