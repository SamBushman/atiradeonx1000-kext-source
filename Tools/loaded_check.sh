#!/bin/sh
# loaded_check.sh [PID ...]   (run ON the G5; no sudo needed)  Which userspace set is INSTALLED, and (optionally) which images given processes have MAPPED.
# 1. md5 of the six installed files, matched against ~/rung3/swap_head/{head,gl2,stock}/md5.txt -> prints SET=head|gl2|stock|MIXED/UNKNOWN (+ per-file match).
# 2. per PID (own processes; use sudo for others): lists vmmap-mapped GL image paths + the installed inode, and lsof entries; compare lsof inode/size with the installed file by eye (a process started before a swap keeps the OLD inode).
#    Exit 0 only if the installed set is exactly one named set.
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; B=${B:-$HOME/rung3/swap_head}
FILES="gld_ATIRadeonX1000GLDriver:$S/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver ga_ATIRadeonX1000GA:$S/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA va_ATIRadeonX1000VADriver:$S/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver libGLProgrammability.dylib:$F/libGLProgrammability.dylib libGL.dylib:$F/libGL.dylib gleng_GLEngine:/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine"
PIDS="$*"; rc=0; best=""
for m in head head352 head353 head354 gl2 stock; do ok=0; for e in $FILES; do n=${e%%:*}; p=${e#*:}; w=`awk -v n="($n)" '$2==n {print $4}' $B/$m/md5.txt`; g=`md5 -q $p`; [ "$g" = "$w" ] && ok=$((ok+1)); done; echo "set $m: $ok/6 files match"; [ $ok = 6 ] && best="$best $m"; done
nb=`echo $best | wc -w | tr -d " "`; if [ "$nb" = 1 ]; then echo "SET=`echo $best`"; else echo "SET=MIXED/UNKNOWN (matched:${best:- none})"; rc=1; fi
echo "installed md5:"; for e in $FILES; do echo "  `md5 -q ${e#*:}` ${e%%:*}"; done
for pid in $PIDS; do
  echo "pid $pid `ps -p $pid -o comm= 2>/dev/null`:"
  vmmap $pid 2>/dev/null | grep -E "GLEngine|ATIRadeonX1000(GLDriver|GA|VADriver)|libGL(Programmability)?\.dylib" | awk '{print $NF}' | sort -u | while read p; do
    [ -f "$p" ] || { echo "  $p (not a file)"; continue; }
    ino=`ls -i "$p" | awk '{print $1}'`; echo "  $p inode(installed)=$ino"
  done
  lsof -p $pid 2>/dev/null | grep -E "GLEngine|ATIRadeonX1000|libGL" | awk '{print "  lsof:", $(NF-1), $NF}' | sort -u
done
exit $rc
