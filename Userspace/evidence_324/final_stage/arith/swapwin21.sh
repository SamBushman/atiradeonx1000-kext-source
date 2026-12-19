#!/bin/sh
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin21.log; }
cd $W
for S in stock headf360; do log "swap -> $S"; sudo sh $SW/swap_us3.sh $S 2>&1 | tail -1; sh gdbC.sh /nonexistent win_$S > out/gdbC_$S.txt 2>&1; done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo SW21DONE >> $O/swapwin21.log
