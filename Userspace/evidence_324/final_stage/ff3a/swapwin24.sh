#!/bin/sh
# swapwin24.sh (fork G, Dec 19): layer 2 rev 4f769501 + layer 3a ffmatrix on stock and headf360; gl2 restored+verified
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin24.log; }
cd $W
for S in stock headf360; do
  log "swap -> $S"; sudo sh $SW/swap_us3.sh $S 2>&1 | tail -1; sh runarith2.sh $S; sh runff.sh $S
done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo SW24DONE >> $O/swapwin24.log
