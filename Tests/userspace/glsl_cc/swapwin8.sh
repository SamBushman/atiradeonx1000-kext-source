#!/bin/sh
# swapwin8.sh (fork G, Dec 19): userspace-only window: run glq (GL limits) under stock and head355b, restore gl2, verify md5.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin8.log; }
for m in stock head355b; do log "swap -> $m"; sudo sh $SW/swap_us3.sh $m 2>&1 | tail -1; (cd $W; ./glq > out/glq_$m.txt 2>&1); done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
