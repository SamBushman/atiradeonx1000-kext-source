#!/bin/sh
# final_run.sh HEADTAG COVTAG REVTAG : the #181 final differential + coverage run (one process at a time)
H=$1; C=$2; V=$3; export PATH=/usr/local/bin:$PATH
cd ~/rung3/g181; F=final_$C; rm -rf $F; mkdir $F; R=$HOME/rung3; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
HI=$R/us_$H/sbs/libGLProgrammability.dylib; CI=$R/us_$C/sbs/libGLProgrammability.dylib; RI=$R/us_$V/sbs/libGLProgrammability.dylib
export COV_FILE=$HOME/rung3/g181/$F/cov.bin; rm -f $COV_FILE
log() { echo "$(date +%H:%M:%S) $*" >> $F/suite.log; }
run() { n=$1; shift; log "start $n"; "$@" > $F/$n.out 2>&1; log "$n rc=$?"; }
export GT_API=1
for d in newsh:newsh 141:$HOME/rung3/glsl141 403:$HOME/rung3/glsl403/shaders_real; do n=${d%%:*}; p=${d#*:}
  for t in stock_head:$S:$HI stock_rev:$S:$RI head_cov:$HI:$CI; do k=${t%%:*}; r=${t#*:}; a=${r%%:*}; b=${r#*:}; mkdir $F/g_${k}_$n
    ./glsl_test_api $a $b $p $F/g_${k}_$n > $F/g_${k}_$n.log 2>&1; log "glsl $k $n: $(grep '^GLSL:' $F/g_${k}_$n.log)"; done
done
mkdir $F/g_ctl_newsh; ./glsl_test_api $S $S newsh $F/g_ctl_newsh > $F/g_ctl_newsh.log 2>&1; log "glsl ctl stock/stock newsh: $(grep '^GLSL:' $F/g_ctl_newsh.log)"
unset GT_API
nm -g $S | awk '{print "T "$3}' > $F/exports.txt
run glprog_test ./glprog_test $S $CI $F/exports.txt
run interp_emulator ./interp_emulator_test --diff $S $CI
run interp_noise ./interp_noise_test $S $CI
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
for L in rz plain ctx imp; do case $L in imp) export FNFUZZ_INTERPOSE=1;; *) unset FNFUZZ_INTERPOSE;; esac; run fnfuzz_$L ./fnfuzz ledger_$L.fin.tsv $S $CI 12; done
log SUITE_DONE
