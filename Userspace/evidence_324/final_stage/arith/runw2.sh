#!/bin/sh
cd $HOME/rung3/glslcc || exit 1; S=$1; mkdir -p out/ar_$S; O=out/arithW2_$S.txt; : > $O
for f in arithw2/*.frag; do echo "## `basename $f`" >> $O; GLSLEXEC_UNI="u=0.3,0.7,2.3,0.4" ./glslexec4 out/ar_$S $f 2>&1 | grep -a '^render\|^skip' | head -2 >> $O; done
