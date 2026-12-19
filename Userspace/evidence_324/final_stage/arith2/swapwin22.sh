#!/bin/sh
# swapwin22.sh (fork G, Dec 19): #360 fix proof: arith 55 on stock + headf360, spec set + exec corpus on headf360; gl2 restored+verified
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin22.log; }
cd $W
log "swap -> stock"; sudo sh $SW/swap_us3.sh stock 2>&1 | tail -1; sh runarith2.sh stock >> $O/swapwin22.log 2>&1
log "swap -> headf360"; sudo sh $SW/swap_us3.sh headf360 2>&1 | tail -1; sh runarith2.sh headf360
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo SW22DONE >> $O/swapwin22.log
