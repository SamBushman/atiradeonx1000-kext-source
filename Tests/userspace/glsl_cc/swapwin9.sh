#!/bin/sh
# swapwin9.sh (fork G, Dec 19): userspace-only window for the #358 fix: install head358 (head355b + GLDriver f358), run 108 + smoothstep repro + the whole exec corpus, restore gl2, verify md5.
U=$HOME/rung3; W=$U/glslcc; O=$W/out; SW=$U/swap_head; BK=$W/backup_installed_dec19
export PATH=/usr/local/bin:$PATH
S=/System/Library/Extensions; F=/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries
log() { echo "$(date +%T) $*" | tee -a $O/swapwin9.log; }
log "swap -> head358"; sudo sh $SW/swap_us3.sh head358 2>&1 | tail -1
want=`awk -v n='(libGLProgrammability.dylib)' '$2==n {print $4}' $SW/head358/md5.txt`; [ "`md5 -q $F/libGLProgrammability.dylib`" = "$want" ] || { log "swap NOT in place"; }
cd $W; mkdir -p out/t358
for f in Tests/userspace/glsl_corpus/108_bi_common.frag min108/sm.frag min108/m12.frag min108/m14.frag min108/m15.frag; do b=`basename $f`; ./glslexec3 out/t358 $f > out/t358/$b.txt 2>&1; echo "$b rc=$? $(grep -a '^render' out/t358/$b.txt | cut -c1-90)" | tee -a $O/swapwin9.log; done
./runexec.sh head358 >> $O/swapwin9.log 2>&1
sudo sh $SW/swap_us3.sh gl2 2>&1 | tail -1
bad=0; while read m f; do [ "`md5 -q $f`" = "$m" ] || { log "RESTORE MISMATCH $f"; bad=1; }; done < $BK/md5.txt
[ $bad = 0 ] && log "RESTORE VERIFIED (gl2)"
