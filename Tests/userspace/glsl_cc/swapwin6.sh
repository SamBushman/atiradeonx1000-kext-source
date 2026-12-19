#!/bin/sh
# swapwin6.sh (fork G, Dec 19): userspace-only window under mixA (stock GLDriver): gdb-log ilCopyInstructionRemapped calls on 108, then restore gl2 and verify md5.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; G=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
log() { echo "$(date +%T) $*" | tee -a $O/swapwin6.log; }
log "swap -> mixA"; sudo sh $SW/swap_us3.sh mixA 2>&1 | tail -2
cd $W
cat > g108s4.cmd <<EOF
set breakpoint pending on
break *0x10d3c30
commands
printf "OP %x cur=%x\n", $r9, $r6
continue
end
run
quit
EOF
( gdb -batch -x g108s4.cmd --args ./glslexec3 out/t Tests/userspace/glsl_corpus/108_bi_common.frag > g108s4.out 2>&1 & P=$!; i=0; while [ $i -lt 90 ] && kill -0 $P 2>/dev/null; do sleep 2; i=$((i+2)); done; kill $P 2>/dev/null )
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -2
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
