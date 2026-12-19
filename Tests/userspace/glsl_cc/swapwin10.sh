#!/bin/sh
# swapwin10.sh (fork G, Dec 19): userspace-only window: install head358, dump the IL token stream at ilRewriteForTextureState entry for 108 (gdb, breakpoint after glClear stop) , restore gl2, verify md5.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin10.log; }
log "swap -> head358"; sudo sh $SW/swap_us3.sh head358 2>&1 | tail -1
cd $W
cat > g108s6.cmd <<EOF
set breakpoint pending on
break glClear
run
delete 1
break ilRewriteForTextureState
commands
printf "CALL %x %d\n", *(int*)\$r6, *(int*)(\$r6+4)
x/300wx *(int*)\$r6
continue
end
continue
quit
EOF
( gdb -batch -x g108s6.cmd --args ./glslexec3 out/t Tests/userspace/glsl_corpus/108_bi_common.frag > g108s6.out 2>&1 & P=$!; i=0; while [ $i -lt 90 ] && kill -0 $P 2>/dev/null; do sleep 2; i=$((i+2)); done; kill $P 2>/dev/null )
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
