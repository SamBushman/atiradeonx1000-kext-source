#!/bin/sh
# fork G Dec 19: dynamic-index variants for t16 (stock window runs the 1.10 one; head runs all). usage: t16_runner.sh SET
cd $HOME/rung3/glslcc; S=$1; D=t16v; mkdir -p out/pxv_$S; : > out/t16v_$S.txt
for f in $D/t16_110_dyn_local.frag $D/t16_120_const_idx.frag $D/t16_120_uniform_arr_idx.frag $D/t16_120_loop_idx.frag; do echo "## $f" >> out/t16v_$S.txt; GLSLEXEC_UNI="k=2;a=0.1,0.2,0.3,0.4" ./glslexec2 out/pxv_$S $f 2>&1 | grep -a "^render\|^skip" >> out/t16v_$S.txt; done
for f in f120/Tests/userspace/glsl_corpus/glsl120/t16_array_dynamic_index.frag f120/Tests/userspace/glsl_corpus/glsl120/t18_uniform_matrix_nonsquare.frag; do echo "## $f" >> out/t16v_$S.txt; GLSLEXEC_UNI="k=2;m=0.1,0.2,0.3,0.4,0.5,0.6" ./glslexec2 out/pxv_$S $f 2>&1 | grep -a "^render\|^skip\|no-entry" >> out/t16v_$S.txt; done; echo done
