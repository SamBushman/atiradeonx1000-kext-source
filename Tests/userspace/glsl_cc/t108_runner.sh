#!/bin/sh
# fork G Dec 19: which component makes 108_bi_common exit() in ilRewriteForTextureState? usage t108_runner.sh SET
cd $HOME/rung3/glslcc; S=$1; O=out/t108_$S.txt; mkdir -p out/pxm_$S; : > $O
for f in Tests/userspace/glsl_corpus/108_bi_common.frag Tests/userspace/glsl_corpus/000_array_decl_index.frag; do echo "## $f" >> $O; ./glslexec3 out/pxm_$S $f > out/t3.txt 2>&1; echo "rc=$?" >> $O; grep -a "^GL_VERSION\|^render\|^skip" out/t3.txt >> $O; done; echo done
