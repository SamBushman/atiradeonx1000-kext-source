#!/bin/sh
# swapwin12.sh (fork G, Dec 19): const-folding / selection cross-check head358 vs headt13 on cf/*.frag
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/swapwin12.log; }
cd $W; : > $O/cf_results.txt
for S in head358 headt13; do
  log "swap -> $S"; sudo sh $SW/swap_us3.sh $S 2>&1 | tail -1; mkdir -p out/cf_$S
  for f in cf/*.frag; do echo "## $S `basename $f`" >> $O/cf_results.txt; ./glslexec2 out/cf_$S $f 2>&1 | grep -a "^render\|^skip\|rror" | head -3 >> $O/cf_results.txt; done
done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo SW12DONE >> $O/swapwin12.log
