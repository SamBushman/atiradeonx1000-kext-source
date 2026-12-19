#!/bin/sh
# runspec.sh SET (fork G, Dec 19): renders F's GLSL 1.20 spec tests (glsl120/manifest.tsv, uniforms from the manifest via GLSLEXEC_UNI), the compile_only set and the *_v120 variants with glslexec2; out/spec_SET.txt
cd $HOME/rung3/glslcc || exit 1; SET=$1; R=Tests/userspace/glsl_corpus; O=out/spec_$SET.txt; mkdir -p out/pxs_$SET; : > $O
awk -F'\t' '!/^#/ {print $1"\t"$2}' $R/glsl120/manifest.tsv | while IFS="	" read f uni; do
  u=; [ "$uni" != "-" ] && u="$uni"
  echo "## $f uni=$u" >> $O; GLSLEXEC_UNI="$u" ./glslexec2 out/pxs_$SET $R/$f 2>&1 | grep -a "^render\|^skip\|override\|unsupported" >> $O; [ -s out/pxs_$SET/`basename $f`.rgba ] || echo "norender" >> $O; done
for f in $R/glsl120/compile_only/* $R/*_v120.frag; do echo "## $f" >> $O; ./glslexec2 out/pxs_$SET $f 2>&1 | grep -a "^render\|^skip" >> $O; done
echo done
