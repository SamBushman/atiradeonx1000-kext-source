#!/bin/sh
# isowin.sh (fork G, Dec 19): RSS-slope isolation of the ffmatrix loop: context create/destroy only vs draw loop (one context), stock and headf360; IOKitDiagnostics class counts before/after
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
log() { echo "$(date +%T) $*" | tee -a $O/isowin.log; }
cd $W
for S in stock headf360; do
  log "swap -> $S"; sudo sh $SW/swap_us3.sh $S 2>&1 | tail -1
  for M in ctx draw; do
    ioreg -l -w0 | grep IOKitDiagnostics > $O/iokit_pre_${S}_$M.txt
    FF_MODE=$M FF_LOOP_SEC=${ISO_SEC:-90} ./ffmatrix_i 2> $O/iso_${S}_$M.txt > /dev/null; log "$S $M rc=$? `tail -1 $O/iso_${S}_$M.txt`"
    ioreg -l -w0 | grep IOKitDiagnostics > $O/iokit_post_${S}_$M.txt
  done
done
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
echo ISODONE >> $O/isowin.log
