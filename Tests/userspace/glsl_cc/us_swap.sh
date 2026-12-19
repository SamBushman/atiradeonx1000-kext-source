#!/bin/sh
# us_swap.sh MODE  (run as: sudo sh us_swap.sh MODE)   MODE = stock | rebuilt | gl2 | restore
# USERSPACE-ONLY swap for the GLSL compile comparison (fork G, Dec 19). Unlike /Library/ATIRadeonX1000-Rebuilt/swap.sh it does NOT touch the kext, mkext, kextcache or kernelcache and needs NO reboot:
# it replaces the six userspace files (GLDriver, GA, VADriver, libGLProgrammability, libGL, GLEngine) with the md5-verified copies from /Library/ATIRadeonX1000-Rebuilt/MODE, each via temp name + root:wheel + mode + md5 check + atomic mv
# (a running process keeps its old inode). For `rebuilt` the GLEngine of the STOCK set is used (the rebuilt set has none; swap.sh leaves GLEngine alone in that mode and the stock GLEngine is what it expects).
# `restore` puts back the files saved by `backup` (the originally installed set) from $BK, md5-checked against $BK/md5.txt.   `backup` (first, once) saves the currently installed six files to $BK.
# DRY=1: copy + md5-check, replace nothing.
B=/Library/ATIRadeonX1000-Rebuilt; BK=${BK:-$HOME/rung3/glslcc/backup_installed_dec19}
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; GE=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
MODE=${1:?stock|rebuilt|gl2|backup|restore}
# name-in-set  target  mode
LIST="gld_ATIRadeonX1000GLDriver $S/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver 755
ga_ATIRadeonX1000GA $S/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA 755
va_ATIRadeonX1000VADriver $S/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver 755
libGLProgrammability.dylib $F/libGLProgrammability.dylib 755
libGL.dylib $F/libGL.dylib 755
gleng_GLEngine $GE 755"
md5of() { md5 -q "$1" 2>/dev/null || md5 "$1" | awk '{print $NF}'; }
put() { src=$1; dst=$2; mode=$3; want=$4; tmp=$dst.uswap.$$
  cp $src $tmp && chown root:wheel $tmp && chmod $mode $tmp || { echo "FAIL copy $src"; rm -f $tmp; return 1; }
  got=`md5of $tmp`; [ "$got" = "$want" ] || { echo "FAIL md5 $src got $got want $want"; rm -f $tmp; return 1; }
  if [ "$DRY" = 1 ]; then rm -f $tmp; echo "dry ok $src ($got)"; return 0; fi
  mv $tmp $dst && echo "ok $dst ($got)"; }
case $MODE in
backup) [ -e $BK/md5.txt ] && { echo "backup exists: $BK"; exit 1; }; mkdir -p $BK || exit 1
  echo "$LIST" | while read n t m; do cp -p $t $BK/$n && echo "MD5 ($n) = `md5of $BK/$n`" >> $BK/md5.txt; done; cat $BK/md5.txt;;
restore) echo "$LIST" | while read n t m; do want=`awk -v n="($n)" '$2==n {print $4}' $BK/md5.txt`; put $BK/$n $t $m $want || exit 1; done;;
stock|rebuilt|gl2) echo "$LIST" | while read n t m; do SET=$MODE; [ $MODE = rebuilt ] && [ $n = gleng_GLEngine ] && SET=stock
    want=`awk -v n="($n)" '$2==n {print $4}' $B/$SET/md5.txt`; put $B/$SET/$n $t $m $want || exit 1; done;;
*) echo "bad mode"; exit 2;; esac
