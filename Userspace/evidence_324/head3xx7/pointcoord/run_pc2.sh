#!/bin/sh
H=$HOME/rung3/swap_head; R=$HOME/rung3/g181_pc; cd $R
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; G=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
chk() { m=$1; ok=0; for e in gld_ATIRadeonX1000GLDriver:$S/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver ga_ATIRadeonX1000GA:$S/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA va_ATIRadeonX1000VADriver:$S/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver libGLProgrammability.dylib:$F/libGLProgrammability.dylib libGL.dylib:$F/libGL.dylib gleng_GLEngine:$G; do n=${e%%:*}; p=${e#*:}; w=`awk -v n="($n)" "\\$2==n {print \\$4}" $H/$m/md5.txt`; [ "`md5 -q $p`" = "$w" ] && ok=$((ok+1)); done; echo "$m $ok/6"; }
chk gl2 > pre.txt; cat pre.txt
sudo sh $H/swap_us3.sh head3xx7 2>&1 | tail -1; chk head3xx7 | tee mid.txt
if grep -q "6/6" mid.txt; then ./pointcoord_probe > OUT_head3xx7.txt 2>&1; echo "rc=$?" >> OUT_head3xx7.txt; fi
sudo sh $H/swap_us3.sh gl2 2>&1 | tail -1; chk gl2 | tee post.txt
echo FINISHED > done2.txt
