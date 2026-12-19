#!/bin/sh
# v373gdb.sh SET (stock|headf360|fixed) SHADER.frag  (fork G, Dec 19, #373): run glslexec6 on one shader (the scheduler groups instructions for every fragment program with
# enough ALU ops) under gdb and print the vector object each Vector__elementRefGrow / Vector__removeAt receives: [cap,count,data,arena]. In stock vector[3] is the arena pointer, the
# same non-zero value in every call of one compile; in a head image whose vector object lacks the 4th word it is a stale stack word. Run INSIDE a swap window for SET.
# Needs: ~/rung3/glslcc/glslexec6 and a vertex shader env as runarith3.sh sets it (GLSLEXEC_VS). Stock breakpoint addresses are raw (stripped binary): elementRefGrow 0x19423c, removeAt: see Tools table.
SET=$1; SH=$2; W=$HOME/rung3/glslcc; O=$W/out; cd $W
IMG=/System/Library/Frameworks/OpenGL.framework/Resources/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver
# pass 1: find the load address of the driver image (gdb 'info sharedlibrary' after the first GL call)
cat > $O/v373_p1.cmd <<C
set confirm off
set pagination off
break glClear
run
info sharedlibrary
quit
C
mkdir -p $O/v373; ulimit -c 0
BASE=`gdb -batch -x $O/v373_p1.cmd --args ./glslexec6 $O/v373 $SH 2>&1 | grep -i "ATIRadeonX1000GLDriver" | head -1 | awk '{for(i=1;i<=NF;i++) if ($i ~ /^0x/) {print $i; exit}}'`
echo "load base: $BASE"
# pass 2: breakpoints at stock elementRefGrow (raw = base + 0x19423c; for head images use the symbol instead: break Vector__elementRefGrow)
case $SET in
 stock) BP="*($BASE + 0x19423c)";;
 *) BP="Vector__elementRefGrow";;
esac
cat > $O/v373_p2.cmd <<C
set confirm off
set pagination off
break glClear
run
delete
break $BP
commands
silent
printf "REFGROW vec=%08x cap=%u count=%u data=%08x arena=%08x\n", \$r3, *(unsigned*)\$r3, *(unsigned*)(\$r3+4), *(unsigned*)(\$r3+8), *(unsigned*)(\$r3+12)
continue
end
continue
C
GLSLEXEC_VS=${GLSLEXEC_VS:-} gdb -batch -x $O/v373_p2.cmd --args ./glslexec6 $O/v373 $SH 2>&1 | grep -a "REFGROW" | head -${V373_MAX:-200} > $O/v373_$SET.txt
echo "$SET: `wc -l < $O/v373_$SET.txt` calls; distinct arena words:"; awk '{print $NF}' $O/v373_$SET.txt | sort | uniq -c
