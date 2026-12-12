#!/bin/sh
# cov_k.sh: criterion 4 coverage regeneration on the FINAL instrumented image us_bb78f40d (head us_7851ee80, control us_9155dfb2). one process at a time.
export PATH=/usr/local/bin:$PATH; cd ~/rung3/g181; R=$HOME/rung3; O=cov_k325; mkdir -p $O; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
CI=$R/us_bb78f40d/sbs/libGLProgrammability.dylib
log() { echo "$(date +%H:%M:%S) $*" >> $O/suite.log; }
waitload() { while [ "$(uptime | sed "s/.*averages: *//;s/\..*//")" -ge 5 ]; do sleep 60; done; }
waitload; log start covlv; sh covlv_run.sh bb78f40d 7851ee80 $O/lv; log "covlv done"
waitload; log start prog; sh prog_run.sh 7851ee80 bb78f40d 9155dfb2 $O/prog; log "prog done"
waitload; log start direct; COV_FILE=$HOME/rung3/g181/$O/cov_direct.bin ./glprog_direct_test $S $CI $O/direct > $O/direct.log 2>&1; log "direct rc=$?"
cd oom; gcc-7 -w -o oom_test7k oom_test7.c oom_malloc.dylib $CI > ../$O/oomcc.log 2>&1; log "oom build rc=$?"
for m in bad logic; do for sk in 0; do rm -f ../$O/cov_oom_$m.bin; COV_FILE=$HOME/rung3/g181/$O/cov_oom_$m.bin ./oom_test7k $m > ../$O/oom_$m.txt 2>&1; log "oom $m rc=$?"; done; done
cd ..; log COV_K_DONE
