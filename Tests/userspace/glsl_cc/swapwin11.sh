#!/bin/sh
# swapwin11.sh (fork G, Dec 19): userspace-only window for t13/026_v120: head358 + glprog 5d71681c (headt13). spec set + exec corpus, restore gl2, verify md5.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries
log() { echo "$(date +%T) $*" | tee -a $O/swapwin11.log; }
log "swap -> headt13"; sudo sh $SW/swap_us3.sh headt13 2>&1 | tail -1
want=`awk -v n='(libGLProgrammability.dylib)' '$2==n {print $4}' $SW/headt13/md5.txt`; [ "`md5 -q $F/libGLProgrammability.dylib`" = "$want" ] || log "swap NOT in place"
cd $W; sh runspec.sh headt13 >> $O/swapwin11.log 2>&1
sh runexec.sh headt13 >> $O/swapwin11.log 2>&1
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo SW11DONE >> $O/swapwin11.log
