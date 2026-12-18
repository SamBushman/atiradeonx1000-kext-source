#!/bin/sh
# g5_precheck.sh [OUTFILE]   (run ON the G5, Tiger sh; no sudo)   PERF_PLAN precheck before any timed/stability block. Prints every value, then PRECHECK PASS|FAIL (exit 0|1).
# Run it as:  ulimit -u 280; sh g5_precheck.sh   (the limit is inherited, so it is checked in the shell that will start the workload).
# Checks: CPU idle >= 90 % (2nd top sample), no fnfuzz/godot/soak/crashdump/gdb process (a Z-state crashdump zombie is ignored), user processes < 150, ulimit -u == 280,
#         uptime < 1 day, display 1920x1080 @ 60 Hz, panic.log size + md5 (recorded: compare before/after the block), crash-dir listings (CrashReporter x2, MobileDevice).
OUT=${1:-$HOME/rung3/precheck_`date +%Y%m%d_%H%M%S`.txt}; fail=0
say() { echo "$*" | tee -a $OUT; }
bad() { say "FAIL: $*"; fail=1; }
: > $OUT; say "precheck `date '+%Y-%m-%d %H:%M:%S'` host `hostname`"
# CPU idle
idle=`top -l 2 -s 2 -n 0 2>/dev/null | grep "CPU usage" | tail -1 | sed 's/.* \([0-9.]*\)% idle.*/\1/'`
say "cpu idle: ${idle:-?}%"; case $idle in ''|*[!0-9.]*) bad "cpu idle unreadable";; *) [ `echo "$idle" | awk '{print ($1>=90)}'` = 1 ] || bad "cpu idle $idle% < 90";; esac
# forbidden processes (command-name match, not command line of this script)
ps -axww -o pid,stat,comm > $OUT.ps 2>&1
pr=`awk 'NR>1 && $2 !~ /^Z/ { n=split($3,a,"/"); c=a[n]; if (c ~ /^(fnfuzz|godot|soak|crashdump|gdb)/ || c ~ /fnfuzz|soak\.sh|ctxfuzz/) print $1, c }' $OUT.ps`
zc=`awk 'NR>1 && $2 ~ /^Z/ && $3 ~ /crashdump/ {n++} END{print n+0}' $OUT.ps`
say "forbidden processes: ${pr:-none} (crashdump zombies ignored: $zc)"; [ -z "$pr" ] || bad "forbidden process(es) running"
# soak/fuzz shells by command line (ps comm shows only sh)
sc=`ps -axww -o pid,command | grep -E "soak\.sh|fnfuzz|ctxfuzz|perf_gl_|ut2004|dhewm3|Halo" | grep -v grep | grep -v precheck`
say "script-level workloads: ${sc:-none}"; [ -z "$sc" ] || bad "workload scripts running"
n=`ps -axo user 2>/dev/null | awk -v u=\`id -un\` '$1==u' | wc -l | tr -d ' '`; say "user processes: $n (<150)"; [ $n -lt 150 ] || bad "user processes $n >= 150"
u=`ulimit -u`; say "ulimit -u: $u (want 280)"; [ "$u" = 280 ] || bad "ulimit -u $u != 280"
up=`uptime`; say "uptime: $up"; echo "$up" | grep -q "up [0-9]* day" && bad "uptime >= 1 day"
disp=`system_profiler SPDisplaysDataType 2>/dev/null | grep -E "Resolution|Refresh|Display Type|Pixel Depth"`; say "display: $disp"
echo "$disp" | grep -q "1920 x 1080" || bad "display not 1920x1080"
echo "$disp" | grep -qi "60 *Hz" || say "NOTE: refresh not reported as 60 Hz by system_profiler (check by eye / CGDisplay if unsure)"
say "panic.log: `ls -l /Library/Logs/panic.log 2>&1 | awk '{print $5, $6, $7, $8}'` md5 `md5 -q /Library/Logs/panic.log 2>&1`"
for d in $HOME/Library/Logs/CrashReporter /Library/Logs/CrashReporter /Library/Logs/MobileDevice $HOME/Library/Logs/MobileDevice; do
  [ -d $d ] && { say "dir $d: `ls $d | wc -l | tr -d ' '` entries; newest:"; ls -lt $d | head -4 | sed 's/^/    /' | tee -a $OUT; }
done
kextstat 2>/dev/null | grep -E "ATIRadeonX1000" | tee -a $OUT
sh $HOME/rung3/swap_head/loaded_check.sh 2>/dev/null | grep -E "^SET=" | tee -a $OUT
[ $fail = 0 ] && say "PRECHECK PASS" || say "PRECHECK FAIL"; exit $fail
