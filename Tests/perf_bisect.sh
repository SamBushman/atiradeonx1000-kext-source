#!/bin/sh
# perf_bisect.sh TAG VARIANT... : (run from a fresh ssh session >= 3 min after boot) perf, run the listed run_gl_features.sh window variants, perf again. STOCK, no environment.
TAG=$1; shift
S=$HOME/rung3/src_9e87623c; W=$HOME/rung3/opwork_9e87623c; O=$HOME/rung3/perf_bisect/$TAG; mkdir -p $O
unset GLD_REDIRECT_MAP GLD_REDIRECT_FROM GLD_REDIRECT_TO DYLD_INSERT_LIBRARIES DYLD_LIBRARY_PATH GLD_REDIRECT_LOG
p() { (cd $S/Tests && sh perf_collect.sh $O/$1 3 50000 100 > /dev/null 2>&1); echo "$TAG $1 $(uptime | sed 's/.*up //;s/,  *[0-9]* user.*//'): $(grep -h Draw100Tri $O/$1/run*_gl.txt | sed 's/.*median=\([0-9.]*\)ms.*/\1/' | tr '\n' ' ')" >> $HOME/rung3/perf_bisect/summary.log; }
mkdir -p $HOME/rung3/perf_bisect
echo "$TAG kext: $(kextstat | grep ATIRadeonX1000 | cut -c1-60)" >> $HOME/rung3/perf_bisect/summary.log
p before
cd $W && sh run_gl_features.sh $O/win "$@" > $O/win.log 2>&1; cp $O/win.log $O/win.log.keep
echo "$TAG variants: $* -> $(tr '\n' '|' < $O/win.log | cut -c1-300)" >> $HOME/rung3/perf_bisect/summary.log
p after
echo "$TAG DONE" >> $HOME/rung3/perf_bisect/summary.log
