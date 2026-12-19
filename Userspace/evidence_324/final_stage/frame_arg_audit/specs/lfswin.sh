#!/bin/sh
# lfswin.sh SET... (fork G, Dec 19, #372): swap each userspace SET (stock headf360 and the fixed set), run lfsrun (ATI text fragment shaders with 1/2/3-source ops), restore gl2 + verify.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/lfswin.log; }
cd $W
for S in "$@"; do
  log "swap -> $S"; sudo sh $SW/swap_us3.sh $S 2>&1 | tail -1
  ./lfsrun > $O/lfs_$S.txt 2>&1; log "$S rc=$? `grep -c px= $O/lfs_$S.txt` programs"
done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo LFSDONE >> $O/lfswin.log
