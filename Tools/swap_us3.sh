#!/bin/sh
# swap_us3.sh MODE   (run with sudo)  MODE = gl2 | stock | head : replace ONLY the six userspace files (GLDriver, GA, VA, libGLProgrammability, libGL, GLEngine);
# kext, mkext, kernelcache never touched. Sets live in $B/<mode>/ (default ~/rung3/swap_head: head/, gl2 -> /Library/ATIRadeonX1000-Rebuilt/gl2, stock -> .../stock).
# Every file is md5-checked before the move and after; on failure gl2 is restored. DRY=1: copy + md5 check to a temp name, remove it, replace nothing.
# Derived from ~/g5logs/dev15/swap_us.sh (fork G, Dec 15); head mode + DRY added Dec 18.
MODE=${1:?gl2|stock|head}; B=${B:-/Users/bushmas/rung3/swap_head}
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; G=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
LIST="gld_ATIRadeonX1000GLDriver:$S/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver ga_ATIRadeonX1000GA:$S/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA va_ATIRadeonX1000VADriver:$S/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver libGLProgrammability.dylib:$F/libGLProgrammability.dylib libGL.dylib:$F/libGL.dylib gleng_GLEngine:$G"
want() { awk -v n="($2)" '$2==n {print $4}' $B/$1/md5.txt; }
do_swap() { m=$1; for e in $LIST; do n=${e%%:*}; d=${e#*:}; w=`want $m $n`; src=$B/$m/$n; tmp=$d.swap.$$
    [ -n "$w" ] || { echo "FAIL no md5 entry $m/$n"; return 1; }
    cp $src $tmp && chown root:wheel $tmp && chmod 755 $tmp || { rm -f $tmp; return 1; }
    [ "`md5 -q $tmp`" = "$w" ] || { echo "FAIL md5 pre $n"; rm -f $tmp; return 1; }
    if [ "$DRY" = 1 ]; then rm -f $tmp; echo "dry ok $m/$n $w"; continue; fi
    mv $tmp $d || return 1
    [ "`md5 -q $d`" = "$w" ] || { echo "FAIL md5 post $n"; return 1; }
  done; return 0; }
if do_swap $MODE; then echo "swap_us3: userspace set = $MODE ${DRY:+(DRY RUN, nothing replaced) }all 6 md5 verified"
else echo "swap_us3: FAILED${DRY:+ (dry)}"; [ "$DRY" = 1 ] && exit 1; echo "restoring gl2"; do_swap gl2 && echo "restored gl2, verified" || echo "RESTORE FAILED"; exit 1; fi
