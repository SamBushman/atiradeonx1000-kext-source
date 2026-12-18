#!/bin/sh
# soak_head_run.sh [DURATION=14400]   (run ON the G5, detached: `(ulimit -u 280; nohup sh ~/rung3/srchead/Tools/soak_head_run.sh 14400 > ~/rung3/final_eval/soak_head.out 2>&1 < /dev/null &)`)
# PERF_PLAN S1 "soak_ku" wrapper for the HEAD set INSTALLED SYSTEM-WIDE (swap_us3.sh head): no gld_redirect env needed - every new process loads the installed images.
# Gates (abort before starting): loaded_check.sh must say SET=head; WindowServer must have been started AFTER the newest installed GL file was written (else it still maps the old
# images: restart the session / reboot first); /Library/Logs/panic.log size+md5 recorded.  Proof of what the soak's processes loaded: every 5 min a vmmap/lsof sample of the
# running perf_baseline/parity process is appended to $E/soak_head_loaded.log (the count of samples showing the head GLDriver path must be >= 1 per 5 min; installed md5s are in the log header).
# Log $E/soak_head.log (soak.sh format; success line `SOAK DONE rounds=N elapsed>=D transients_recovered=0`).
R=$HOME/rung3; E=$R/final_eval; D=${1:-14400}; mkdir -p $E; L=$E/soak_head_loaded.log; H=$R/swap_head
sh $H/loaded_check.sh > $E/soak_head_check.txt 2>&1; grep -q "^SET=head$" $E/soak_head_check.txt || { echo "ABORT: installed set is not head"; cat $E/soak_head_check.txt; exit 1; }
newest=`ls -t /System/Library/Extensions/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver /System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine /System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries/libGLProgrammability.dylib | head -1`
fm=`stat -f %m $newest`; ws=`ps axww -o pid,command | grep -a "[W]indowServer" | awk '{print $1}' | head -1`
et=`ps -p $ws -o etime= | tr -d ' '`   # [[dd-]hh:]mm:ss
secs=`echo $et | awk '{d=0; s=$0; if (index(s,"-")) {split(s,a,"-"); d=a[1]; s=a[2]}; n=split(s,t,":"); v=0; for(i=1;i<=n;i++) v=v*60+t[i]; print d*86400+v}'`
wstart=$((`date +%s` - secs))
[ $wstart -gt $fm ] || { echo "ABORT: WindowServer (pid $ws, up $et) predates the installed GL files: restart the session or reboot, then rerun"; exit 1; }
{ echo "=== soak_head start `date`  WindowServer pid $ws etime $et"; cat $E/soak_head_check.txt; ls -l /Library/Logs/panic.log; md5 /Library/Logs/panic.log; } >> $L
( while :; do sleep 300; p=`ps axww -o pid,command | grep -aE "[p]erf_baseline|[p]arity_test_harness" | awk '{print $1}' | head -1`
    { echo "--- `date +%T` pid ${p:-none}"; [ -n "$p" ] && { vmmap $p 2>/dev/null | grep -E "ATIRadeonX1000GLDriver|GLEngine|libGLProgrammability" | awk '{print $NF}' | sort -u; ls -i /System/Library/Extensions/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver; }; } >> $L; done ) &
SAMP=$!; trap "kill $SAMP 2>/dev/null" EXIT
cd ${SOAKDIR:-$R/srchead/Tests} && LOG=$E/soak_head.log MASK_INSTANCE_COUNTS=1 sh soak.sh $D; rc=$?
echo "=== soak_head end rc=$rc `date`; panic.log: `ls -l /Library/Logs/panic.log | awk '{print $5}'` `md5 -q /Library/Logs/panic.log`" >> $L; exit $rc
