#!/bin/sh
# swapwin.sh (fork G, Dec 19): userspace-only swap window for the GLSL compile comparison: backup -> stock -> run -> head355b -> run -> restore gl2 -> verify every md5 == backup.
# Run as the user (sudo is passwordless on the G5). Always restores gl2, also on failure.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19; C=$W/Tests/userspace/glsl_corpus
export PATH=/usr/local/bin:$PATH
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries; G=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
FILES="$S/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver $S/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA $S/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver $F/libGLProgrammability.dylib $F/libGL.dylib $G"
log() { echo "$(date +%T) $*" | tee -a $O/swapwin4.log; }
mkdir -p $O $BK
if [ ! -s $BK/md5.txt ]; then for f in $FILES; do cp -p $f $BK/`echo $f | md5 -q -s "$f"`.bin; echo "`md5 -q $f` $f" >> $BK/md5.txt; done; fi
log "backup in $BK"; cat $BK/md5.txt | tee -a $O/swapwin4.log
# backup md5 must equal the gl2 set
for n in gld_ATIRadeonX1000GLDriver ga_ATIRadeonX1000GA va_ATIRadeonX1000VADriver libGLProgrammability.dylib libGL.dylib gleng_GLEngine; do w=`awk -v n="($n)" '$2==n {print $4}' /Library/ATIRadeonX1000-Rebuilt/gl2/md5.txt`; grep -q "^$w " $BK/md5.txt && log "backup ok $n $w" || { log "BACKUP MISMATCH $n want $w"; exit 1; }; done
run_set() { m=$1; log "swap -> $m"; sudo sh $SW/swap_us3.sh $m 2>&1 | tee -a $O/swapwin4.log | tail -2
  want=`awk -v n='(libGLProgrammability.dylib)' '$2==n {print $4}' $SW/$m/md5.txt`; [ "`md5 -q $F/libGLProgrammability.dylib`" = "$want" ] || { log "swap to $m NOT in place"; return 1; }
  ( cd $W; t16v/t16_runner.sh $m >> $O/runspec_$m.stdout 2>&1 )
  log "ran spec $m: `grep -a -c '^render' $W/out/t16v_$m.txt` rendered, `grep -a -c '^CRASH' $W/out/t16v_$m.txt` crashed"; }
run_set stock; r1=$?
run_set head355b; r2=$?
log "restoring gl2"; sudo sh $SW/swap_us3.sh gl2 2>&1 | tee -a $O/swapwin4.log | tail -2
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED: all 6 installed md5 equal the backup (gl2 set)"; log "done rc stock=$r1 head=$r2 restorebad=$bad"
